void AppendTextTrace(PCWSTR text);
bool OnUiThread();
std::atomic<bool> g_scheduled_low_priority_update = false;
int debounceDelayMs = 300;
winrt::event_token debounceToken{};
void ApplySettings(HWND hTaskbarWnd);
bool InitializeDebounce() {
  if (debounceTimer) return true;
  g_already_requested_debounce_initializing = true;
  debounceTimer = DispatcherTimer();
  debounceTimer.Interval(winrt::Windows::Foundation::TimeSpan(std::chrono::milliseconds(debounceDelayMs)));
  debounceToken = debounceTimer.Tick([](winrt::Windows::Foundation::IInspectable const&, winrt::Windows::Foundation::IInspectable const&) {
    g_scheduled_low_priority_update = false;
    debounceTimer.Stop();
    if (auto debounceHwnd = FindCurrentProcessTaskbarWnd()) {
      Wh_Log(L"Debounce triggered");
      ApplySettings(debounceHwnd);
    }
  });
  return false;
}
void CleanupDebounce() {
  g_already_requested_debounce_initializing = false;
  if (!debounceTimer) return;
  auto clearOnUiThread = []() noexcept {
    g_scheduled_low_priority_update = false;
    if (debounceTimer) {
      try {
        debounceTimer.Stop();
      } catch (...) {
        AppendTextTrace(L"unload-clean: debounce timer.Stop exception no-throw continue");
      }
      try {
        if (debounceToken) debounceTimer.Tick(debounceToken);
      } catch (...) {
        AppendTextTrace(L"unload-clean: debounce Tick detach exception no-throw continue");
      }
    }
    debounceToken = {};
    debounceTimer = nullptr;
  };
  try {
    if (OnUiThread()) {
      clearOnUiThread();
    } else if (auto debounceHwnd = FindCurrentProcessTaskbarWnd()) {
      RunFromWindowThread(debounceHwnd, [](void*) {
        g_scheduled_low_priority_update = false;
        if (debounceTimer) {
          try { debounceTimer.Stop(); } catch (...) {
            AppendTextTrace(L"unload-clean: debounce timer.Stop exception no-throw continue");
          }
          try { if (debounceToken) debounceTimer.Tick(debounceToken); } catch (...) {
            AppendTextTrace(L"unload-clean: debounce Tick detach exception no-throw continue");
          }
        }
        debounceToken = {};
        debounceTimer = nullptr;
      }, nullptr);
    }
  } catch (...) {
    AppendTextTrace(L"unload-clean: debounce cleanup exception no-throw continue");
  }
  if (debounceTimer) {
    AppendTextTrace(L"unload-clean: debounce timer still live after UI pass; clearing defensively");
    clearOnUiThread();
  }
}
void ApplySettingsDebounced(int delayMs) {
  if (g_unloading) {
    return;
  }
  HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd();
  if (!hTaskbarWnd) {
    Wh_Log(L"ApplySettingsDebounced aborted: could not find hTaskbarWnd");
    return;
  }
  if (!debounceTimer) {
    if (!g_already_requested_debounce_initializing) {
      g_already_requested_debounce_initializing = true;
      ApplySettings(hTaskbarWnd);
      Wh_Log(L"ApplySettingsDebounced aborted: debounceTimer is null; initializing");
    }
    return;
  }
  bool lowPriority = false;
  if (delayMs <= 0) {
    lowPriority = true;
    delayMs = 700;
  }
  debounceDelayMs = delayMs;
  if (!lowPriority) RunFromWindowThread(hTaskbarWnd, [](void* pParam) {
  debounceTimer.Stop(); }, 0);
  RunFromWindowThread(
      hTaskbarWnd,
      [](void* pParam) {
        debounceTimer.Interval(winrt::Windows::Foundation::TimeSpan{std::chrono::milliseconds(debounceDelayMs)});
        debounceTimer.Start();
      },
      0);
}
void ApplySettingsDebounced() {
  ApplySettingsDebounced(100); }
