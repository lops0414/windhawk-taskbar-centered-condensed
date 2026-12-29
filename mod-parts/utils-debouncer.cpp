void AppendTextTrace(PCWSTR text);
bool OnUiThread();
void ApplySettings(HWND hTaskbarWnd);
void ApplySettingsFromTaskbarThread();
extern winrt::Windows::System::DispatcherQueue g_uiDispatcherQueue;

std::atomic<bool> g_scheduled_low_priority_update{false};
std::atomic<int> g_debounceDelayMs{100};
winrt::event_token debounceToken{};

bool InitializeDebounce() {
  if (debounceTimer) return true;
  g_already_requested_debounce_initializing = true;
  debounceTimer = DispatcherTimer();
  debounceTimer.Interval(
      winrt::Windows::Foundation::TimeSpan(std::chrono::milliseconds(g_debounceDelayMs.load())));
  debounceToken = debounceTimer.Tick(
      [](winrt::Windows::Foundation::IInspectable const&,
         winrt::Windows::Foundation::IInspectable const&) {
        g_scheduled_low_priority_update = false;
        if (debounceTimer) debounceTimer.Stop();
        if (!g_unloading) ApplySettingsFromTaskbarThread();
      });
  return false;
}

void CleanupDebounce() {
  g_already_requested_debounce_initializing = false;
  if (!debounceTimer) return;
  auto clearOnUi = []() noexcept {
    g_scheduled_low_priority_update = false;
    if (debounceTimer) {
      try {
        debounceTimer.Stop();
      } catch (...) {
      }
      try {
        if (debounceToken) debounceTimer.Tick(debounceToken);
      } catch (...) {
      }
    }
    debounceToken = {};
    debounceTimer = nullptr;
  };
  try {
    if (OnUiThread()) {
      clearOnUi();
    } else if (auto hwnd = FindCurrentProcessTaskbarWnd()) {
      RunFromWindowThread(
          hwnd,
          [](void*) {
            g_scheduled_low_priority_update = false;
            if (debounceTimer) {
              try { debounceTimer.Stop(); } catch (...) {}
              try { if (debounceToken) debounceTimer.Tick(debounceToken); } catch (...) {}
            }
            debounceToken = {};
            debounceTimer = nullptr;
          },
          nullptr);
    }
  } catch (...) {
  }
  if (debounceTimer) clearOnUi();
}

void ApplySettingsDebounced(int delayMs) {
  if (g_unloading) return;
  const bool lowPriority = (delayMs <= 0);
  const int effectiveDelay = lowPriority ? 350 : delayMs;
  g_debounceDelayMs.store(effectiveDelay, std::memory_order_release);

  auto armOnUi = [lowPriority](int ms) {
    if (g_unloading) return;
    if (!debounceTimer) {
      InitializeDebounce();
    }
    if (!debounceTimer) return;
    if (!lowPriority) debounceTimer.Stop();
    debounceTimer.Interval(winrt::Windows::Foundation::TimeSpan{std::chrono::milliseconds(ms)});
    debounceTimer.Start();
  };

  if (OnUiThread()) {
    armOnUi(effectiveDelay);
    return;
  }
  if (g_uiDispatcherQueue) {
    if (g_uiDispatcherQueue.TryEnqueue([armOnUi, effectiveDelay] { armOnUi(effectiveDelay); })) {
      return;
    }
  }
  HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd();
  if (!hTaskbarWnd) return;
  if (!debounceTimer && !g_already_requested_debounce_initializing.exchange(true)) {
    ApplySettings(hTaskbarWnd);
    return;
  }
  // Single cross-thread hop instead of two sequential SendMessage roundtrips.
  const intptr_t packed = (static_cast<intptr_t>(effectiveDelay) << 1) | (lowPriority ? 1 : 0);
  RunFromWindowThread(
      hTaskbarWnd,
      [](void* param) {
        if (g_unloading || !debounceTimer) return;
        const intptr_t v = reinterpret_cast<intptr_t>(param);
        const bool low = (v & 1) != 0;
        const int ms = static_cast<int>(v >> 1);
        if (!low) debounceTimer.Stop();
        debounceTimer.Interval(winrt::Windows::Foundation::TimeSpan{std::chrono::milliseconds(ms)});
        debounceTimer.Start();
      },
      reinterpret_cast<void*>(packed));
}

void ApplySettingsDebounced() { ApplySettingsDebounced(100); }
