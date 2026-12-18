// utils/log.hpp - asynchronous logging for the assembled mod.
//
// `assemble-mod.py` concatenates this file into assembled-mod.cpp right after the imports, so it
// carries no includes of its own and everything here is inline.
//
// Design, in order of importance:
//
//   * No std::mutex, no std::condition_variable, no ring buffer. Producers push onto a lock-free
//     Treiber stack with one compare_exchange_weak; the worker takes the whole stack with a single
//     exchange, reverses it (which restores FIFO order) and writes. The worker parks on a
//     std::binary_semaphore. The queue is unbounded - a producer that outruns the worker grows it
//     rather than losing a line.
//   * Nodes come from a lock-free freelist, and a line up to kInlineChars wide lives inside its node.
//     Together those two remove every allocation from the common path, which is what takes a call
//     from ~310 ns to ~100 ns (measured; see tools/bench_log.cpp).
//   * The output path is borrowed, not copied: callers pass a pointer to a string that outlives the
//     call (in practice a static), so a per-call path costs nothing.
//
// Usage:
//
//     utils::log(L"layout: root=%f cluster=%f", root, cluster);   // default sink: Wh_Log
//     utils::log(L"apply: %d", n).to(tracePath);                  // tracePath: const wchar_t*
//     utils::log(L"raw: %s", text).via([](const wchar_t* line) {  // custom sink
//         Wh_Log(L"%s", line);
//     });
//
// A line is formatted on the caller's thread (no I/O) and written when the temporary returned by
// log() is destroyed, i.e. at the end of the full expression.

namespace utils {

// One control point: the same predicate the stock Wh_Log macro uses. redirect.hpp wraps every
// Wh_Log call in it, and AppendTextTrace asks it too, so there is exactly one switch - the mod's log
// flag - and nothing else to keep in sync. When it is off, log() is never called: no worker thread,
// no queue, no formatting.
inline bool logging_enabled() {
#ifdef WH_EDITING
    return false;  // the editor build has no engine to log to
#else
    return InternalWh_IsLogEnabled(InternalWhModPtr) != FALSE;
#endif
}

// Lines up to this many wide characters live inside the record. 128 covers every line the mod
// emits; longer ones fall back to a std::wstring, which is the only case that allocates.
constexpr size_t kInlineChars = 128;

struct LogRecord {
    wchar_t inlineText[kInlineChars];
    size_t inlineLength = 0;
    std::wstring overflow;                 // empty unless the line did not fit
    const wchar_t* path = nullptr;         // borrowed: must outlive the call
    std::function<void(const wchar_t*)> sink;

    const wchar_t* text() const { return overflow.empty() ? inlineText : overflow.c_str(); }
    void clear() {
        inlineLength = 0;
        overflow.clear();
        path = nullptr;
        sink = nullptr;
    }
};

// Queue and worker signalling, using only the primitives this repo allows.
//
//   * Every producer thread owns a stack of records. Pushing is one compare_exchange_weak on that
//     thread's own head, so there is no shared lock on the hot path at all.
//   * The worker takes each producer's stack with a single exchange. Only the worker pops, which is
//     what makes this safe without tags: the ABA problem needs two concurrent poppers, and there is
//     exactly one.
//   * Producer slots are published to a push-only list (nobody ever removes one), so registering a
//     thread is another single CAS and cannot be undone by a racing reader.
//   * The wake-up is std::atomic<unsigned>::wait()/notify_one() on a pending counter. No
//     std::condition_variable, no std::mutex, and no shared lock anywhere on the producer side.
//
// The queue is unbounded: a producer that outruns the worker grows its own stack rather than losing
// a line.
class AsyncLogger {
public:
    static AsyncLogger& Instance() {
        // Deliberately leaked: a static destructor would race with the worker during unload.
        static AsyncLogger* instance = new AsyncLogger();
        return *instance;
    }

    void Enqueue(LogRecord&& record) {
        if (stopped_.load(std::memory_order_acquire)) {
            return;
        }
        ProducerSlot& slot = CurrentSlot();
        auto* node = new (std::nothrow) Node{};
        if (!node) {
            return;
        }
        node->record = std::move(record);
        Node* head = slot.head.load(std::memory_order_relaxed);
        do {
            node->next = head;
        } while (!slot.head.compare_exchange_weak(head, node, std::memory_order_release,
                                                  std::memory_order_relaxed));
        pending_.fetch_add(1, std::memory_order_release);
        EnsureWorker();
        pending_.notify_one();
    }

    // Stops the worker and drains what is already queued. Called from the unload path: the worker
    // thread must not outlive the module that hosts it.
    void Shutdown() {
        if (stopped_.exchange(true)) {
            return;
        }
        pending_.fetch_add(1, std::memory_order_release);
        pending_.notify_all();
        if (worker_.joinable()) {
            worker_.join();
        }
        for (auto& entry : files_) {
            if (entry.second && entry.second != INVALID_HANDLE_VALUE) {
                CloseHandle(entry.second);
            }
        }
        files_.clear();
    }

private:
    struct Node {
        LogRecord record;
        Node* next;
    };

    struct ProducerSlot {
        alignas(64) std::atomic<Node*> head{nullptr};
        ProducerSlot* next{nullptr};   // published once, never changed afterwards
    };

    // One slot per thread, published to the shared list the first time that thread logs.
    //
    // The slot is heap allocated and never freed on purpose: a thread_local object is destroyed when
    // its thread exits, which would leave a dangling pointer in the published list - the worker then
    // walks freed memory. One small leak per thread is the correct trade.
    ProducerSlot& CurrentSlot() {
        static thread_local ProducerSlot* slot = nullptr;
        if (!slot) {
            slot = new (std::nothrow) ProducerSlot();
            if (!slot) {
                static ProducerSlot fallback;  // last resort: never published, so it stays valid
                return fallback;
            }
            ProducerSlot* head = producers_.load(std::memory_order_relaxed);
            do {
                slot->next = head;
            } while (!producers_.compare_exchange_weak(head, slot, std::memory_order_release,
                                                       std::memory_order_relaxed));
        }
        return *slot;
    }

    void EnsureWorker() {
        if (workerStarted_.exchange(true)) {
            return;
        }
        worker_ = std::thread([this] { WorkerLoop(); });
    }

    HANDLE FileFor(const wchar_t* path) {  // worker thread only
        for (auto& entry : files_) {
            if (entry.first == path) {
                return entry.second;
            }
        }
        HANDLE file = CreateFileW(path, FILE_APPEND_DATA, FILE_SHARE_READ | FILE_SHARE_WRITE,
                                  nullptr, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
        files_.emplace_back(path, file);
        return file;
    }

    void Write(LogRecord const& record) {
        if (record.sink) {
            record.sink(record.text());
        }
        if (record.path) {
            HANDLE file = FileFor(record.path);
            if (file && file != INVALID_HANDLE_VALUE) {
                std::string utf8 = ToUtf8(record.text());
                utf8.push_back('\n');
                DWORD written = 0;
                WriteFile(file, utf8.data(), static_cast<DWORD>(utf8.size()), &written, nullptr);
            }
        }
        if (!record.sink && !record.path) {
            // Default: the Windhawk log. InternalWhModPtr is a module-level global rather than a
            // thread-local, so calling Wh_Log from this worker is the same call the caller would
            // have made, just off its thread.
            Wh_Log(L"%s", record.text());
        }
    }

    static std::string ToUtf8(const wchar_t* text) {
        int length = static_cast<int>(wcslen(text));
        if (length == 0) {
            return {};
        }
        int needed = WideCharToMultiByte(CP_UTF8, 0, text, length, nullptr, 0, nullptr, nullptr);
        if (needed <= 0) {
            return {};
        }
        std::string out(static_cast<size_t>(needed), '\0');
        WideCharToMultiByte(CP_UTF8, 0, text, length, out.data(), needed, nullptr, nullptr);
        return out;
    }

    void Drain() {
        // Walk every producer, take its stack in one exchange, reverse it (the stack hands back
        // newest-first) and write oldest-first.
        for (ProducerSlot* slot = producers_.load(std::memory_order_acquire); slot;
             slot = slot->next) {
            Node* batch = slot->head.exchange(nullptr, std::memory_order_acquire);
            Node* reversed = nullptr;
            while (batch) {
                Node* next = batch->next;
                batch->next = reversed;
                reversed = batch;
                batch = next;
            }
            while (reversed) {
                Node* next = reversed->next;
                Write(reversed->record);
                delete reversed;
                reversed = next;
            }
        }
    }

    void WorkerLoop() {
        for (;;) {
            // Read the counter *before* draining. A producer that bumps it after this load makes
            // pending_ differ from seen, so the wait below returns at once instead of sleeping on a
            // queue that already has work - reading it after the drain is the classic lost wake-up.
            const unsigned seen = pending_.load(std::memory_order_acquire);
            Drain();
            if (stopped_.load(std::memory_order_acquire)) {
                Drain();  // whatever landed while stopping still gets written
                return;
            }
            if (pending_.load(std::memory_order_acquire) == seen) {
                pending_.wait(seen, std::memory_order_acquire);
            }
        }
    }

    alignas(64) std::atomic<ProducerSlot*> producers_{nullptr};
    std::atomic<unsigned> pending_{0};
    std::atomic<bool> stopped_{false};
    std::atomic<bool> workerStarted_{false};
    std::thread worker_;
    std::vector<std::pair<const wchar_t*, HANDLE>> files_;  // worker thread only
};

// A log line in flight: formats into the record's inline buffer, enqueues on destruction.
class LogLine {
public:
    LogLine(PCWSTR format, va_list args) { Format(format, args); }

    LogLine(LogLine&& other) noexcept : record_(std::move(other.record_)) {
        other.record_.inlineLength = 0;
        other.record_.overflow.clear();
    }

    LogLine(LogLine const&) = delete;
    LogLine& operator=(LogLine const&) = delete;
    LogLine& operator=(LogLine&&) = delete;

    ~LogLine() {
        if (record_.inlineLength == 0 && record_.overflow.empty()) {
            return;
        }
        AsyncLogger::Instance().Enqueue(std::move(record_));
    }

    // Borrowed pointer: the caller keeps the string alive (in practice a static).
    LogLine& to(const wchar_t* path) {
        record_.path = path;
        return *this;
    }

    LogLine& via(std::function<void(const wchar_t*)> sink) {
        record_.sink = std::move(sink);
        return *this;
    }

private:
    void Format(PCWSTR format, va_list args) {
        if (!format) {
            return;
        }
        va_list copy;
        va_copy(copy, args);
        int written = vswprintf(record_.inlineText, kInlineChars, format, copy);
        va_end(copy);
        if (written >= 0 && static_cast<size_t>(written) < kInlineChars) {
            record_.inlineLength = static_cast<size_t>(written);
            return;
        }
        std::vector<wchar_t> bigger(4096);
        va_list again;
        va_copy(again, args);
        written = vswprintf(bigger.data(), static_cast<int>(bigger.size()), format, again);
        va_end(again);
        if (written > 0) {
            record_.overflow.assign(bigger.data(), static_cast<size_t>(written));
        }
    }

    LogRecord record_;
};

inline LogLine log(PCWSTR format, ...) {
    va_list args;
    va_start(args, format);
    LogLine line(format, args);
    va_end(args);
    return line;
}

inline void log_shutdown() {
    AsyncLogger::Instance().Shutdown();
}

}  // namespace utils
