// utils/log.hpp - asynchronous logging for the assembled mod.
//
// `assemble-mod.py` concatenates this file into assembled-mod.cpp right after the imports, so it
// carries no includes of its own and everything here is inline.
//
// Design, in order of importance:
//
//   * No std::mutex, no std::condition_variable, no ring buffer.
//   * Every producer thread owns a lock-free Treiber stack (`ProducerSlot`) registered once on a
//     lock-free `pendingSlots_` stack. Pushing is a single CAS on that thread's own head, with zero
//     shared lock contention on the hot path.
//   * The single worker thread adopts newly registered slots into its private RAII container
//     (`ownedSlots_`), drains each slot with a single atomic exchange, reverses the batch to restore
//     FIFO order, and consumes nodes through RAII (`NodeList` + `std::unique_ptr<Node>`) so sink
//     exceptions cannot leak remaining nodes.
//   * Exited threads retire their slot through a `thread_local` RAII guard (`SlotGuard`) backed by
//     an intrusive atomic refcount (`SlotPtr`). Once the worker observes `retired == true` (acquire)
//     and drains the slot's remaining nodes, it reclaims the slot immediately with no UAF even if
//     `Shutdown()` outlives or precedes thread exit.
//   * Wake-ups use `std::atomic<unsigned>::wait()` / `notify_one()`.
//   * `Enqueue()` and `Shutdown()` synchronize through a single-atomic lifecycle counter
//     (`kStopBit | activeProducers`) wrapped in an RAII `EnqueueGuard`, plus an atomic worker state
//     machine (`Idle -> Starting -> Running -> Stopped`), eliminating shutdown races and ensuring
//     `Shutdown()` drains inline if the worker was never started.
//   * File handles are owned by move-only RAII (`UniqueHandle`), deduplicated by pointer fast-path
//     then `wcscmp`, and cached only when `CreateFileW` succeeds.
//   * Lines up to `kInlineChars` wide live inline inside `LogRecord`; longer lines spill to
//     `std::wstring`. Output paths are borrowed pointers (`const wchar_t*`) with path strings copied
//     into the worker's file table on open.
//
// Usage:
//
//     utils::log(L"layout: root=%f cluster=%f", root, cluster);   // default sink: Wh_Log
//     utils::log(L"apply: %d", n).to(tracePath);                  // tracePath: const wchar_t*
//     utils::log(L"raw: %s", text).via([](const wchar_t* line) {  // custom sink
//         Wh_Log(L"%s", line);
//     });
//
// A line is formatted on the caller's thread (no I/O) and enqueued when the temporary returned by
// `log()` is destroyed, i.e. at the end of the full expression.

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

// Move-only RAII wrapper for a Win32 file HANDLE (normalizes INVALID_HANDLE_VALUE to nullptr).
class UniqueHandle {
public:
    UniqueHandle() = default;
    explicit UniqueHandle(HANDLE handle) noexcept
        : handle_(handle == INVALID_HANDLE_VALUE ? nullptr : handle) {}

    ~UniqueHandle() { reset(); }

    UniqueHandle(UniqueHandle&& other) noexcept
        : handle_(std::exchange(other.handle_, nullptr)) {}

    UniqueHandle& operator=(UniqueHandle&& other) noexcept {
        if (this != &other) {
            reset(std::exchange(other.handle_, nullptr));
        }
        return *this;
    }

    UniqueHandle(UniqueHandle const&) = delete;
    UniqueHandle& operator=(UniqueHandle const&) = delete;

    HANDLE get() const noexcept { return handle_; }
    explicit operator bool() const noexcept { return handle_ != nullptr; }

    void reset(HANDLE handle = nullptr) noexcept {
        if (handle_) {
            CloseHandle(handle_);
        }
        handle_ = (handle == INVALID_HANDLE_VALUE) ? nullptr : handle;
    }

private:
    HANDLE handle_ = nullptr;
};

class AsyncLogger {
public:
    static AsyncLogger& Instance() {
        static AsyncLogger instance;
        return instance;
    }

    AsyncLogger(AsyncLogger const&) = delete;
    AsyncLogger& operator=(AsyncLogger const&) = delete;

    ~AsyncLogger() { Shutdown(); }

    void Enqueue(LogRecord&& record) {
        EnqueueGuard guard(lifecycle_);
        if (!guard) {
            return;
        }
        ProducerSlot* slot = CurrentSlot();
        if (!slot) {
            return;  // OOM: drop cleanly rather than pushing to an unpublished fallback slot
        }
        std::unique_ptr<Node> ownedNode(new (std::nothrow) Node{});
        if (!ownedNode) {
            return;
        }
        ownedNode->record = std::move(record);
        Node* node = ownedNode.release();
        Node* head = slot->head.load(std::memory_order_relaxed);
        do {
            node->next = head;
        } while (!slot->head.compare_exchange_weak(head, node, std::memory_order_release,
                                                   std::memory_order_relaxed));
        pending_.fetch_add(1, std::memory_order_release);
        EnsureWorker();
        pending_.notify_one();
    }

    // Idempotent, race-free shutdown: blocks new Enqueue() calls, waits for in-flight producers,
    // stops and joins the worker (or drains inline if the worker never started), and releases all
    // queued nodes, adopted producer slots, and open file handles.
    void Shutdown() {
        const uint32_t prev = lifecycle_.fetch_or(kStopBit, std::memory_order_acq_rel);
        if ((prev & kStopBit) != 0) {
            while (!shutdownDone_.load(std::memory_order_acquire)) {
                shutdownDone_.wait(false, std::memory_order_acquire);
            }
            return;
        }

        // Wait until every in-flight EnqueueGuard has exited (zero active producers, zero threads in
        // CurrentSlot() or EnsureWorker()).
        uint32_t cur = prev | kStopBit;
        while (cur != kStopBit) {
            lifecycle_.wait(cur, std::memory_order_acquire);
            cur = lifecycle_.load(std::memory_order_acquire);
        }

        // Now that no producer can push or spawn a worker, signal the worker to finish draining.
        workerStop_.store(true, std::memory_order_release);
        const WorkerState ws = workerState_.load(std::memory_order_acquire);
        if (ws == WorkerState::Running) {
            pending_.fetch_add(1, std::memory_order_release);
            pending_.notify_all();
            if (worker_.joinable()) {
                worker_.join();
            }
        } else {
            // Worker was never started (or thread creation failed): drain everything inline.
            Drain(true);
        }

        // Final cleanup of any remaining slots/nodes and RAII release of all file handles.
        Drain(true);
        ownedSlots_.clear();
        ownedSlots_.shrink_to_fit();
        files_.clear();
        files_.shrink_to_fit();

        workerState_.store(WorkerState::Stopped, std::memory_order_release);
        shutdownDone_.store(true, std::memory_order_release);
        shutdownDone_.notify_all();
    }

private:
    static constexpr uint32_t kStopBit = 0x80000000u;

    enum class WorkerState : uint8_t {
        Idle = 0,
        Starting = 1,
        Running = 2,
        Stopped = 3,
    };

    // RAII scope guard pairing an atomic stop bit with an active-producer count in one word.
    class EnqueueGuard {
    public:
        explicit EnqueueGuard(std::atomic<uint32_t>& lifecycle) noexcept : lifecycle_(lifecycle) {
            uint32_t cur = lifecycle_.load(std::memory_order_acquire);
            while ((cur & kStopBit) == 0) {
                if (lifecycle_.compare_exchange_weak(cur, cur + 1, std::memory_order_acq_rel,
                                                     std::memory_order_acquire)) {
                    active_ = true;
                    return;
                }
            }
        }

        ~EnqueueGuard() {
            if (active_) {
                const uint32_t prev = lifecycle_.fetch_sub(1, std::memory_order_release);
                if (prev == (kStopBit | 1u)) {
                    lifecycle_.notify_all();
                }
            }
        }

        explicit operator bool() const noexcept { return active_; }

        EnqueueGuard(EnqueueGuard const&) = delete;
        EnqueueGuard& operator=(EnqueueGuard const&) = delete;

    private:
        std::atomic<uint32_t>& lifecycle_;
        bool active_ = false;
    };

    struct Node {
        LogRecord record;
        Node* next = nullptr;
    };

    // RAII owner for an intrusive Node linked list; prevents leaks if a sink throws.
    class NodeList {
    public:
        NodeList() = default;
        explicit NodeList(Node* head) noexcept : head_(head) {}
        ~NodeList() { clear(); }

        NodeList(NodeList const&) = delete;
        NodeList& operator=(NodeList const&) = delete;

        void reverse() noexcept {
            Node* rev = nullptr;
            while (head_) {
                Node* next = head_->next;
                head_->next = rev;
                rev = head_;
                head_ = next;
            }
            head_ = rev;
        }

        std::unique_ptr<Node> pop() noexcept {
            if (!head_) {
                return nullptr;
            }
            Node* node = head_;
            head_ = node->next;
            node->next = nullptr;
            return std::unique_ptr<Node>(node);
        }

        void clear() noexcept {
            while (head_) {
                Node* next = head_->next;
                delete head_;
                head_ = next;
            }
        }

    private:
        Node* head_ = nullptr;
    };

    // Intrusively refcounted producer slot: 1 ref owned by the producer's thread_local SlotGuard,
    // 1 ref transferred to AsyncLogger via `pendingSlots_` -> `ownedSlots_`.
    struct ProducerSlot {
        alignas(64) std::atomic<Node*> head{nullptr};
        ProducerSlot* nextPending{nullptr};
        std::atomic<bool> retired{false};
        std::atomic<uint32_t> refs{2};
    };

    struct SlotDeleter {
        void operator()(ProducerSlot* slot) const noexcept {
            if (slot && slot->refs.fetch_sub(1, std::memory_order_acq_rel) == 1) {
                // Defensive cleanup in case anything remained attached.
                NodeList leftover(slot->head.exchange(nullptr, std::memory_order_acquire));
                delete slot;
            }
        }
    };

    using SlotPtr = std::unique_ptr<ProducerSlot, SlotDeleter>;

    // Thread-local RAII guard: marks the thread's slot retired on thread exit so the worker can
    // reclaim it once drained, and drops the thread's own ref safely even if Shutdown() already ran.
    struct SlotGuard {
        SlotPtr slot;

        ~SlotGuard() {
            if (slot) {
                slot->retired.store(true, std::memory_order_release);
            }
        }
    };

    struct OpenFile {
        const wchar_t* borrowedPtr{nullptr};
        std::wstring path;
        UniqueHandle handle;
    };

    AsyncLogger() = default;

    ProducerSlot* CurrentSlot() {
        static thread_local SlotGuard guard;
        if (!guard.slot) {
            ProducerSlot* raw = new (std::nothrow) ProducerSlot();
            if (!raw) {
                return nullptr;
            }
            // Ref #1 stays in thread_local `guard.slot`; Ref #2 transfers into `pendingSlots_`.
            guard.slot.reset(raw);
            ProducerSlot* head = pendingSlots_.load(std::memory_order_relaxed);
            do {
                raw->nextPending = head;
            } while (!pendingSlots_.compare_exchange_weak(head, raw, std::memory_order_release,
                                                          std::memory_order_relaxed));
        }
        return guard.slot.get();
    }

    void EnsureWorker() {
        WorkerState expected = WorkerState::Idle;
        if (!workerState_.compare_exchange_strong(expected, WorkerState::Starting,
                                                  std::memory_order_acq_rel,
                                                  std::memory_order_acquire)) {
            return;
        }
        try {
            worker_ = std::thread([this] { WorkerLoop(); });
            workerState_.store(WorkerState::Running, std::memory_order_release);
        } catch (...) {
            workerState_.store(WorkerState::Idle, std::memory_order_release);
        }
    }

    void AdoptPendingSlots() {
        ProducerSlot* incoming = pendingSlots_.exchange(nullptr, std::memory_order_acquire);
        while (incoming) {
            SlotPtr slot(incoming);  // RAII owns Ref #2 immediately
            incoming = slot->nextPending;
            slot->nextPending = nullptr;
            try {
                ownedSlots_.push_back(std::move(slot));
            } catch (...) {
                // On OOM, drain before `slot` releases Ref #2 via RAII so no nodes leak.
                DrainSlot(*slot);
            }
        }
    }

    HANDLE FileFor(const wchar_t* path) {  // worker thread (or post-join Shutdown) only
        if (!path || *path == L'\0') {
            return nullptr;
        }
        // Fast path: identical borrowed pointer (e.g. static TraceFilePath()).
        for (auto const& entry : files_) {
            if (entry.borrowedPtr == path) {
                return entry.handle.get();
            }
        }
        // Fallback: same path content at a different address.
        for (auto const& entry : files_) {
            if (wcscmp(entry.path.c_str(), path) == 0) {
                return entry.handle.get();
            }
        }
        UniqueHandle file(CreateFileW(path, FILE_APPEND_DATA, FILE_SHARE_READ | FILE_SHARE_WRITE,
                                      nullptr, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr));
        if (!file) {
            return nullptr;  // never cache INVALID_HANDLE_VALUE
        }
        HANDLE raw = file.get();
        files_.push_back(OpenFile{path, std::wstring(path), std::move(file)});
        return raw;
    }

    void Write(LogRecord const& record) {
        if (record.sink) {
            record.sink(record.text());
        }
        if (record.path) {
            HANDLE file = FileFor(record.path);
            if (file) {
                std::string utf8 = ToUtf8(record.text());
                utf8.push_back('\n');
                DWORD written = 0;
                WriteFile(file, utf8.data(), static_cast<DWORD>(utf8.size()), &written, nullptr);
            }
        }
        if (!record.sink && !record.path) {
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

    void DrainSlot(ProducerSlot& slot) {
        NodeList batch(slot.head.exchange(nullptr, std::memory_order_acquire));
        batch.reverse();
        while (auto node = batch.pop()) {
            try {
                Write(node->record);
            } catch (...) {
                // Keep draining remaining nodes; `node` and `batch` clean up via RAII.
            }
        }
    }

    void Drain(bool reclaimAllRetired) {
        AdoptPendingSlots();
        size_t i = 0;
        while (i < ownedSlots_.size()) {
            ProducerSlot& slot = *ownedSlots_[i];
            // Load `retired` (acquire) *before* draining `head`: since the producer thread's final
            // push is sequenced-before `retired.store(true, release)`, observing `retired == true`
            // guarantees `DrainSlot` sees every node that thread will ever push.
            const bool retired = slot.retired.load(std::memory_order_acquire);
            DrainSlot(slot);
            if (retired && reclaimAllRetired) {
                if (i + 1 < ownedSlots_.size()) {
                    ownedSlots_[i] = std::move(ownedSlots_.back());
                }
                ownedSlots_.pop_back();
                continue;
            }
            ++i;
        }
    }

    void WorkerLoop() {
        for (;;) {
            // Read the counter *before* draining to avoid lost wake-ups.
            const unsigned seen = pending_.load(std::memory_order_acquire);
            Drain(true);
            if (workerStop_.load(std::memory_order_acquire)) {
                Drain(true);  // all in-flight producers have exited before workerStop_ is set
                return;
            }
            if (pending_.load(std::memory_order_acquire) == seen) {
                pending_.wait(seen, std::memory_order_acquire);
            }
        }
    }

    alignas(64) std::atomic<ProducerSlot*> pendingSlots_{nullptr};
    alignas(64) std::atomic<uint32_t> lifecycle_{0};  // kStopBit | activeProducerCount
    std::atomic<unsigned> pending_{0};
    std::atomic<bool> workerStop_{false};
    std::atomic<bool> shutdownDone_{false};
    std::atomic<WorkerState> workerState_{WorkerState::Idle};
    std::thread worker_;
    std::vector<SlotPtr> ownedSlots_;  // worker thread (or post-join Shutdown) only
    std::vector<OpenFile> files_;      // worker thread (or post-join Shutdown) only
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
