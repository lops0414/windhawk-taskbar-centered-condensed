// ===========================================================================
// WinDock core (redesigned: event-driven zero-idle-wakeup, single-clock rig,
// generation-stamped styling, weak-ref undo log, zero hot-path allocations).
// ===========================================================================

using StartDocked__StartSizingFrame_UpdateWindowRegion_WithArgs_t =
    void(WINAPI*)(void* pThis, winrt::Windows::Foundation::Size param1);
StartDocked__StartSizingFrame_UpdateWindowRegion_WithArgs_t
    StartDocked__StartSizingFrame_UpdateWindowRegion_WithArgs_Original;
void WINAPI StartDocked__StartSizingFrame_UpdateWindowRegion_WithArgs_Hook(
    void* pThis, winrt::Windows::Foundation::Size param1) {
  StartDocked__StartSizingFrame_UpdateWindowRegion_WithArgs_Original(pThis, param1);
  if (g_lastRecordedStartMenuWidth != static_cast<int>(param1.Width)) {
    g_lastRecordedStartMenuWidth = static_cast<int>(param1.Width);
    Wh_SetIntValue(L"lastRecordedStartMenuWidth", g_lastRecordedStartMenuWidth);
  }
}

// ---------------------------------------------------------------------------
// Timing & gated trace infrastructure
// ---------------------------------------------------------------------------
std::atomic<int64_t> g_initStartMs{0};
std::atomic<int64_t> g_initPreloadMs{0};
std::atomic<int64_t> g_initHooksDoneMs{0};
std::atomic<int64_t> g_afterInitStartMs{0};
std::atomic<int64_t> g_afterInitTbIconMs{0};
std::atomic<int64_t> g_afterInitStartBtnMs{0};
std::atomic<bool> g_initTimingLogged{false};
std::atomic<bool> g_backgroundWorkersTerminal{false};
extern bool g_PartialMode;
bool g_layoutTraceEnabled{false};

int64_t NowMs() {
  return std::chrono::duration_cast<std::chrono::milliseconds>(
             std::chrono::steady_clock::now().time_since_epoch())
      .count();
}

int64_t NowQpcUs() {
  static const int64_t freq = [] {
    LARGE_INTEGER f{};
    QueryPerformanceFrequency(&f);
    return f.QuadPart > 0 ? f.QuadPart : 10000000LL;
  }();
  LARGE_INTEGER c{};
  QueryPerformanceCounter(&c);
  return (c.QuadPart * 1000000LL) / freq;
}

int64_t WallClockMs() {
  FILETIME ft{};
  GetSystemTimeAsFileTime(&ft);
  ULARGE_INTEGER v{};
  v.LowPart = ft.dwLowDateTime;
  v.HighPart = ft.dwHighDateTime;
  return static_cast<int64_t>(v.QuadPart / 10000ULL - 11644473600000ULL);
}

std::wstring const& TempDir() {
  static const std::wstring dir = [] {
    wchar_t buf[MAX_PATH]{};
    GetTempPathW(MAX_PATH, buf);
    return std::wstring(buf);
  }();
  return dir;
}

std::wstring TempPathFor(PCWSTR name) { return TempDir() + name; }

const wchar_t* TraceFilePath() {
  static const std::wstring path = TempPathFor(L"windock-apply-trace.txt");
  return path.c_str();
}

bool LayoutTraceMarker() {
  static const std::wstring path = TempPathFor(L"windock-layout-trace");
  return GetFileAttributesW(path.c_str()) != INVALID_FILE_ATTRIBUTES;
}

void AppendTextTrace(PCWSTR text) {
  if (!text || !utils::logging_enabled()) return;
  static constexpr PCWSTR kWallPrefixes[] = {
      L"rig:",          L"rig-arm:",        L"rig-child:",       L"rig-child-new:",
      L"overlap:",      L"overlap-measured:", L"lprobe:",        L"pad-eq:",
      L"pillwrite:",    L"v-align:",        L"v-align-reassert:", L"layout-sync:",
      L"tray-size:",    L"trayY:",          L"trayY-assert:",    L"dock-gap:",
      L"dock-gap-worker:", L"hit-rgn:",     L"apply-perf:",      L"unload:",
      L"unload-clean:", L"undo-log:",       L"undo-carrier:",    L"uninit:",
      L"init-timing:",  L"unload-timing:",  L"uninit-timing:",   L"tbicon-timing:",
      L"abm-timing:",   L"after-init-timing:",
  };
  bool needsWall = false;
  for (PCWSTR prefix : kWallPrefixes) {
    if (wcsncmp(text, prefix, wcslen(prefix)) == 0) {
      needsWall = true;
      break;
    }
  }
  if (needsWall) {
    wchar_t stamped[1024];
    swprintf_s(stamped, L"[wall=%lld] %s", static_cast<long long>(WallClockMs()), text);
    utils::log(L"%s", stamped).to(TraceFilePath());
  } else {
    utils::log(L"%s", text).to(TraceFilePath());
  }
}

std::atomic<int> g_arrangeHookCalls{0};
void AppendApplyTrace(PCWSTR tag, double cluster, unsigned int childrenWidth,
                      double offsetTaskbar, double offsetTray, double offsetWidget,
                      double dockWidth, double dockLeft) {
  if (!utils::logging_enabled()) return;
  wchar_t line[512];
  swprintf_s(line,
             L"%lld %s: cluster=%.1f childrenWidth=%u offsets=%.1f,%.1f,%.1f "
             L"dock=%.1f dockLeft=%.1f arrangeHook=%d",
             static_cast<long long>(NowMs()), tag, cluster, childrenWidth, offsetTaskbar,
             offsetTray, offsetWidget, dockWidth, dockLeft, g_arrangeHookCalls.load());
  utils::log(L"%s", line).to(TraceFilePath());
}

// Forward declarations
bool SyncNotificationCenterWindowPosition(bool restoreOriginal);
bool SyncControlCenterWindowPosition(bool restoreOriginal);
void TraceShellExperienceHostWindows();
void RunUndoLog();
void RunUndoLogOnUiThread();
void RunUndoLogAndReleaseOnUiThread();
void ReleaseUiOwnedReferencesOnUiThread();
void RememberUiDispatcherQueue();
void RefreshCachedFlyoutSettings();
void RecordUndo(std::wstring key, std::function<void()> undo);
void ApplySettings(HWND hTaskbarWnd);
bool ApplyStyle(FrameworkElement const& xamlRootContent, std::wstring monitorName,
                bool fast);
HWND FindNotificationCenterWindow();
HWND FindControlCenterWindow();

// ---------------------------------------------------------------------------
// R30: Event-driven DockGapAppBar (0.0 Hz idle wakeups once settled)
// ---------------------------------------------------------------------------
constexpr UINT kDockGapAppBarCallback = WM_USER + 0x57;
constexpr PCWSTR kDockGapAppBarClass = L"WinDockR30GapAppBar";
std::thread g_dockGapThread;
std::atomic<bool> g_dockGapStop{false};
std::atomic<HANDLE> g_dockGapWakeEvent{nullptr};
std::atomic<int> g_dockGapTargetBottomPx{0};
std::atomic<int> g_dockGapAppliedBottomPx{0};
std::atomic<double> g_dockGapPillTopDip{0.0};
std::atomic<double> g_dockGapPillBottomDip{0.0};
std::atomic<double> g_dockGapScreenBottomDip{0.0};
std::atomic<double> g_dockGapTargetTopDip{0.0};
std::atomic<double> g_dockGapExpectedGapDip{0.0};
std::atomic<int> g_dockGapOffsetY{0};
std::atomic<double> g_dockGapScale{1.0};

int MeasureMaximizedVisibleBottomImpl(HWND ownWindow) {
  std::pair<int, HWND> state{0, ownWindow};
  EnumWindows(
      [](HWND hWnd, LPARAM lParam) -> BOOL {
        auto* out = reinterpret_cast<std::pair<int, HWND>*>(lParam);
        if (!hWnd || hWnd == out->second || !IsWindowVisible(hWnd) || !IsZoomed(hWnd)) {
          return TRUE;
        }
        DWORD cloaked = 0;
        if (SUCCEEDED(DwmGetWindowAttribute(hWnd, DWMWA_CLOAKED, &cloaked, sizeof(cloaked))) &&
            cloaked != 0) {
          return TRUE;
        }
        RECT visible{};
        if (SUCCEEDED(DwmGetWindowAttribute(hWnd, DWMWA_EXTENDED_FRAME_BOUNDS, &visible,
                                            sizeof(visible))) &&
            visible.right > visible.left && visible.bottom > visible.top) {
          out->first = std::max(out->first, static_cast<int>(visible.bottom));
        }
        return TRUE;
      },
      reinterpret_cast<LPARAM>(&state));
  return state.first;
}

void TraceDockGap(int maxBottomPx, PCWSTR phase) {
  const double scale = g_dockGapScale.load();
  if (!(scale > 0.01)) return;
  const double maxBottom = static_cast<double>(maxBottomPx) / scale;
  const double pillTop = g_dockGapPillTopDip.load();
  const double pillBottom = g_dockGapPillBottomDip.load();
  const double screenBottom = g_dockGapScreenBottomDip.load();
  const double gapTop = pillTop - maxBottom;
  const double gapBottom = screenBottom - pillBottom;
  const double delta = std::abs(gapTop - gapBottom);
  const double expectedGap = g_dockGapExpectedGapDip.load();
  const bool pass = maxBottomPx > 0 && gapTop > 0.0 && delta <= 1.0 &&
                    std::abs(gapTop - expectedGap) <= 1.0 &&
                    std::abs(gapBottom - expectedGap) <= 1.0;
  wchar_t line[512];
  swprintf_s(line,
             L"dock-gap: phase=%s maxBottom=%.2f pillTop=%.2f pillBottom=%.2f screenBottom=%.2f "
             L"gapTop=%.2f gapBottom=%.2f delta=%.2f offsetY=%d expectedGap=%.2f result=%s "
             L"targetBottomDip=%.2f appliedBottomPx=%d",
             phase, maxBottom, pillTop, pillBottom, screenBottom, gapTop, gapBottom, delta,
             g_dockGapOffsetY.load(), expectedGap, pass ? L"OK" : L"FAIL",
             g_dockGapTargetTopDip.load(), g_dockGapAppliedBottomPx.load());
  AppendTextTrace(line);
}

LRESULT CALLBACK DockGapAppBarProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam) {
  return (msg == kDockGapAppBarCallback) ? 0 : DefWindowProcW(hWnd, msg, wParam, lParam);
}

void WakeDockGapAppBar() {
  if (HANDLE ev = g_dockGapWakeEvent.load(std::memory_order_acquire)) {
    SetEvent(ev);
  }
}

void PublishDockGapReservation(HWND taskbarWnd, double scale, double pillTopDip,
                               double pillBottomDip) {
  if (g_PartialMode || g_unloading || !taskbarWnd || !(scale > 0.01)) return;
  HMONITOR monitor = MonitorFromWindow(taskbarWnd, MONITOR_DEFAULTTONEAREST);
  MONITORINFO info{sizeof(info)};
  if (!GetMonitorInfoW(monitor, &info)) return;
  const double screenBottomDip = static_cast<double>(info.rcMonitor.bottom) / scale;
  const signed int effectiveOffset =
      (g_unloading || g_settings.userDefinedFlatTaskbarBottomCorners ||
       g_settings.userDefinedFullWidthTaskbarBackground)
          ? 0
          : static_cast<signed int>(g_settings.userDefinedTaskbarOffsetY);
  const int offsetYSetting = effectiveOffset < 0 ? -effectiveOffset : 0;
  const double expectedGapDip = static_cast<double>(offsetYSetting) * 2.0;
  const double desiredMaxBottomDip = pillTopDip - expectedGapDip;
  const int targetPx = static_cast<int>(std::llround(desiredMaxBottomDip * scale));
  g_dockGapExpectedGapDip.store(expectedGapDip);
  g_dockGapOffsetY.store(offsetYSetting);
  g_dockGapPillTopDip.store(pillTopDip);
  g_dockGapPillBottomDip.store(pillBottomDip);
  g_dockGapScreenBottomDip.store(screenBottomDip);
  g_dockGapTargetTopDip.store(desiredMaxBottomDip);
  g_dockGapScale.store(scale);
  if (g_dockGapTargetBottomPx.exchange(targetPx) != targetPx) {
    WakeDockGapAppBar();
  }
}

void StartDockGapAppBar() {
  if (g_PartialMode || g_unloading || g_backgroundWorkersTerminal.load() ||
      g_dockGapThread.joinable()) {
    return;
  }
  g_dockGapStop = false;
  HANDLE wakeEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
  if (HANDLE oldEv = g_dockGapWakeEvent.exchange(wakeEvent, std::memory_order_acq_rel)) {
    CloseHandle(oldEv);
  }
  g_dockGapThread = std::thread([wakeEvent] {
    AppendTextTrace(L"dock-gap-worker: begin");
    const HRESULT comHr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    WNDCLASSEXW wc{sizeof(wc)};
    wc.lpfnWndProc = &DockGapAppBarProc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = kDockGapAppBarClass;
    ATOM atom = RegisterClassExW(&wc);
    if (!atom && GetLastError() != ERROR_CLASS_ALREADY_EXISTS) {
      if (SUCCEEDED(comHr)) CoUninitialize();
      return;
    }
    HWND hwnd = CreateWindowExW(0, kDockGapAppBarClass, L"WinDock R30 reserved gap", WS_POPUP,
                                0, 0, 0, 0, nullptr, nullptr, wc.hInstance, nullptr);
    if (!hwnd) {
      if (atom) UnregisterClassW(kDockGapAppBarClass, wc.hInstance);
      if (SUCCEEDED(comHr)) CoUninitialize();
      return;
    }
    APPBARDATA abd{sizeof(abd)};
    abd.hWnd = hwnd;
    abd.uCallbackMessage = kDockGapAppBarCallback;
    SetLastError(0);
    BOOL registered = SHAppBarMessage(ABM_NEW, &abd);
    int regAttempts = 1;
    ULONGLONG lastRegTry = GetTickCount64();
    if (utils::logging_enabled()) {
      wchar_t regLine[192];
      swprintf_s(regLine, L"dock-gap-worker: ABM_NEW result=%d err=%lu hwnd=%p comHr=0x%08X",
                 registered ? 1 : 0, registered ? 0UL : GetLastError(), hwnd,
                 static_cast<unsigned>(comHr));
      AppendTextTrace(regLine);
    }
    int appliedTarget = 0;
    int lastLoggedBottom = -1;
    ULONGLONG lastAppliedTick = 0;
    HMONITOR monitor = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
    MONITORINFO info{sizeof(info)};
    if (!GetMonitorInfoW(monitor, &info)) info = {};

    while (!g_dockGapStop.load()) {
      MSG msg{};
      while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
        TranslateMessage(&msg);
        DispatchMessageW(&msg);
      }
      const int target = g_dockGapTargetBottomPx.load();
      const ULONGLONG retryInterval = (regAttempts < 20) ? 25 : 100;
      if (!registered && target > 0 && GetTickCount64() - lastRegTry >= retryInterval) {
        lastRegTry = GetTickCount64();
        ++regAttempts;
        SetLastError(0);
        registered = SHAppBarMessage(ABM_NEW, &abd);
      }
      if (registered && target > 0 && target != appliedTarget) {
        abd.uEdge = ABE_BOTTOM;
        abd.rc = {info.rcMonitor.left, target, info.rcMonitor.right, info.rcMonitor.bottom};
        SHAppBarMessage(ABM_QUERYPOS, &abd);
        abd.uEdge = ABE_BOTTOM;
        abd.rc.top = target;
        const UINT_PTR setResult = SHAppBarMessage(ABM_SETPOS, &abd);
        appliedTarget = target;
        g_dockGapAppliedBottomPx.store(target);
        lastAppliedTick = GetTickCount64();
        lastLoggedBottom = -1;
        if (utils::logging_enabled()) {
          wchar_t line[256];
          swprintf_s(line,
                     L"dock-gap-worker: ABM_SETPOS result=%llu target=%d rect=[%ld,%ld,%ld,%ld]",
                     static_cast<unsigned long long>(setResult), target, abd.rc.left, abd.rc.top,
                     abd.rc.right, abd.rc.bottom);
          AppendTextTrace(line);
        }
      }
      const bool traceOn = utils::logging_enabled();
      if (traceOn && appliedTarget > 0 && GetTickCount64() - lastAppliedTick > 80) {
        const int measured = MeasureMaximizedVisibleBottomImpl(hwnd);
        if (measured > 0 && measured != lastLoggedBottom) {
          lastLoggedBottom = measured;
          TraceDockGap(measured, L"reserved");
        }
      }
      if (g_dockGapStop.load()) break;
      // Event-driven: sleep INFINITE once registered and settled (0.0 Hz idle wakeups).
      DWORD waitMs = INFINITE;
      if (!registered && target > 0) {
        waitMs = 25;
      } else if (traceOn && appliedTarget > 0 && lastLoggedBottom < 0) {
        waitMs = 85;
      }
      if (wakeEvent) {
        MsgWaitForMultipleObjects(1, &wakeEvent, FALSE, waitMs, QS_ALLINPUT);
      } else {
        Sleep(waitMs == INFINITE ? 100 : waitMs);
      }
    }
    int64_t abmRemoveMs = 0;
    if (registered) {
      const int64_t tRm0 = NowMs();
      const BOOL removed = SHAppBarMessage(ABM_REMOVE, &abd);
      abmRemoveMs = NowMs() - tRm0;
      AppendTextTrace(removed ? L"dock-gap-worker: ABM_REMOVE ok native work area restored"
                              : L"dock-gap-worker: ABM_REMOVE failed");
    }
    g_dockGapAppliedBottomPx.store(0);
    const int64_t tDest0 = NowMs();
    DestroyWindow(hwnd);
    const int64_t destroyMs = NowMs() - tDest0;
    if (atom) UnregisterClassW(kDockGapAppBarClass, wc.hInstance);
    if (SUCCEEDED(comHr)) CoUninitialize();
    if (utils::logging_enabled()) {
      wchar_t line[160];
      swprintf_s(line, L"abm-timing: remove=%lldms destroy=%lldms",
                 static_cast<long long>(abmRemoveMs), static_cast<long long>(destroyMs));
      AppendTextTrace(line);
    }
    AppendTextTrace(L"dock-gap-worker: end");
  });
}

void SignalDockGapAppBarStop() {
  g_dockGapStop = true;
  WakeDockGapAppBar();
}

void JoinDockGapAppBar() {
  SignalDockGapAppBarStop();
  if (g_dockGapThread.joinable()) g_dockGapThread.join();
  if (HANDLE ev = g_dockGapWakeEvent.exchange(nullptr, std::memory_order_acq_rel)) {
    CloseHandle(ev);
  }
}

void StopDockGapAppBar() { JoinDockGapAppBar(); }

// ---------------------------------------------------------------------------
// Weak-reference Undo Log & XAML UI thread barrier
// Every undo lambda captures weak_ref<T> so closed TaskListButtons never leak.
// ---------------------------------------------------------------------------
std::vector<std::pair<std::wstring, std::function<void()>>> g_undoLog;
std::unordered_set<std::wstring> g_undoKeys;

std::wstring UndoKey(void const* element, PCWSTR property) {
  wchar_t buffer[96]{};
  swprintf_s(buffer, L"%p.%s", element, property);
  return buffer;
}

void RecordUndo(std::wstring key, std::function<void()> undo) {
  if (!g_undoKeys.insert(key).second) return;
  g_undoLog.emplace_back(std::move(key), std::move(undo));
}

template <typename T>
void SetOnce(std::wstring const& key, T newValue, std::function<T()> get,
             std::function<void(T)> set) {
  if (g_undoKeys.insert(key).second) {
    const T original = get();
    g_undoLog.emplace_back(key, [set, original] { set(original); });
  }
  set(newValue);
}

void RunOnce(std::wstring const& key, std::function<void()> apply, std::function<void()> undo) {
  if (g_undoKeys.insert(key).second) {
    g_undoLog.emplace_back(key, std::move(undo));
  }
  apply();
}

void RecordVisualOffsetVectorOnce(FrameworkElement const& owner,
                                  winrt::Windows::UI::Composition::Visual const& visual,
                                  PCWSTR traceLabel) {
  if (!owner || !visual) return;
  const std::wstring key = UndoKey(winrt::get_abi(visual), L"compositionOffset");
  if (!g_undoKeys.insert(key).second) return;
  const auto original = visual.Offset();
  auto weakOwner = winrt::make_weak(owner);
  g_undoLog.emplace_back(key, [weakOwner, original, traceLabel] {
    auto el = weakOwner.get();
    if (!el) return;
    auto v = winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::GetElementVisual(el);
    if (!v) return;
    if (utils::logging_enabled()) {
      wchar_t line[240];
      swprintf_s(line, L"undo-carrier: %s original=(%.2f,%.2f,%.2f) restore", traceLabel,
                 static_cast<double>(original.x), static_cast<double>(original.y),
                 static_cast<double>(original.z));
      AppendTextTrace(line);
    }
    v.StopAnimation(L"Offset");
    v.Offset(original);
  });
}

void RecordVisualOffsetOnce(FrameworkElement const& owner,
                            winrt::Windows::UI::Composition::Visual const& visual) {
  if (!owner || !visual) return;
  const std::wstring key = UndoKey(winrt::get_abi(visual), L"compositionOffset");
  if (!g_undoKeys.insert(key).second) return;
  const auto original = visual.Offset();
  auto weakOwner = winrt::make_weak(owner);
  void* abi = winrt::get_abi(visual);
  g_undoLog.emplace_back(key, [weakOwner, original, abi] {
    auto el = weakOwner.get();
    if (!el) return;
    auto v = winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::GetElementVisual(el);
    if (!v) return;
    if (utils::logging_enabled()) {
      wchar_t line[240];
      swprintf_s(line, L"undo-carrier: visual=%p original=(%.2f,%.2f,%.2f) restore", abi,
                 static_cast<double>(original.x), static_cast<double>(original.y),
                 static_cast<double>(original.z));
      AppendTextTrace(line);
    }
    v.StopAnimation(L"Offset");
    v.Offset(original);
  });
}

void ClearDpOnUndoOnce(FrameworkElement const& element, DependencyProperty const& property,
                       PCWSTR label) {
  if (!element || !property) return;
  const std::wstring key = UndoKey(winrt::get_abi(element), label);
  if (!g_undoKeys.insert(key).second) return;
  auto weakEl = winrt::make_weak(element);
  g_undoLog.emplace_back(key, [weakEl, property] {
    if (auto el = weakEl.get()) el.ClearValue(property);
  });
}

void ClearStringOnUndoOnce(FrameworkElement const& element, std::wstring type,
                           std::wstring property, bool isXamlValue) {
  if (!element) return;
  const std::wstring key = UndoKey(winrt::get_abi(element), property.c_str());
  if (!g_undoKeys.insert(key).second) return;
  auto weakEl = winrt::make_weak(element);
  g_undoLog.emplace_back(key, [weakEl, type = std::move(type), property = std::move(property),
                               isXamlValue] {
    auto el = weakEl.get();
    if (!el) return;
    if (!ClearElementPropertyFromString(el, type, property, isXamlValue)) {
      throw winrt::hresult_error(E_FAIL);
    }
  });
}

winrt::Windows::System::DispatcherQueue g_uiDispatcherQueue{nullptr};
HWND g_uiTaskbarHwnd = nullptr;
std::atomic<DWORD> g_uiThreadId{0};
std::atomic<bool> g_undoUiTimedOut{false};
constexpr DWORD kUndoUiTimeoutMs = 5000;

bool OnUiThread() {
  const DWORD id = g_uiThreadId.load(std::memory_order_relaxed);
  return id != 0 && GetCurrentThreadId() == id;
}

void RememberUiDispatcherQueue() {
  if (auto queue = winrt::Windows::System::DispatcherQueue::GetForCurrentThread()) {
    g_uiDispatcherQueue = queue;
  }
  g_uiTaskbarHwnd = FindCurrentProcessTaskbarWnd();
  g_uiThreadId.store(GetCurrentThreadId(), std::memory_order_release);
}

DWORD ReadUndoTestDelayMs(bool& drop) {
  drop = false;
  HANDLE file = CreateFileW(TempPathFor(L"windock-undo-test.txt").c_str(), GENERIC_READ,
                            FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
                            OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
  if (file == INVALID_HANDLE_VALUE) return 0;
  char buffer[96]{};
  DWORD got = 0;
  const BOOL ok = ReadFile(file, buffer, sizeof(buffer) - 1, &got, nullptr);
  CloseHandle(file);
  if (!ok || !got) return 0;
  if (strstr(buffer, "drop")) {
    drop = true;
    return 0;
  }
  if (auto* p = strstr(buffer, "delay=")) {
    const unsigned long parsed = strtoul(p + 6, nullptr, 10);
    return parsed > 30000 ? 30000 : static_cast<DWORD>(parsed);
  }
  return 0;
}

void WriteUndoTestLateMarker(PCWSTR event, DWORD delayMs) {
  HANDLE file = CreateFileW(TempPathFor(L"windock-undo-late.txt").c_str(), FILE_APPEND_DATA,
                            FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
                            CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
  if (file == INVALID_HANDLE_VALUE) return;
  char buffer[160]{};
  const int n = sprintf_s(buffer, "event=%ls wall_ms=%lld delay_ms=%lu tid=%lu\n", event,
                          static_cast<long long>(WallClockMs()), static_cast<unsigned long>(delayMs),
                          static_cast<unsigned long>(GetCurrentThreadId()));
  DWORD written = 0;
  if (n > 0) WriteFile(file, buffer, static_cast<DWORD>(n), &written, nullptr);
  CloseHandle(file);
}

void RunUndoLog() {
  if (utils::logging_enabled()) {
    wchar_t line[128]{};
    swprintf_s(line, L"undo-log: replaying %zu entr%s", g_undoLog.size(),
               g_undoLog.size() == 1 ? L"y" : L"ies");
    AppendTextTrace(line);
  }
  int failed = 0, succeeded = 0;
  for (auto it = g_undoLog.rbegin(); it != g_undoLog.rend(); ++it) {
    if (!it->second) continue;
    try {
      it->second();
      ++succeeded;
      if (utils::logging_enabled()) {
        wchar_t line[240];
        swprintf_s(line, L"undo-restore: key=%s outcome=OK",
                   it->first.empty() ? L"(anonymous)" : it->first.c_str());
        AppendTextTrace(line);
      }
    } catch (winrt::hresult_error const& e) {
      ++failed;
      if (utils::logging_enabled()) {
        wchar_t line[320];
        swprintf_s(line, L"undo-restore: key=%s outcome=FAIL hr=0x%08X no-throw continue",
                   it->first.c_str(), static_cast<unsigned>(e.code().value));
        AppendTextTrace(line);
      }
    } catch (...) {
      ++failed;
    }
  }
  if (utils::logging_enabled()) {
    wchar_t line[160];
    swprintf_s(line, L"undo-log: restored=%d failed=%d total=%zu", succeeded, failed,
               g_undoLog.size());
    AppendTextTrace(line);
  }
  g_undoLog.clear();
  g_undoKeys.clear();
}

void RunUndoLogOnUiThreadImpl(bool alsoReleaseUiRefs) {
  g_undoUiTimedOut = false;
  auto runInline = [alsoReleaseUiRefs] {
    try {
      RunUndoLog();
    } catch (...) {
    }
    if (alsoReleaseUiRefs) {
      try {
        ReleaseUiOwnedReferencesOnUiThread();
      } catch (...) {
      }
      AppendTextTrace(L"unload-clean: final UI reference barrier returned");
    }
  };
  if (OnUiThread() || !g_uiDispatcherQueue) {
    runInline();
    return;
  }
  std::shared_ptr<void> doneEv(CreateEventW(nullptr, TRUE, FALSE, nullptr), [](HANDLE h) {
    if (h) CloseHandle(h);
  });
  if (!doneEv) {
    runInline();
    return;
  }
  bool testDrop = false;
  const DWORD testDelay = ReadUndoTestDelayMs(testDrop);
  bool queued = false;
  if (testDrop) {
    AppendTextTrace(L"undo-log: TEST-INJECT drop (callback intentionally not queued)");
    queued = true;
  } else {
    queued = g_uiDispatcherQueue.TryEnqueue([doneEv, testDelay, alsoReleaseUiRefs] {
      if (testDelay) {
        WriteUndoTestLateMarker(L"callback-begin", testDelay);
        Sleep(testDelay);
      }
      try {
        RunUndoLog();
      } catch (...) {
      }
      if (alsoReleaseUiRefs) {
        try {
          ReleaseUiOwnedReferencesOnUiThread();
        } catch (...) {
        }
      }
      if (testDelay) WriteUndoTestLateMarker(L"callback-finished", testDelay);
      SetEvent(doneEv.get());
    });
  }
  if (!queued) {
    AppendTextTrace(L"undo-log: could not queue on the XAML thread, running inline");
    runInline();
    return;
  }
  if (WaitForSingleObject(doneEv.get(), kUndoUiTimeoutMs) == WAIT_OBJECT_0) {
    AppendTextTrace(L"undo-log: XAML task completed within 5000 ms");
    if (alsoReleaseUiRefs) AppendTextTrace(L"unload-clean: final UI reference barrier returned");
    return;
  }
  g_undoUiTimedOut = true;
  AppendTextTrace(
      L"undo-log: TIMEOUT waiting 5000 ms for XAML task; outcome=FAIL_SLOW_UI; pinning module");
  HMODULE pinned = nullptr;
  const BOOL pinOk = GetModuleHandleExW(
      GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_PIN,
      reinterpret_cast<LPCWSTR>(&RunUndoLogOnUiThread), &pinned);
  if (!pinOk) {
    WaitForSingleObject(doneEv.get(), INFINITE);
  }
}

void RunUndoLogOnUiThread() { RunUndoLogOnUiThreadImpl(false); }
void RunUndoLogAndReleaseOnUiThread() { RunUndoLogOnUiThreadImpl(true); }

// ---------------------------------------------------------------------------
// XAML coordinate helpers
// ---------------------------------------------------------------------------
double LayoutLeftInRoot(FrameworkElement const& element, FrameworkElement const& root) {
  double left = 0.0;
  for (FrameworkElement node = element; node && node != root;
       node = Media::VisualTreeHelper::GetParent(node).try_as<FrameworkElement>()) {
    left += static_cast<double>(node.ActualOffset().x);
  }
  return left;
}

double LayoutLeftOf(FrameworkElement const& element, FrameworkElement const& ancestor) {
  return LayoutLeftInRoot(element, ancestor);
}

double LayoutTopInRoot(FrameworkElement const& element, FrameworkElement const& root) {
  double top = 0.0;
  for (FrameworkElement node = element; node && node != root;
       node = Media::VisualTreeHelper::GetParent(node).try_as<FrameworkElement>()) {
    top += static_cast<double>(node.ActualOffset().y);
  }
  return top;
}

double CompositionOffsetYInRoot(FrameworkElement const& element, FrameworkElement const& root) {
  double total = 0.0;
  for (FrameworkElement node = element; node;
       node = Media::VisualTreeHelper::GetParent(node).try_as<FrameworkElement>()) {
    if (auto visual =
            winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::GetElementVisual(node)) {
      total += static_cast<double>(visual.Offset().y);
    }
    if (node == root) break;
  }
  return total;
}

struct InkExtent {
  double left{std::numeric_limits<double>::quiet_NaN()};
  double right{std::numeric_limits<double>::quiet_NaN()};
};

void MeasureInkLeaves(FrameworkElement const& element, FrameworkElement const& reference,
                      InkExtent& extent, int depth) {
  if (!element || depth > 8) return;
  const int count = Media::VisualTreeHelper::GetChildrenCount(element);
  bool descended = false;
  for (int i = 0; i < count; ++i) {
    auto child = Media::VisualTreeHelper::GetChild(element, i).try_as<FrameworkElement>();
    if (!child || child.Visibility() != Visibility::Visible) continue;
    if (Media::VisualTreeHelper::GetChildrenCount(child) > 0) {
      MeasureInkLeaves(child, reference, extent, depth + 1);
      descended = true;
      continue;
    }
    const double w = static_cast<double>(child.ActualWidth());
    const double h = static_cast<double>(child.ActualHeight());
    if (w < 1.0 || h < 1.0) continue;
    const double l = LayoutLeftOf(child, reference);
    const double r = l + w;
    if (!std::isfinite(l) || !std::isfinite(r)) continue;
    if (!std::isfinite(extent.left) || l < extent.left) extent.left = l;
    if (!std::isfinite(extent.right) || r > extent.right) extent.right = r;
    descended = true;
  }
  if (!descended && element != reference) {
    const double w = static_cast<double>(element.ActualWidth());
    const double h = static_cast<double>(element.ActualHeight());
    if (w >= 1.0 && h >= 1.0) {
      const double l = LayoutLeftOf(element, reference);
      const double r = l + w;
      if (std::isfinite(l) && std::isfinite(r)) {
        if (!std::isfinite(extent.left) || l < extent.left) extent.left = l;
        if (!std::isfinite(extent.right) || r > extent.right) extent.right = r;
      }
    }
  }
}

InkExtent MeasureInkExtent(FrameworkElement const& container) {
  InkExtent extent;
  if (!container) return extent;
  MeasureInkLeaves(container, container, extent, 0);
  const double width = static_cast<double>(container.ActualWidth());
  if (std::isfinite(extent.left) && (extent.left < -0.5 || extent.left > width)) {
    extent.left = std::numeric_limits<double>::quiet_NaN();
  }
  if (std::isfinite(extent.right) && (extent.right < -0.5 || extent.right > width + 0.5)) {
    extent.right = std::numeric_limits<double>::quiet_NaN();
  }
  return extent;
}

// ---------------------------------------------------------------------------
// Tray host Translation & detached paint-surface RenderTransform
// ---------------------------------------------------------------------------
bool ApplyTrayHostTranslation(TaskbarState& state, FrameworkElement const& host, float desiredX,
                              float desiredY) {
  if (!host) return false;
  if (state.translatedTrayHost.get() != host) {
    if (auto previous = state.translatedTrayHost.get()) {
      try {
        auto prevVal = previous.Translation();
        if (std::abs(prevVal.x - state.appliedTrayTranslationX) <= 0.5f) {
          prevVal.x = state.nativeTrayTranslationX;
          previous.Translation(prevVal);
        }
      } catch (...) {
      }
    }
    if (!state.trayNativeCaptured) {
      try {
        float cx = 0.0f, cy = 0.0f, cz = 0.0f;
        bool have = false, confirmed = false;
        int samples = 0;
        for (int attempt = 0; attempt < 4; ++attempt) {
          const auto raw = host.Translation();
          ++samples;
          if (have && std::abs(raw.x - cx) <= 0.001f && std::abs(raw.y - cy) <= 0.001f &&
              std::abs(raw.z - cz) <= 0.001f) {
            cx = raw.x;
            cy = raw.y;
            cz = raw.z;
            confirmed = true;
            break;
          }
          cx = raw.x;
          cy = raw.y;
          cz = raw.z;
          have = true;
        }
        state.nativeTrayTranslationX = cx;
        state.nativeTrayTranslationY = cy;
        state.nativeTrayTranslationZ = cz;
        state.trayNativeStable = confirmed;
        state.trayNativeCaptured = true;
        if (utils::logging_enabled()) {
          wchar_t line[256];
          swprintf_s(line,
                     L"tray-host-native: captured Translation=(%.2f,%.2f,%.2f) stable=%d samples=%d",
                     static_cast<double>(cx), static_cast<double>(cy), static_cast<double>(cz),
                     confirmed ? 1 : 0, samples);
          AppendTextTrace(line);
        }
      } catch (...) {
      }
      const float nativeY = state.nativeTrayTranslationY;
      RecordUndo(L"v-align.tray.host.translation", [nativeY] {
        if (utils::logging_enabled()) {
          wchar_t line[192];
          swprintf_s(line, L"undo-carrier: tray.host TranslationY=%.2f",
                     static_cast<double>(nativeY));
          AppendTextTrace(line);
        }
      });
    }
    state.appliedTrayTranslationX = state.nativeTrayTranslationX;
    state.translatedTrayHost = winrt::make_weak(host);
  }
  try {
    auto value = host.Translation();
    if (std::abs(value.x - desiredX) > 0.001f || std::abs(value.y - desiredY) > 0.001f) {
      value.x = desiredX;
      value.y = desiredY;
      host.Translation(value);
      state.appliedTrayTranslationX = desiredX;
    } else {
      state.appliedTrayTranslationX = static_cast<float>(value.x);
    }
    return true;
  } catch (...) {
    return false;
  }
}

bool ApplyTrayRenderShift(FrameworkElement const& grid, float x, float y) {
  if (!grid) return false;
  auto current = grid.RenderTransform();
  auto shift = current ? current.try_as<Media::TranslateTransform>() : nullptr;
  if (!shift) {
    if (current) {
      auto o = current.TransformPoint({0, 0});
      auto ux = current.TransformPoint({1, 0});
      auto uy = current.TransformPoint({0, 1});
      if (std::abs(o.X) + std::abs(o.Y) + std::abs(ux.X - 1) + std::abs(ux.Y) +
              std::abs(uy.X) + std::abs(uy.Y - 1) >
          0.001) {
        return false;
      }
    }
    const std::wstring key = UndoKey(winrt::get_abi(grid), L"RenderTransform");
    if (g_undoKeys.insert(key).second) {
      auto weakGrid = winrt::make_weak(grid);
      g_undoLog.emplace_back(key, [weakGrid] {
        if (auto g = weakGrid.get()) {
          AppendTextTrace(
              L"undo-restore-detail: tray.grid RenderTransform -> native default (no local identity)");
          g.ClearValue(UIElement::RenderTransformProperty());
        }
      });
    }
    shift = Media::TranslateTransform();
    grid.RenderTransform(shift);
  } else {
    const float origX = static_cast<float>(shift.X());
    const float origY = static_cast<float>(shift.Y());
    const std::wstring key = UndoKey(winrt::get_abi(grid), L"RenderTransform");
    if (g_undoKeys.insert(key).second) {
      auto weakGrid = winrt::make_weak(grid);
      g_undoLog.emplace_back(key, [weakGrid, origX, origY] {
        auto g = weakGrid.get();
        if (!g) return;
        if (auto s = g.RenderTransform().try_as<Media::TranslateTransform>()) {
          s.X(origX);
          s.Y(origY);
          g.RenderTransform(s);
        }
      });
    }
  }
  if (std::abs(shift.X() - x) > 0.001) shift.X(x);
  if (std::abs(shift.Y() - y) > 0.001) shift.Y(y);
  return true;
}

float TrayRenderShiftX(FrameworkElement const& grid) {
  if (!grid) return 0.0f;
  auto shift = grid.RenderTransform().try_as<Media::TranslateTransform>();
  return shift ? static_cast<float>(shift.X()) : 0.0f;
}

float TrayRenderShiftY(FrameworkElement const& grid) {
  if (!grid) return 0.0f;
  auto shift = grid.RenderTransform().try_as<Media::TranslateTransform>();
  return shift ? static_cast<float>(shift.Y()) : 0.0f;
}

// ---------------------------------------------------------------------------
// Cross-sandbox IPC (R18): persistent shared memory + overlapped named pipe
// ---------------------------------------------------------------------------
constexpr PCWSTR kDockEdgeSection = L"Local\\WinDockDockEdge";
constexpr PCWSTR kDockEdgePipeName = L"\\\\.\\pipe\\WinDockDockEdge";
constexpr PCWSTR kDockEdgePipeSddl =
    L"D:(A;;GA;;;SY)(A;;GA;;;BA)(A;;GA;;;OW)(A;;GRGW;;;AC)(A;;GRGW;;;S-1-15-2-2)"
    L"S:(ML;;NW;;;LW)";
constexpr UINT kDockEdgeMessage = WM_APP + 0x51;
constexpr bool kEnableFlyoutAlignment = true;

std::atomic<int> g_dockRightEdgeForFlyout{-1};
std::atomic<int> g_dockEdgeFromPeer{-1};
std::atomic<HWND> g_reportedNotificationCenterWnd{nullptr};
std::atomic<int> g_reportedNotificationCenterKind{0};
HWND g_flyoutSubclassedWnd = nullptr;

HANDLE g_dockEdgeMapping = nullptr;
int* g_dockEdgeView = nullptr;

void PublishDockRightEdge(int rightMostEdge) {
  if (!g_dockEdgeMapping) {
    SECURITY_ATTRIBUTES sa{sizeof(sa), nullptr, FALSE};
    PSECURITY_DESCRIPTOR descriptor = nullptr;
    if (ConvertStringSecurityDescriptorToSecurityDescriptorW(
            L"D:(A;;GRGW;;;WD)(A;;GR;;;AC)(A;;GR;;;S-1-15-2-1)(A;;GR;;;S-1-15-2-2)"
            L"S:(ML;;NW;;;LW)",
            1, &descriptor, nullptr)) {
      sa.lpSecurityDescriptor = descriptor;
    }
    g_dockEdgeMapping =
        CreateFileMappingW(INVALID_HANDLE_VALUE, &sa, PAGE_READWRITE, 0, sizeof(int), kDockEdgeSection);
    if (descriptor) LocalFree(descriptor);
    if (g_dockEdgeMapping) {
      g_dockEdgeView =
          static_cast<int*>(MapViewOfFile(g_dockEdgeMapping, FILE_MAP_WRITE, 0, 0, sizeof(int)));
    }
  }
  if (g_dockEdgeView) {
    *g_dockEdgeView = rightMostEdge;
  }
}

void CloseDockEdgeMapping() {
  if (g_dockEdgeView) {
    UnmapViewOfFile(g_dockEdgeView);
    g_dockEdgeView = nullptr;
  }
  if (g_dockEdgeMapping) {
    CloseHandle(g_dockEdgeMapping);
    g_dockEdgeMapping = nullptr;
  }
}

int ReadPublishedDockRightEdge() {
  HANDLE mapping = OpenFileMappingW(FILE_MAP_READ, FALSE, kDockEdgeSection);
  if (!mapping) return -1;
  int value = -1;
  if (void* view = MapViewOfFile(mapping, FILE_MAP_READ, 0, 0, sizeof(int))) {
    memcpy(&value, view, sizeof(int));
    UnmapViewOfFile(view);
  }
  CloseHandle(mapping);
  return value;
}

LRESULT CALLBACK FlyoutEdgeSubclassProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam,
                                        UINT_PTR, DWORD_PTR) {
  if (msg == kDockEdgeMessage) {
    g_dockEdgeFromPeer = static_cast<int>(wParam);
    return 0;
  }
  return DefSubclassProc(hWnd, msg, wParam, lParam);
}

std::atomic<bool> g_pipeServerRunning{false};
std::thread g_dockEdgePipeServerThread;
HANDLE g_pipeServerHandle = nullptr;
HANDLE g_pipeServerStopEvent = nullptr;

enum class PipeIoStatus { Ok, Stopped, Timeout, Eof, Error };
constexpr DWORD kPipeFirstByteTimeoutMs = 1500;
constexpr DWORD kPipeFrameTimeoutMs = 8000;
constexpr DWORD kPipeWriteTimeoutMs = 1500;

PipeIoStatus WaitPipeOverlapped(HANDLE pipe, OVERLAPPED& ov, HANDLE stopEvent, DWORD timeoutMs,
                                DWORD* transferredOut, DWORD* errorOut) {
  HANDLE handles[2] = {stopEvent, ov.hEvent};
  const DWORD wait = WaitForMultipleObjects(2, handles, FALSE, timeoutMs);
  if (wait == WAIT_OBJECT_0 + 1) {
    DWORD transferred = 0;
    const BOOL done = GetOverlappedResult(pipe, &ov, &transferred, FALSE);
    const DWORD error = done ? ERROR_SUCCESS : GetLastError();
    *transferredOut = transferred;
    *errorOut = error;
    if (done || error == ERROR_MORE_DATA || (transferred > 0 && error == ERROR_BROKEN_PIPE)) {
      return PipeIoStatus::Ok;
    }
    return (error == ERROR_BROKEN_PIPE || error == ERROR_PIPE_NOT_CONNECTED)
               ? PipeIoStatus::Eof
               : PipeIoStatus::Error;
  }
  if (wait == WAIT_TIMEOUT || wait == WAIT_OBJECT_0) {
    CancelIoEx(pipe, &ov);
    DWORD ignored = 0;
    GetOverlappedResult(pipe, &ov, &ignored, TRUE);
    *transferredOut = wait == WAIT_TIMEOUT ? ignored : 0;
    *errorOut = wait == WAIT_TIMEOUT ? ERROR_TIMEOUT : ERROR_CANCELLED;
    return wait == WAIT_TIMEOUT ? PipeIoStatus::Timeout : PipeIoStatus::Stopped;
  }
  *transferredOut = 0;
  *errorOut = GetLastError();
  return PipeIoStatus::Error;
}

PipeIoStatus ReadPipeExact(HANDLE pipe, char* buffer, DWORD length, OVERLAPPED& ov,
                           HANDLE stopEvent, DWORD timeoutMs, DWORD* totalOut, DWORD* errorOut) {
  DWORD total = 0;
  const ULONGLONG deadline = GetTickCount64() + timeoutMs;
  while (total < length) {
    if (!ResetEvent(ov.hEvent)) {
      *totalOut = total;
      *errorOut = GetLastError();
      return PipeIoStatus::Error;
    }
    DWORD got = 0;
    if (ReadFile(pipe, buffer + total, length - total, &got, &ov)) {
      if (got == 0) {
        *totalOut = total;
        *errorOut = ERROR_NO_DATA;
        return total == 0 ? PipeIoStatus::Eof : PipeIoStatus::Error;
      }
      total += got;
      continue;
    }
    DWORD error = GetLastError();
    if (error == ERROR_MORE_DATA && got > 0) {
      total += got;
      continue;
    }
    if (error != ERROR_IO_PENDING) {
      *totalOut = total;
      *errorOut = error;
      return (error == ERROR_BROKEN_PIPE || error == ERROR_PIPE_NOT_CONNECTED)
                 ? PipeIoStatus::Eof
                 : PipeIoStatus::Error;
    }
    const ULONGLONG now = GetTickCount64();
    if (now >= deadline) {
      CancelIoEx(pipe, &ov);
      DWORD ignored = 0;
      GetOverlappedResult(pipe, &ov, &ignored, TRUE);
      *totalOut = total;
      *errorOut = ERROR_TIMEOUT;
      return PipeIoStatus::Timeout;
    }
    DWORD transferred = 0;
    const PipeIoStatus status = WaitPipeOverlapped(
        pipe, ov, stopEvent, static_cast<DWORD>(deadline - now), &transferred, &error);
    if (transferred > 0) total += transferred;
    if (status != PipeIoStatus::Ok) {
      *totalOut = total;
      *errorOut = error;
      return (status == PipeIoStatus::Eof && total == length) ? PipeIoStatus::Ok : status;
    }
  }
  *totalOut = total;
  *errorOut = ERROR_SUCCESS;
  return PipeIoStatus::Ok;
}

PipeIoStatus WritePipeAll(HANDLE pipe, const char* buffer, DWORD length, OVERLAPPED& ov,
                          HANDLE stopEvent, DWORD timeoutMs, DWORD* totalOut, DWORD* errorOut) {
  DWORD total = 0;
  const ULONGLONG deadline = GetTickCount64() + timeoutMs;
  while (total < length) {
    if (!ResetEvent(ov.hEvent)) {
      *totalOut = total;
      *errorOut = GetLastError();
      return PipeIoStatus::Error;
    }
    DWORD written = 0;
    if (WriteFile(pipe, buffer + total, length - total, &written, &ov)) {
      if (written == 0) {
        *totalOut = total;
        *errorOut = ERROR_NO_DATA;
        return PipeIoStatus::Error;
      }
      total += written;
      continue;
    }
    DWORD error = GetLastError();
    if (error != ERROR_IO_PENDING) {
      *totalOut = total;
      *errorOut = error;
      return (error == ERROR_BROKEN_PIPE || error == ERROR_PIPE_NOT_CONNECTED ||
              error == ERROR_NO_DATA)
                 ? PipeIoStatus::Eof
                 : PipeIoStatus::Error;
    }
    const ULONGLONG now = GetTickCount64();
    if (now >= deadline) {
      CancelIoEx(pipe, &ov);
      DWORD ignored = 0;
      GetOverlappedResult(pipe, &ov, &ignored, TRUE);
      *totalOut = total;
      *errorOut = ERROR_TIMEOUT;
      return PipeIoStatus::Timeout;
    }
    DWORD transferred = 0;
    const PipeIoStatus status = WaitPipeOverlapped(
        pipe, ov, stopEvent, static_cast<DWORD>(deadline - now), &transferred, &error);
    if (transferred > 0) total += transferred;
    if (status != PipeIoStatus::Ok) {
      *totalOut = total;
      *errorOut = error;
      return status;
    }
  }
  *totalOut = total;
  *errorOut = ERROR_SUCCESS;
  return PipeIoStatus::Ok;
}

bool HandleDockEdgeClient(HANDLE pipe, OVERLAPPED& ov, HANDLE stopEvent) {
  DWORD got = 0, error = 0;
  char request = 0;
  if (ReadPipeExact(pipe, &request, 1, ov, stopEvent, kPipeFirstByteTimeoutMs, &got, &error) !=
      PipeIoStatus::Ok) {
    return false;
  }
  char reply[8]{};
  DWORD replyLength = 0;
  if (request == 0) {
    const int edge = g_dockRightEdgeForFlyout.load();
    memcpy(reply, &edge, sizeof(edge));
    replyLength = sizeof(edge);
  } else if (request == 2) {
    const uint64_t reported =
        static_cast<uint64_t>(reinterpret_cast<uintptr_t>(g_reportedNotificationCenterWnd.load()));
    memcpy(reply, &reported, sizeof(reported));
    replyLength = sizeof(reported);
  } else if (request == 3) {
    struct {
      uint64_t hwnd;
      int32_t kind;
    } report{};
    DWORD payloadGot = 0, payloadError = 0;
    if (ReadPipeExact(pipe, reinterpret_cast<char*>(&report), sizeof(report), ov, stopEvent,
                      kPipeFrameTimeoutMs, &payloadGot, &payloadError) != PipeIoStatus::Ok ||
        payloadGot != sizeof(report)) {
      return false;
    }
    g_reportedNotificationCenterWnd = reinterpret_cast<HWND>(static_cast<uintptr_t>(report.hwnd));
    g_reportedNotificationCenterKind = report.kind;
    reply[0] = 1;
    replyLength = 1;
  } else {
    return false;
  }
  DWORD sentBytes = 0, writeError = 0;
  if (WritePipeAll(pipe, reply, replyLength, ov, stopEvent, kPipeWriteTimeoutMs, &sentBytes,
                   &writeError) != PipeIoStatus::Ok ||
      sentBytes != replyLength) {
    return false;
  }
  const ULONGLONG deadline = GetTickCount64() + kPipeWriteTimeoutMs;
  char unexpected = 0;
  DWORD ignoredGot = 0, drainError = 0;
  while (GetTickCount64() < deadline) {
    const DWORD remaining = static_cast<DWORD>(deadline - GetTickCount64());
    if (ReadPipeExact(pipe, &unexpected, 1, ov, stopEvent, remaining, &ignoredGot, &drainError) !=
        PipeIoStatus::Ok) {
      break;
    }
  }
  return true;
}

DWORD WINAPI DockEdgePipeThread(LPVOID) {
  HANDLE stopEvent = g_pipeServerStopEvent;
  if (!stopEvent) return 0;
  while (g_pipeServerRunning.load()) {
    SECURITY_ATTRIBUTES sa{sizeof(sa), nullptr, FALSE};
    PSECURITY_DESCRIPTOR descriptor = nullptr;
    if (!ConvertStringSecurityDescriptorToSecurityDescriptorW(kDockEdgePipeSddl, 1, &descriptor,
                                                              nullptr)) {
      return 0;
    }
    sa.lpSecurityDescriptor = descriptor;
    HANDLE pipe = CreateNamedPipeW(
        kDockEdgePipeName, PIPE_ACCESS_DUPLEX | FILE_FLAG_OVERLAPPED,
        PIPE_TYPE_BYTE | PIPE_READMODE_BYTE | PIPE_WAIT | PIPE_REJECT_REMOTE_CLIENTS,
        PIPE_UNLIMITED_INSTANCES, 64, 64, 0, &sa);
    LocalFree(descriptor);
    if (pipe == INVALID_HANDLE_VALUE) return 0;
    g_pipeServerHandle = pipe;
    HANDLE ioEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!ioEvent) {
      CloseHandle(pipe);
      g_pipeServerHandle = nullptr;
      return 0;
    }
    OVERLAPPED ov{};
    ov.hEvent = ioEvent;
    bool connected = false;
    BOOL ok = ConnectNamedPipe(pipe, &ov);
    DWORD err = ok ? ERROR_SUCCESS : GetLastError();
    if (ok || err == ERROR_PIPE_CONNECTED) {
      connected = true;
    } else if (err == ERROR_IO_PENDING) {
      HANDLE handles[2] = {stopEvent, ioEvent};
      const DWORD wait = WaitForMultipleObjects(2, handles, FALSE, INFINITE);
      if (wait == WAIT_OBJECT_0 + 1) {
        DWORD ignored = 0;
        const BOOL res = GetOverlappedResult(pipe, &ov, &ignored, FALSE);
        connected = res || GetLastError() == ERROR_PIPE_CONNECTED;
      } else if (wait == WAIT_OBJECT_0) {
        CancelIoEx(pipe, &ov);
        DWORD ignored = 0;
        GetOverlappedResult(pipe, &ov, &ignored, TRUE);
      }
    }
    if (connected && g_pipeServerRunning.load()) {
      ResetEvent(ioEvent);
      HandleDockEdgeClient(pipe, ov, stopEvent);
    }
    DisconnectNamedPipe(pipe);
    CloseHandle(pipe);
    CloseHandle(ioEvent);
    g_pipeServerHandle = nullptr;
  }
  return 0;
}

int QueryDockEdgeFromPipe() {
  if (OnUiThread()) return -1;
  HANDLE pipe = CreateFileW(kDockEdgePipeName, GENERIC_READ | GENERIC_WRITE, 0, nullptr,
                            OPEN_EXISTING, 0, nullptr);
  if (pipe == INVALID_HANDLE_VALUE) return -1;
  int edge = -1;
  DWORD mode = PIPE_READMODE_MESSAGE;
  SetNamedPipeHandleState(pipe, &mode, nullptr, nullptr);
  char request = 0;
  DWORD written = 0, read = 0;
  if (!WriteFile(pipe, &request, 1, &written, nullptr) ||
      !ReadFile(pipe, &edge, sizeof(edge), &read, nullptr) || read != sizeof(edge)) {
    edge = -1;
  }
  CloseHandle(pipe);
  return edge;
}

HWND QueryReportedNotificationCenterHwnd() {
  if (OnUiThread()) return nullptr;
  HANDLE pipe = CreateFileW(kDockEdgePipeName, GENERIC_READ | GENERIC_WRITE, 0, nullptr,
                            OPEN_EXISTING, 0, nullptr);
  if (pipe == INVALID_HANDLE_VALUE) return nullptr;
  DWORD mode = PIPE_READMODE_MESSAGE;
  SetNamedPipeHandleState(pipe, &mode, nullptr, nullptr);
  char request = 2;
  DWORD written = 0, read = 0;
  uint64_t reported = 0;
  HWND result = nullptr;
  if (WriteFile(pipe, &request, 1, &written, nullptr) &&
      ReadFile(pipe, &reported, sizeof(reported), &read, nullptr) && read == sizeof(reported) &&
      reported) {
    result = reinterpret_cast<HWND>(static_cast<uintptr_t>(reported));
  }
  CloseHandle(pipe);
  return result;
}

int ResolveDockRightEdge() {
  if (int peer = g_dockEdgeFromPeer.load(); peer > 0) return peer;
  if (int local = g_dockRightEdgeForFlyout.load(); local > 0) return local;
  return -1;
}

std::atomic<bool> g_flyoutWorkerRunning{false};
std::atomic<HANDLE> g_flyoutWorkerStopEvent{nullptr};
std::thread g_flyoutWorkerThread;

void StartFlyoutWorker() {
  if (!g_PartialMode || g_unloading || g_backgroundWorkersTerminal.load()) return;
  if (g_flyoutWorkerRunning.exchange(true)) return;
  if (g_flyoutWorkerThread.joinable()) g_flyoutWorkerThread.join();
  HANDLE stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
  if (HANDLE oldEv = g_flyoutWorkerStopEvent.exchange(stopEvent, std::memory_order_acq_rel)) {
    CloseHandle(oldEv);
  }
  g_flyoutWorkerThread = std::thread([stopEvent] {
    while (g_flyoutWorkerRunning.load()) {
      if (stopEvent) {
        WaitForSingleObject(stopEvent, 500);
      } else {
        Sleep(500);
      }
      if (!g_flyoutWorkerRunning.load()) break;
      const int edge = QueryDockEdgeFromPipe();
      if (edge > 0) g_dockEdgeFromPeer = edge;
    }
  });
}

void StartDockEdgePipeServer() {
  if (g_unloading || g_backgroundWorkersTerminal.load()) return;
  if (g_pipeServerRunning.exchange(true)) return;
  if (g_dockEdgePipeServerThread.joinable()) g_dockEdgePipeServerThread.join();
  if (!g_pipeServerStopEvent) g_pipeServerStopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
  if (!g_pipeServerStopEvent || !ResetEvent(g_pipeServerStopEvent)) {
    g_pipeServerRunning = false;
    return;
  }
  g_dockEdgePipeServerThread = std::thread([] { DockEdgePipeThread(nullptr); });
}

void SignalFlyoutServicesStop() {
  g_flyoutWorkerRunning = false;
  if (HANDLE ev = g_flyoutWorkerStopEvent.load(std::memory_order_acquire)) SetEvent(ev);
  g_pipeServerRunning = false;
  if (g_pipeServerStopEvent) SetEvent(g_pipeServerStopEvent);
}

void JoinFlyoutServicesForUnload() {
  SignalFlyoutServicesStop();
  if (g_flyoutWorkerThread.joinable()) g_flyoutWorkerThread.join();
  if (HANDLE ev = g_flyoutWorkerStopEvent.exchange(nullptr, std::memory_order_acq_rel)) {
    CloseHandle(ev);
  }
  if (g_dockEdgePipeServerThread.joinable()) g_dockEdgePipeServerThread.join();
  if (g_pipeServerStopEvent) {
    CloseHandle(g_pipeServerStopEvent);
    g_pipeServerStopEvent = nullptr;
  }
  AppendTextTrace(L"unload-clean: flyout worker and pipe server joined");
}

// ---------------------------------------------------------------------------
// Zero-polling event-driven apply coalescer (0.0 Hz idle, replaces 62.5 Hz coro)
// ---------------------------------------------------------------------------
constexpr int64_t kExitDropHoldMs = 150;
winrt::Windows::System::DispatcherQueueTimer g_coalesceTimer{nullptr};
winrt::event_token g_coalesceTickToken{};
winrt::Windows::System::DispatcherQueueTimer g_exitDropTimer{nullptr};
winrt::event_token g_exitDropTickToken{};

void StopCoalesceTimer() {
  if (g_exitDropTimer) {
    try {
      g_exitDropTimer.Stop();
      if (g_exitDropTickToken) g_exitDropTimer.Tick(g_exitDropTickToken);
    } catch (...) {
    }
    g_exitDropTickToken = {};
    g_exitDropTimer = nullptr;
  }
  if (!g_coalesceTimer) return;
  try {
    g_coalesceTimer.Stop();
    if (g_coalesceTickToken) g_coalesceTimer.Tick(g_coalesceTickToken);
  } catch (...) {
  }
  g_coalesceTickToken = {};
  g_coalesceTimer = nullptr;
  AppendTextTrace(L"unload-clean: timer coalesce stopped and Tick detached");
}

extern std::atomic<bool> g_forceApplyOnce;

void ScheduleExitDropFollowup(int64_t delayMs) {
  if (g_unloading || g_backgroundWorkersTerminal.load()) return;
  auto queue = winrt::Windows::System::DispatcherQueue::GetForCurrentThread();
  if (!queue) return;
  if (!g_exitDropTimer) {
    g_exitDropTimer = queue.CreateTimer();
    g_exitDropTimer.IsRepeating(false);
    g_exitDropTickToken = g_exitDropTimer.Tick(
        [](winrt::Windows::System::DispatcherQueueTimer const&,
           winrt::Windows::Foundation::IInspectable const&) {
          if (!g_unloading && !g_backgroundWorkersTerminal.load()) {
            g_forceApplyOnce = true;
            ApplySettingsFromTaskbarThread();
          }
        });
  }
  g_exitDropTimer.Stop();
  g_exitDropTimer.Interval(std::chrono::milliseconds(delayMs));
  g_exitDropTimer.Start();
}

bool HasActiveExitDrop(TaskbarState const& state, int64_t nowMs) {
  for (const auto& [abi, track] : state.clusterChildTracks) {
    if (track.exiting && track.exitStartMs > 0 && (nowMs - track.exitStartMs) < kExitDropHoldMs) {
      return true;
    }
  }
  return false;
}

void ApplySettingsFromTaskbarThreadIfRequired() {
  if (g_unloading || g_backgroundWorkersTerminal.load()) return;
  auto queue = winrt::Windows::System::DispatcherQueue::GetForCurrentThread();
  if (!queue) {
    ApplySettingsDebounced(50);
    return;
  }
  if (!g_coalesceTimer) {
    g_coalesceTimer = queue.CreateTimer();
    g_coalesceTimer.Interval(std::chrono::milliseconds(50));
    g_coalesceTimer.IsRepeating(false);
    g_coalesceTickToken = g_coalesceTimer.Tick(
        [](winrt::Windows::System::DispatcherQueueTimer const&,
           winrt::Windows::Foundation::IInspectable const&) {
          if (!g_unloading && !g_backgroundWorkersTerminal.load()) {
            ApplySettingsFromTaskbarThread();
          }
        });
  }
  // Single-shot timer restarts to coalesce bursts and stays completely silent at idle.
  g_coalesceTimer.Stop();
  g_coalesceTimer.Start();
}

// ---------------------------------------------------------------------------
// Zero-waste styling helpers (direct C++ brushes, divider state tracking,
// precompiled regexes, generation-stamped skip)
// ---------------------------------------------------------------------------
std::vector<std::wregex> g_dividedAppRegexes;

void SetDividerForElement(TaskbarState& state, FrameworkElement const& element, float panelHeight,
                          bool dividerVisible,
                          bool dividerShouldBeOnLeft = g_settings.userDefinedDividerLeftAligned) {
  if (!element || panelHeight <= 0.0f) return;
  dividerVisible = dividerVisible && !g_unloading;
  void* abi = winrt::get_abi(element);
  const auto it = state.dividerAttached.find(abi);
  const bool wasAttached = (it != state.dividerAttached.end() && it->second);
  if (!dividerVisible && !wasAttached) {
    return;  // Zero compositor allocations when no divider is needed or present.
  }
  auto visual =
      winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::GetElementVisual(element);
  if (!visual) return;
  auto compositor = visual.Compositor();
  if (!compositor) return;
  auto shapeVisual = compositor.CreateShapeVisual();
  if (!shapeVisual) return;
  const std::wstring dividerKey = UndoKey(abi, L"dividerChildVisual");
  if (g_undoKeys.insert(dividerKey).second) {
    auto originalChild =
        winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::GetElementChildVisual(
            element);
    auto weakEl = winrt::make_weak(element);
    g_undoLog.emplace_back(dividerKey, [weakEl, originalChild] {
      if (auto el = weakEl.get()) {
        winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::SetElementChildVisual(
            el, originalChild);
      }
    });
  }
  if (dividerVisible) {
    auto lineGeometry = compositor.CreateLineGeometry();
    auto lineShape = lineGeometry ? compositor.CreateSpriteShape(lineGeometry) : nullptr;
    if (!lineShape) return;
    const float thickness = static_cast<float>(g_settings.userDefinedAppsDividerThickness) * 2.0f;
    const float scaledH = panelHeight * g_settings.userDefinedAppsDividerVerticalScale;
    const float yOff = (panelHeight - scaledH) * 0.5f;
    const float xOff = dividerShouldBeOnLeft ? 0.0f : (visual.Size().x - thickness * 0.5f);
    shapeVisual.Size({thickness, scaledH});
    shapeVisual.Offset({xOff, yOff, 0.0f});
    lineGeometry.Start({0.0f, 0.0f});
    lineGeometry.End({0.0f, scaledH});
    winrt::Windows::UI::Color color{g_settings.userDefinedTaskbarBorderOpacity,
                                    static_cast<BYTE>(g_settings.borderColorR),
                                    static_cast<BYTE>(g_settings.borderColorG),
                                    static_cast<BYTE>(g_settings.borderColorB)};
    if (auto stroke = compositor.CreateColorBrush(color)) {
      lineShape.StrokeBrush(stroke);
      lineShape.StrokeThickness(thickness);
      shapeVisual.Shapes().Append(lineShape);
    }
  }
  winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::SetElementChildVisual(element,
                                                                                      shapeVisual);
  state.dividerAttached[abi] = dividerVisible;
}

void StyleNativeDividerElement(FrameworkElement const& element) {
  if (!element) return;
  ClearDpOnUndoOnce(element, UIElement::OpacityProperty(), L"Opacity");
  ClearDpOnUndoOnce(element, FrameworkElement::WidthProperty(), L"Width");
  element.Opacity(
      g_unloading ? 1.0f
                  : std::min(1.0f, static_cast<float>(g_settings.userDefinedTaskbarBorderOpacity) /
                                       255.0f));
  element.Width(std::max(0.0, g_settings.userDefinedAppsDividerThickness * 0.99));
  if (auto visual =
          winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::GetElementVisual(element)) {
    const std::wstring key = UndoKey(winrt::get_abi(element), L"dividerCenterScale");
    if (g_undoKeys.insert(key).second) {
      const auto origCenter = visual.CenterPoint();
      const auto origScale = visual.Scale();
      auto weakEl = winrt::make_weak(element);
      g_undoLog.emplace_back(key, [weakEl, origCenter, origScale] {
        auto el = weakEl.get();
        if (!el) return;
        if (auto v = winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::GetElementVisual(
                el)) {
          v.StopAnimation(L"CenterPoint");
          v.CenterPoint(origCenter);
          v.StopAnimation(L"Scale");
          v.Scale(origScale);
        }
      });
    }
    visual.CenterPoint({0.0f, static_cast<float>(element.ActualHeight()) * 0.5f, 0.0f});
    visual.Scale({1.0f, g_unloading ? 1.0f : g_settings.userDefinedAppsDividerVerticalScale, 1.0f});
  }
  if (auto rect = element.try_as<winrt::Windows::UI::Xaml::Shapes::Rectangle>()) {
    const std::wstring brushKey = UndoKey(winrt::get_abi(element), L"FillBrush");
    if (g_undoKeys.insert(brushKey).second) {
      auto originalBrush = rect.Fill();
      auto weakEl = winrt::make_weak(element);
      g_undoLog.emplace_back(brushKey, [weakEl, originalBrush] {
        if (auto el = weakEl.get()) {
          if (auto r = el.try_as<winrt::Windows::UI::Xaml::Shapes::Rectangle>()) {
            r.Fill(originalBrush);
          }
        }
      });
    }
    winrt::Windows::UI::Color color{0xFF, static_cast<BYTE>(g_settings.borderColorR),
                                    static_cast<BYTE>(g_settings.borderColorG),
                                    static_cast<BYTE>(g_settings.borderColorB)};
    rect.Fill(Media::SolidColorBrush(color));
  }
}

void ChangeControlCenterIconSize(TaskbarState& state, FrameworkElement const& systemTrayFrameGrid) {
  if (!g_settings.userDefinedStyleTrayArea) return;
  auto btn = FindChildByName(systemTrayFrameGrid, L"ControlCenterButton");
  auto innerGrid = btn ? FindChildByClassName(btn, L"Windows.UI.Xaml.Controls.Grid") : nullptr;
  auto presenter = innerGrid ? FindChildByName(innerGrid, L"ContentPresenter") : nullptr;
  auto items =
      presenter ? FindChildByClassName(presenter, L"Windows.UI.Xaml.Controls.ItemsPresenter") : nullptr;
  auto stack =
      items ? FindChildByClassName(items, L"Windows.UI.Xaml.Controls.StackPanel") : nullptr;
  if (!stack) return;
  const std::wstring fontSizeStr = std::to_wstring(g_settings.userDefinedTrayIconSize);
  const int count = Media::VisualTreeHelper::GetChildrenCount(stack);
  for (int i = 0; i < count; ++i) {
    auto child = Media::VisualTreeHelper::GetChild(stack, i).try_as<FrameworkElement>();
    if (!child) continue;
    void* abi = winrt::get_abi(child);
    if (state.styledElementGen[abi] == g_settings.settingsGeneration) continue;
    auto icon = FindChildByName(child, L"SystemTrayIcon");
    auto cg = icon ? FindChildByName(icon, L"ContainerGrid") : nullptr;
    auto content = cg ? FindChildByName(cg, L"ContentGrid") : nullptr;
    auto textIcon =
        content ? FindChildByClassName(content, L"SystemTray.TextIconContent") : nullptr;
    auto innerCg = textIcon ? FindChildByName(textIcon, L"ContainerGrid") : nullptr;
    if (!innerCg) continue;
    for (PCWSTR layerName : {L"Underlay", L"Base", L"AccentOverlay"}) {
      if (auto layer = FindChildByName(innerCg, layerName)) {
        if (auto tb = FindChildByName(layer, L"InnerTextBlock")) {
          ClearStringOnUndoOnce(tb, L"Windows.UI.Xaml.Controls.TextBlock", L"FontSize", false);
          SetElementPropertyFromString(tb, L"Windows.UI.Xaml.Controls.TextBlock", L"FontSize",
                                       fontSizeStr);
        }
      }
    }
    state.styledElementGen[abi] = g_settings.settingsGeneration;
  }
}

void ProcessStackPanelChildren(TaskbarState& state, FrameworkElement const& stackPanel) {
  if (!g_settings.userDefinedStyleTrayArea || !stackPanel) return;
  const std::wstring cornerRadiusStr =
      std::to_wstring(g_settings.userDefinedTaskButtonCornerRadius);
  const int count = Media::VisualTreeHelper::GetChildrenCount(stackPanel);
  for (int i = 0; i < count; ++i) {
    auto child = Media::VisualTreeHelper::GetChild(stackPanel, i).try_as<FrameworkElement>();
    if (!child) continue;
    void* abi = winrt::get_abi(child);
    if (state.styledElementGen[abi] == g_settings.settingsGeneration &&
        std::abs(child.Width() - static_cast<double>(g_settings.userDefinedTrayButtonSize)) < 0.5) {
      continue;
    }
    auto notify = FindChildByName(child, L"NotifyItemIcon");
    auto cg = notify ? FindChildByName(notify, L"ContainerGrid") : nullptr;
    auto presenter = cg ? FindChildByName(cg, L"ContentPresenter") : nullptr;
    auto content = presenter ? FindChildByName(presenter, L"ContentGrid") : nullptr;
    auto imgContent =
        content ? FindChildByClassName(content, L"SystemTray.ImageIconContent") : nullptr;
    auto innerCg = imgContent ? FindChildByName(imgContent, L"ContainerGrid") : nullptr;
    auto image = innerCg ? FindChildByClassName(innerCg, L"Windows.UI.Xaml.Controls.Image") : nullptr;
    auto imageCtrl = image ? image.try_as<Controls::Image>() : nullptr;
    if (!imageCtrl) continue;
    ClearDpOnUndoOnce(child, FrameworkElement::WidthProperty(), L"Width");
    ClearDpOnUndoOnce(child, FrameworkElement::HeightProperty(), L"Height");
    ClearStringOnUndoOnce(cg, L"Windows.UI.Xaml.Controls.Grid", L"CornerRadius", false);
    ClearDpOnUndoOnce(imageCtrl, FrameworkElement::WidthProperty(), L"Width");
    ClearDpOnUndoOnce(imageCtrl, FrameworkElement::HeightProperty(), L"Height");
    child.Width(g_settings.userDefinedTrayButtonSize);
    child.Height(g_settings.userDefinedTaskbarHeight);
    SetElementPropertyFromString(cg, L"Windows.UI.Xaml.Controls.Grid", L"CornerRadius",
                                 cornerRadiusStr);
    image.Width(g_settings.userDefinedTrayIconSize);
    image.Height(g_settings.userDefinedTrayIconSize);
    state.styledElementGen[abi] = g_settings.settingsGeneration;
  }
}

FrameworkElement FindDescendantByClassName(FrameworkElement root, PCWSTR className,
                                           int maxDepth = 8) {
  if (!root) return nullptr;
  struct Pending {
    FrameworkElement element;
    int depth;
  };
  std::vector<Pending> queue;
  queue.reserve(32);
  queue.push_back({root, 0});
  for (std::size_t head = 0; head < queue.size(); ++head) {
    const Pending cur = queue[head];
    const int count = Media::VisualTreeHelper::GetChildrenCount(cur.element);
    for (int i = 0; i < count; ++i) {
      auto child = Media::VisualTreeHelper::GetChild(cur.element, i).try_as<FrameworkElement>();
      if (!child) continue;
      if (winrt::get_class_name(child) == className) return child;
      if (cur.depth + 1 < maxDepth) queue.push_back({child, cur.depth + 1});
    }
  }
  return nullptr;
}

bool IsDescendantOf(FrameworkElement descendant, FrameworkElement ancestor) {
  for (FrameworkElement el = descendant; el;
       el = Media::VisualTreeHelper::GetParent(el).try_as<FrameworkElement>()) {
    if (el == ancestor) return true;
  }
  return false;
}

bool IsClusterContentChild(FrameworkElement child, double paintLeft, double paintTop,
                           FrameworkElement widgetButton, FrameworkElement excludeIfContains,
                           FrameworkElement excludeIfEquals) {
  if (!child) return false;
  if (widgetButton && child == widgetButton) return false;
  if (excludeIfEquals && child == excludeIfEquals) return false;
  if (excludeIfContains && IsDescendantOf(excludeIfContains, child)) return false;
  if (paintLeft < -1000.0 || paintTop < -1000.0) return false;
  try {
    if (static_cast<double>(child.ActualWidth()) <= 0.0) return false;
    return winrt::get_class_name(child) != L"Taskbar.AugmentedEntryPointButton";
  } catch (...) {
    return false;
  }
}

bool IsExitingTaskListButton(FrameworkElement const& child) {
  if (!child) return false;
  try {
    auto iconPanel = FindChildByName(child, L"IconPanel");
    if (!iconPanel) {
      iconPanel = FindChildByClassName(child, L"Taskbar.TaskListLabeledButtonPanel");
    }
    if (!iconPanel) return false;
    if (auto icon = FindChildByName(iconPanel, L"Icon")) {
      return icon.Translation().y > 1.0f;
    }
  } catch (...) {
  }
  return false;
}

// Single-pass repeater scan & generation-cached styling (replaces 5 separate walks).
struct RepeaterScanResult {
  FrameworkElement widgetElement{nullptr};
  FrameworkElement overflowButton{nullptr};
  FrameworkElement startButtonElement{nullptr};
  FrameworkElement clusterTailElement{nullptr};
  bool isOverflowing{false};
  bool startButtonSection{false};
  bool startButtonDetached{false};
  double startButtonStart{0.0};
  double startButtonWidth{0.0};
  double secondClusterChildStart{0.0};
  double clusterDefaultStart{0.0};
  double clusterWidth{0.0};
  int childrenCount{0};
};

RepeaterScanResult ScanAndStyleRepeaterChildren(FrameworkElement const& repeater,
                                                TaskbarState& state,
                                                FrameworkElement const& trayFrame,
                                                bool trayInRepeater, bool widgetsEnabled,
                                                bool styleChildren) {
  RepeaterScanResult res;
  if (!repeater) return res;

  struct Item {
    FrameworkElement child{nullptr};
    winrt::hstring className{};
    double actualX{0.0};
    double actualW{0.0};
    double rectX{0.0};
    double rectW{0.0};
  };
  std::vector<Item> items;
  const int total = Media::VisualTreeHelper::GetChildrenCount(repeater);
  items.reserve(static_cast<size_t>(total));

  for (int i = 0; i < total; ++i) {
    auto child = Media::VisualTreeHelper::GetChild(repeater, i).try_as<FrameworkElement>();
    if (!child) continue;
    const auto className = winrt::get_class_name(child);
    if (widgetsEnabled && !res.widgetElement &&
        className == L"Taskbar.AugmentedEntryPointButton") {
      res.widgetElement = child;
      continue;
    }
    if (className == L"Taskbar.OverflowToggleButton") {
      res.overflowButton = child;
    }
    if (trayInRepeater && trayFrame && IsDescendantOf(trayFrame, child)) {
      continue;
    }
    if (className == L"Taskbar.TaskListButton") {
      const auto trackIt = state.clusterChildTracks.find(winrt::get_abi(child));
      const bool trackedExiting =
          (trackIt != state.clusterChildTracks.end()) &&
          (trackIt->second.exiting ||
           (trackIt->second.settledLive && IsExitingTaskListButton(child)));
      if (trackedExiting) {
        continue;  // Closing button plays its downward exit drop in place; exclude from live span.
      }
    }
    const double actualW = static_cast<double>(child.ActualWidth());
    if (actualW <= 0.0) continue;
    const auto rect = child.TransformToVisual(repeater).TransformBounds(
        winrt::Windows::Foundation::Rect(0, 0, static_cast<float>(actualW),
                                         static_cast<float>(child.ActualHeight())));
    if (rect.X < -1000.0f || rect.Y < -1000.0f) continue;

    if (className == L"Taskbar.ExperienceToggleButton") {
      if (auto togglePanel =
              FindChildByName(child, L"ExperienceToggleButtonRootPanel").try_as<Controls::Grid>()) {
        if (togglePanel.Width() > 0) {
          const bool isStart =
              winrt::Windows::UI::Xaml::Automation::AutomationProperties::GetAutomationId(child) ==
              L"StartButton";
          auto weakPanel = winrt::make_weak(togglePanel.as<FrameworkElement>());
          RecordUndo(UndoKey(winrt::get_abi(togglePanel), L"nativeTogglePanelWidth"),
                     [weakPanel, isStart] {
                       if (auto p = weakPanel.get()) {
                         const double nativeWidth = static_cast<double>(g_originalTaskbarHeight) +
                                                    (isStart ? -3.0 : -4.0);
                         p.Width(nativeWidth);
                       }
                     });
        }
      }
    }
    items.push_back(
        Item{child, className, static_cast<double>(child.ActualOffset().x), actualW, rect.X, rect.Width});
  }

  res.isOverflowing = res.overflowButton != nullptr && !IsWeirdFrameworkElement(res.overflowButton);

  // Identify start button & detached-start section from ActualOffset.x ordering.
  if (!g_unloading && !items.empty()) {
    std::vector<Item const*> byLayout;
    byLayout.reserve(items.size());
    for (auto const& it : items) byLayout.push_back(&it);
    std::sort(byLayout.begin(), byLayout.end(),
              [](Item const* a, Item const* b) { return a->actualX < b->actualX; });
    res.startButtonElement = byLayout[0]->child;
    res.startButtonStart = byLayout[0]->actualX;
    res.startButtonWidth = byLayout[0]->actualW;
    if (byLayout.size() > 1) res.secondClusterChildStart = byLayout[1]->actualX;
    const double startGap =
        res.secondClusterChildStart > 0.0
            ? res.secondClusterChildStart - (res.startButtonStart + res.startButtonWidth)
            : 0.0;
    res.startButtonDetached =
        res.secondClusterChildStart > 0.0 && startGap > res.startButtonWidth * 0.5;
    res.startButtonSection =
        res.startButtonElement && (res.startButtonDetached || g_settings.userDefinedPinStartButtonLeft);
    for (auto const* it : byLayout) {
      if (res.startButtonSection && it->child == res.startButtonElement) continue;
      res.clusterDefaultStart = it->actualX;
      break;
    }
  }

  // Filter out detached start button (when it has its own section) and find contiguous run + sum.
  std::vector<Item const*> clusterItems;
  clusterItems.reserve(items.size());
  for (auto const& it : items) {
    if (res.startButtonSection && it.child == res.startButtonElement) continue;
    clusterItems.push_back(&it);
  }
  std::sort(clusterItems.begin(), clusterItems.end(),
            [](Item const* a, Item const* b) { return a->rectX < b->rectX; });

  bool haveRun = false;
  double widestSpan = 0.0, runLeft = 0.0, runRight = 0.0;
  FrameworkElement widestTail{nullptr}, runTail{nullptr};
  double sumWidth = 0.0;
  for (auto const* it : clusterItems) {
    sumWidth += it->actualW;
    const double itemL = it->rectX;
    const double itemR = it->rectX + it->rectW;
    if (!haveRun) {
      runLeft = itemL;
      runRight = itemR;
      runTail = it->child;
      haveRun = true;
    } else if (itemL - runRight > it->rectW) {
      if (runRight - runLeft > widestSpan) {
        widestSpan = runRight - runLeft;
        widestTail = runTail;
      }
      runLeft = itemL;
      runRight = itemR;
      runTail = it->child;
    } else {
      runRight = std::max(runRight, itemR);
      runTail = it->child;
    }
  }
  if (haveRun && runRight - runLeft > widestSpan) widestTail = runTail;
  res.clusterTailElement = widestTail;
  res.clusterWidth = sumWidth;
  res.childrenCount = static_cast<int>(clusterItems.size());

  if (!styleChildren) return res;

  const float tbHeightFloat = static_cast<float>(g_settings.userDefinedTaskbarHeight);
  const std::wstring btnCornerStr = std::to_wstring(g_settings.userDefinedTaskButtonCornerRadius);
  const uint64_t gen = g_settings.settingsGeneration;
  const bool hasDividerRules = !g_dividedAppRegexes.empty();

  for (auto const* it : clusterItems) {
    auto const& child = it->child;
    auto const& cls = it->className;
    void* abi = winrt::get_abi(child);
    const bool alreadyStyled =
        (state.styledElementGen[abi] == gen) &&
        ((cls != L"Taskbar.TaskListButton" && cls != L"Taskbar.ExperienceToggleButton" &&
          cls != L"Taskbar.OverflowToggleButton" && cls != L"Taskbar.SearchBoxButton") ||
         std::abs(child.MinWidth() - static_cast<double>(g_settings.userDefinedTaskbarButtonSize)) <
             0.5);

    if (!alreadyStyled) {
      ClearStringOnUndoOnce(child, std::wstring(cls.c_str()), L"CornerRadius", false);
      SetElementPropertyFromString(child, cls.c_str(), L"CornerRadius", btnCornerStr);
      if (cls == L"Taskbar.TaskListButton" || cls == L"Taskbar.ExperienceToggleButton" ||
          cls == L"Taskbar.OverflowToggleButton" || cls == L"Taskbar.SearchBoxButton") {
        ClearDpOnUndoOnce(child, FrameworkElement::MinWidthProperty(), L"MinWidth");
        child.MinWidth(g_settings.userDefinedTaskbarButtonSize);
        if (auto panel = FindChildByClassName(child, L"Taskbar.TaskListButtonPanel")) {
          ClearDpOnUndoOnce(panel, FrameworkElement::MinWidthProperty(), L"MinWidth");
          panel.MinWidth(g_settings.userDefinedTaskbarButtonSize);
        }
      }
      if (cls == L"Taskbar.TaskListButton") {
        if (auto labeled = FindChildByClassName(child, L"Taskbar.TaskListLabeledButtonPanel")) {
          if (auto icon = FindChildByName(labeled, L"Icon")) {
            ClearDpOnUndoOnce(icon, FrameworkElement::WidthProperty(), L"Width");
            ClearDpOnUndoOnce(icon, FrameworkElement::HeightProperty(), L"Height");
            icon.Width(g_settings.userDefinedTaskbarIconSize);
            icon.Height(g_settings.userDefinedTaskbarIconSize);
          }
        }
      } else if (cls == L"Taskbar.OverflowToggleButton") {
        if (auto rootPanel = FindChildByName(child, L"OverflowToggleButtonRootPanel")) {
          if (auto div = FindChildByName(rootPanel, L"RightOverflowButtonDivider")) {
            if (g_settings.userDefinedTrayAreaDivider) {
              ClearDpOnUndoOnce(div, UIElement::OpacityProperty(), L"Opacity");
              div.Opacity(0);
            } else {
              StyleNativeDividerElement(div);
            }
          }
        }
      }
      if (auto iconPanel = FindChildByName(child, L"IconPanel")) {
        if (auto mruDiv = FindChildByName(iconPanel, L"MostRecentlyUsedDivider")) {
          StyleNativeDividerElement(mruDiv);
        }
        if (auto prog = FindChildByName(iconPanel, L"ProgressIndicator")) {
          auto lr = FindChildByName(prog, L"LayoutRoot");
          auto pr = lr ? FindChildByName(lr, L"ProgressBarRoot") : nullptr;
          auto brd = pr ? FindChildByClassName(pr, L"Windows.UI.Xaml.Controls.Border") : nullptr;
          auto grd = brd ? FindChildByClassName(brd, L"Windows.UI.Xaml.Controls.Grid") : nullptr;
          if (grd) {
            ClearDpOnUndoOnce(grd, FrameworkElement::HeightProperty(), L"Height");
            grd.Height(3.8);
            if (auto track = FindChildByName(grd, L"ProgressBarTrack")) {
              ClearDpOnUndoOnce(track, UIElement::OpacityProperty(), L"Opacity");
              track.Opacity(0.5);
            }
          }
        } else if (auto runInd = FindChildByName(iconPanel, L"RunningIndicator")) {
          ClearDpOnUndoOnce(runInd, FrameworkElement::HeightProperty(), L"Height");
          ClearDpOnUndoOnce(runInd, UIElement::OpacityProperty(), L"Opacity");
          runInd.Height(3.5);
          runInd.Opacity(1);
        }
      }
      state.styledElementGen[abi] = gen;
    }

    if (cls == L"Taskbar.TaskListButton") {
      bool wantDivider = false;
      if (hasDividerRules) {
        try {
          auto nameVal = child.GetValue(
              winrt::Windows::UI::Xaml::Automation::AutomationProperties::NameProperty());
          const std::wstring appName = winrt::unbox_value<winrt::hstring>(nameVal).c_str();
          wantDivider = RegexMatchAny(appName, g_dividedAppRegexes);
        } catch (...) {
        }
      }
      SetDividerForElement(state, child, tbHeightFloat, wantDivider);
    }
  }
  return res;
}

double MeasureAndStyleTrayGrid(FrameworkElement const& grid, int& childrenCount,
                               TaskbarState& state, bool styleChildren) {
  if (!grid) {
    childrenCount = 0;
    return 0.0;
  }
  const int total = Media::VisualTreeHelper::GetChildrenCount(grid);
  const std::wstring cornerStr = std::to_wstring(g_settings.userDefinedTaskButtonCornerRadius);
  const uint64_t gen = g_settings.settingsGeneration;
  double sumWidth = 0.0;
  int valid = 0;
  for (int i = 0; i < total; ++i) {
    auto child = Media::VisualTreeHelper::GetChild(grid, i).try_as<FrameworkElement>();
    if (!child) continue;
    const double w = static_cast<double>(child.ActualWidth());
    if (w <= 0.0) continue;
    const auto rect = child.TransformToVisual(grid).TransformBounds(
        winrt::Windows::Foundation::Rect(0, 0, static_cast<float>(w),
                                         static_cast<float>(child.ActualHeight())));
    if (rect.X < -1000.0f || rect.Y < -1000.0f) continue;
    sumWidth += w;
    ++valid;
    if (styleChildren) {
      void* abi = winrt::get_abi(child);
      if (state.styledElementGen[abi] != gen) {
        const auto cls = winrt::get_class_name(child);
        ClearStringOnUndoOnce(child, std::wstring(cls.c_str()), L"CornerRadius", false);
        SetElementPropertyFromString(child, cls.c_str(), L"CornerRadius", cornerStr);
        state.styledElementGen[abi] = gen;
      }
    }
  }
  childrenCount = valid;
  return sumWidth;
}

// ---------------------------------------------------------------------------
// Settings
// ---------------------------------------------------------------------------
void UpdateGlobalSettings() {
  auto getInt = [](PCWSTR key) { return Wh_GetIntSetting(key); };
  auto clamp = [](int v, int lo, int hi) { return v < lo ? lo : v > hi ? hi : v; };

  g_settings.userDefinedFlatTaskbarBottomCorners = (getInt(L"FlatTaskbarBottomCorners") != 0);
  g_settings.userDefinedFullWidthTaskbarBackground =
      (getInt(L"FullWidthTaskbarBackground") != 0) || g_unloading;
  if (g_settings.userDefinedFullWidthTaskbarBackground) {
    g_settings.userDefinedFlatTaskbarBottomCorners = true;
  }
  g_settings.userDefinedIgnoreShowDesktopButton = (getInt(L"IgnoreShowDesktopButton") != 0);
  g_settings.userDefinedTrayAreaDivider = (getInt(L"TrayAreaDivider") != 0) && !g_unloading;
  g_settings.userDefinedStyleTrayArea = (getInt(L"StyleTrayArea") != 0);
  g_settings.userDefinedWidgetLeftmost = (getInt(L"WidgetLeftmost") != 0);
  g_settings.userDefinedPinStartButtonLeft = (getInt(L"PinStartButtonLeft") != 0);
  g_settings.userDefinedAlignFlyoutInner = (getInt(L"AlignFlyoutInner") != 0);
  g_settings.userDefinedCustomizeTaskbarBackground = (getInt(L"CustomizeTaskbarBackground") != 0);

  if (PCWSTR divAlign = Wh_GetStringSetting(L"AppsDividerAlignment")) {
    g_settings.userDefinedDividerLeftAligned = (_wcsicmp(divAlign, L"left") == 0);
    Wh_FreeStringSetting(divAlign);
  }

  g_settings.userDefinedTrayTaskGap = g_unloading ? 0 : std::max(0, getInt(L"TrayTaskGap"));
  g_settings.userDefinedTaskbarBackgroundHorizontalPadding =
      g_unloading ? 0 : std::max(0, getInt(L"TaskbarBackgroundHorizontalPadding"));
  const int offsetY = abs(getInt(L"TaskbarOffsetY"));
  g_settings.userDefinedTaskbarOffsetY =
      (g_unloading || g_settings.userDefinedFlatTaskbarBottomCorners) ? 0 : -offsetY;

  g_settings.userDefinedTaskbarHeight =
      g_unloading ? 44 : clamp(abs(getInt(L"TaskbarHeight")), 44, 200);
  g_settings.userDefinedTaskbarIconSize = g_unloading ? 24 : std::max(24, getInt(L"TaskbarIconSize"));
  g_settings.userDefinedTrayIconSize = std::max(15, getInt(L"TrayIconSize"));
  g_settings.userDefinedTaskbarButtonSize =
      g_unloading ? 44 : std::max(44, getInt(L"TaskbarButtonSize"));
  g_settings.userDefinedTrayButtonSize = std::max(20, getInt(L"TrayButtonSize"));

  float tcr = std::clamp(static_cast<float>(getInt(L"TaskbarCornerRadius")), 0.0f,
                         g_settings.userDefinedTaskbarHeight * 0.5f);
  g_settings.userDefinedTaskbarCornerRadius = g_unloading ? 0.0f : tcr;
  g_settings.userDefinedTaskButtonCornerRadius =
      g_unloading ? 0 : clamp(abs(getInt(L"TaskButtonCornerRadius")), 0,
                              static_cast<int>(g_settings.userDefinedTaskbarHeight / 2));

  g_settings.userDefinedTaskbarBackgroundOpacity = clamp(abs(getInt(L"TaskbarBackgroundOpacity")), 0, 100);
  g_settings.userDefinedTaskbarBackgroundTint = clamp(abs(getInt(L"TaskbarBackgroundTint")), 0, 100);
  g_settings.userDefinedTaskbarBackgroundLuminosity =
      clamp(abs(getInt(L"TaskbarBackgroundLuminosity")), 0, 100);
  g_settings.userDefinedTaskbarBorderOpacity =
      static_cast<uint8_t>(std::lround(clamp(abs(getInt(L"TaskbarBorderOpacity")), 0, 100) * 2.55f));
  g_settings.userDefinedTaskbarBorderThickness =
      g_unloading ? 0.0 : (clamp(abs(getInt(L"TaskbarBorderThickness")), 0, 100) * 0.1);
  g_settings.userDefinedAppsDividerThickness =
      g_unloading ? 0.0 : (clamp(abs(getInt(L"AppsDividerThickness")), 0, 100) * 0.1);
  g_settings.userDefinedAppsDividerVerticalScale =
      g_unloading ? 0.0f : (clamp(abs(getInt(L"AppsDividerVerticalScale")), 0, 100) / 100.0f);

  PCWSTR rawHex = Wh_GetStringSetting(L"TaskbarBorderColorHex");
  PCWSTR hex = (rawHex && *rawHex != L'\0') ? rawHex : L"#ffffff";
  if (*hex == L'#') ++hex;
  unsigned int r = 255, g = 255, b = 255;
  if (swscanf_s(hex, L"%02x%02x%02x", &r, &g, &b) != 3) r = g = b = 255;
  g_settings.borderColorR = r;
  g_settings.borderColorG = g;
  g_settings.borderColorB = b;
  if (rawHex) Wh_FreeStringSetting(rawHex);

  if (PCWSTR dividerAppNames = Wh_GetStringSetting(L"DividedAppNames")) {
    g_settings.userDefinedDividedAppNames = SplitAndTrim(dividerAppNames);
    Wh_FreeStringSetting(dividerAppNames);
  } else {
    g_settings.userDefinedDividedAppNames.clear();
  }
  g_dividedAppRegexes = CompileRegexPatterns(g_settings.userDefinedDividedAppNames);
  ++g_settings.settingsGeneration;
  InvalidateTaskbarWidgetsEnabledCache();
  RefreshCachedFlyoutSettings();
}

// ---------------------------------------------------------------------------
// Tray frame alignment & dynamic size handlers
// ---------------------------------------------------------------------------
std::atomic<int> g_applyStyleSuccessCount{0};
FrameworkElement g_trayFrameCentered{nullptr};
winrt::event_token g_trayFrameLayoutToken{};
FrameworkElement g_trayFrameSizeWatched{nullptr};
winrt::event_token g_trayFrameSizeToken{};
FrameworkElement g_trayGridSizeWatched{nullptr};
winrt::event_token g_trayGridSizeToken{};

void OnTraySizeChanged(winrt::Windows::Foundation::IInspectable const&,
                       SizeChangedEventArgs const& args);

void UnbindTraySizeHandlers() {
  auto detach = [](FrameworkElement& el, winrt::event_token& tok, PCWSTR label) {
    if (!el) return;
    try {
      if (tok) {
        el.SizeChanged(tok);
        AppendTextTrace(label);
      }
    } catch (...) {
    }
    tok = {};
    el = nullptr;
  };
  detach(g_trayFrameSizeWatched, g_trayFrameSizeToken, L"unload-clean: trayFrame.SizeChanged unsubscribed");
  detach(g_trayGridSizeWatched, g_trayGridSizeToken, L"unload-clean: trayGrid.SizeChanged unsubscribed");
}

void EnsureTraySizeHandlers(FrameworkElement const& trayFrame, FrameworkElement const& trayGrid) {
  auto attach = [](FrameworkElement const& target, FrameworkElement& watched,
                   winrt::event_token& tok) {
    if (!target || (watched == target && tok)) return;
    if (watched && tok) {
      try {
        watched.SizeChanged(tok);
      } catch (...) {
      }
    }
    watched = target;
    tok = target.SizeChanged({&OnTraySizeChanged});
  };
  attach(trayFrame, g_trayFrameSizeWatched, g_trayFrameSizeToken);
  attach(trayGrid, g_trayGridSizeWatched, g_trayGridSizeToken);
}

void UnbindTrayFrameCentered() {
  if (!g_trayFrameCentered) return;
  try {
    if (g_trayFrameLayoutToken) {
      g_trayFrameCentered.LayoutUpdated(g_trayFrameLayoutToken);
      AppendTextTrace(L"unload-clean: trayFrame.LayoutUpdated unsubscribed");
    }
  } catch (...) {
  }
  g_trayFrameLayoutToken = {};
  g_trayFrameCentered = nullptr;
}

void EnsureTrayFrameCentered(FrameworkElement const& trayFrame) {
  if (!trayFrame) return;
  auto weakTray = winrt::make_weak(trayFrame);
  SetOnce<VerticalAlignment>(
      UndoKey(winrt::get_abi(trayFrame), L"VerticalAlignment"), VerticalAlignment::Center,
      [trayFrame] { return trayFrame.VerticalAlignment(); },
      [weakTray](VerticalAlignment v) {
        if (auto el = weakTray.get()) el.VerticalAlignment(v);
      });
  if (g_trayFrameCentered == trayFrame && g_trayFrameLayoutToken) return;
  if (g_trayFrameCentered && g_trayFrameLayoutToken) {
    try {
      g_trayFrameCentered.LayoutUpdated(g_trayFrameLayoutToken);
    } catch (...) {
    }
  }
  g_trayFrameCentered = trayFrame;
  g_trayFrameLayoutToken = trayFrame.LayoutUpdated([weakTray](auto const&, auto const&) {
    if (auto el = weakTray.get(); el && el.VerticalAlignment() != VerticalAlignment::Center) {
      el.VerticalAlignment(VerticalAlignment::Center);
    }
  });
}

// ---------------------------------------------------------------------------
// Single-clock Dock Layout Model & Rig (R21, R22, R24, R25, R26, R27)
// ---------------------------------------------------------------------------
double g_taskbarClusterDeltaX = 0.0;
bool g_taskbarClusterDeltaValid = false;
static double g_lastAppliedOffsets[3] = {-1e9, -1e9, -1e9};

enum class DockSection : size_t { StartButton = 0, Widget = 1, Taskbar = 2, Tray = 3 };
constexpr int kDockSlideMs = 250;
constexpr double kDockSizeHoldDip = 8.0;
constexpr double kUnstableJumpRatio = 0.25;
constexpr int kUnstableSettleMs = 800;
constexpr int kWidgetOverlapCorrection = -6;
constexpr int kWidgetPanelNudge = 0;

struct DockSectionLayout {
  double width = 0;
  double visualWidth = 0;
  double defaultStart = 0;
  double targetStart = 0;
  std::optional<DockSection> parent;
};

struct DockInputs {
  double rootWidth = 0;
  double clusterWidth = 0;
  bool widgetInCluster = false;
  double trayContentWidth = 0;
  double widgetLayoutWidth = 0;
  double widgetVisualWidth = 0;
  double widgetDefaultStart = 0;
  double clusterDefaultStart = 0;
  double showDesktopWidth = 0;
  bool widgetPresent = false;
  bool widgetLeftmost = false;
  bool trayInRepeater = false;
  bool startButtonSection = false;
  double startButtonWidth = 0;
  double startButtonDefaultStart = 0;
  int padding = 0;
  int trayGap = 0;
  double widgetInkInset = 0.0;
  double trayInkInset = 0.0;
};

// Zero-allocation stack layout table (replaces std::map + std::vector per ApplyStyle).
struct DockLayout {
  DockSectionLayout sections[4]{};
  bool hasSection[4]{};
  double rootWidth = 0;
  double padding = 0;
  double trayGapWithWidget = 0;
  double trayWidth = 0;
  double dockWidth = 0;
  double dockLeft = 0;
  bool widgetPresent = false;
  bool widgetLeftmost = false;
};

DockLayout ComputeDockLayout(DockInputs const& in) {
  DockLayout layout;
  layout.rootWidth = in.rootWidth;
  layout.padding = static_cast<double>(in.padding);
  layout.widgetPresent = in.widgetPresent;
  layout.widgetLeftmost = in.widgetPresent && in.widgetLeftmost;

  const double gapBeforeCenter = in.widgetPresent ? static_cast<double>(in.trayGap) : 0.0;
  const double gapBeforeTray = static_cast<double>(in.trayGap);
  layout.trayGapWithWidget = gapBeforeTray;
  layout.trayWidth = in.trayContentWidth + gapBeforeCenter + gapBeforeTray;
  layout.dockWidth = in.clusterWidth + layout.trayWidth + layout.padding * 2.0 +
                     (in.widgetPresent ? in.widgetLayoutWidth : 0.0) +
                     (in.startButtonSection ? in.startButtonWidth : 0.0);
  if (!(layout.dockWidth > 0.0)) layout.dockWidth = in.clusterWidth + layout.trayWidth;
  layout.dockLeft = (in.rootWidth - layout.dockWidth) / 2.0;

  const double contentLeft = layout.dockLeft + layout.padding + in.showDesktopWidth;

  DockSectionLayout taskbar;
  taskbar.width = in.clusterWidth;
  taskbar.defaultStart =
      in.clusterDefaultStart > 0.0 ? in.clusterDefaultStart : (in.rootWidth - in.clusterWidth) * 0.5;
  taskbar.targetStart =
      contentLeft + (layout.widgetLeftmost ? in.widgetLayoutWidth + in.trayGap : 0.0) +
      (in.startButtonSection ? in.startButtonWidth : 0.0);

  DockSectionLayout tray;
  tray.width = layout.trayWidth;
  tray.defaultStart = in.rootWidth - in.trayContentWidth;
  tray.targetStart = layout.dockLeft + layout.dockWidth - layout.padding - in.trayContentWidth;

  DockSectionLayout startButton;
  startButton.width = in.startButtonWidth;
  startButton.visualWidth = in.startButtonWidth;
  startButton.defaultStart = in.startButtonDefaultStart;
  startButton.parent = DockSection::Taskbar;
  startButton.targetStart =
      layout.widgetLeftmost ? contentLeft + in.widgetLayoutWidth + in.trayGap : contentLeft;

  DockSectionLayout widget;
  widget.width = in.widgetLayoutWidth;
  widget.visualWidth = in.widgetVisualWidth;
  widget.defaultStart = in.widgetDefaultStart;
  widget.parent = DockSection::Taskbar;
  widget.targetStart = (layout.widgetLeftmost ? contentLeft
                                              : taskbar.targetStart + in.clusterWidth + in.trayGap) +
                       static_cast<double>(kWidgetPanelNudge);

  layout.sections[static_cast<size_t>(DockSection::Taskbar)] = taskbar;
  layout.hasSection[static_cast<size_t>(DockSection::Taskbar)] = true;
  layout.sections[static_cast<size_t>(DockSection::Tray)] = tray;
  layout.hasSection[static_cast<size_t>(DockSection::Tray)] = true;
  if (in.widgetPresent) {
    layout.sections[static_cast<size_t>(DockSection::Widget)] = widget;
    layout.hasSection[static_cast<size_t>(DockSection::Widget)] = true;
  }
  if (in.startButtonSection) {
    layout.sections[static_cast<size_t>(DockSection::StartButton)] = startButton;
    layout.hasSection[static_cast<size_t>(DockSection::StartButton)] = true;
  }
  return layout;
}

DockSectionLayout const* FindDockSection(DockLayout const& layout, DockSection wanted) {
  const size_t idx = static_cast<size_t>(wanted);
  return layout.hasSection[idx] ? &layout.sections[idx] : nullptr;
}

double DockSectionOffset(DockLayout const& layout, DockSection wanted) {
  auto* self = FindDockSection(layout, wanted);
  if (!self) return 0.0;
  const double parentOff = self->parent ? DockSectionOffset(layout, *self->parent) : 0.0;
  return self->targetStart - parentOff - self->defaultStart;
}

float EaseDockSlide(float progress) {
  const float x = std::clamp(progress, 0.0f, 1.0f);
  constexpr float x1 = 0.16f, y1 = 1.0f, x2 = 0.30f, y2 = 1.0f;
  auto bezier = [](float t, float p1, float p2) {
    const float u = 1.0f - t;
    return 3.0f * u * u * t * p1 + 3.0f * u * t * t * p2 + t * t * t;
  };
  auto slope = [](float t, float p1, float p2) {
    const float u = 1.0f - t;
    return 3.0f * u * u * p1 + 6.0f * u * t * (p2 - p1) + 3.0f * t * t * (1.0f - p2);
  };
  float t = x;
  for (int i = 0; i < 6; ++i) {
    const float d = slope(t, x1, x2);
    if (std::abs(d) < 1e-6f) break;
    t = std::clamp(t - (bezier(t, x1, x2) - x) / d, 0.0f, 1.0f);
  }
  return bezier(t, y1, y2);
}

struct RigSample {
  double left, width, padding, widgetWidth, widgetGap, clusterWidth, clusterGap, trayWidth;
  bool widgetLeftmost{false};
  bool widgetPresent{false};
};

struct RigSections {
  double widgetLeft, widgetRight;
  double clusterLeft, clusterRight;
  double trayLeft, trayRight;
  double gap1, gap2;
};

RigSections ComputeRigSections(RigSample const& r) {
  RigSections s{};
  if (r.widgetPresent && r.widgetLeftmost) {
    s.widgetLeft = r.left + r.padding;
    s.widgetRight = s.widgetLeft + r.widgetWidth;
    s.clusterLeft = s.widgetRight + r.widgetGap;
    s.clusterRight = s.clusterLeft + r.clusterWidth;
    s.trayLeft = s.clusterRight + r.clusterGap;
    s.trayRight = s.trayLeft + r.trayWidth;
    s.gap1 = s.clusterLeft - s.widgetRight;
    s.gap2 = s.trayLeft - s.clusterRight;
  } else if (r.widgetPresent) {
    s.clusterLeft = r.left + r.padding;
    s.clusterRight = s.clusterLeft + r.clusterWidth;
    s.widgetLeft = s.clusterRight + r.widgetGap;
    s.widgetRight = s.widgetLeft + r.widgetWidth;
    s.trayLeft = s.widgetRight + r.clusterGap;
    s.trayRight = s.trayLeft + r.trayWidth;
    s.gap1 = s.widgetLeft - s.clusterRight;
    s.gap2 = s.trayLeft - s.widgetRight;
  } else {
    s.widgetLeft = r.left + r.padding;
    s.widgetRight = s.widgetLeft;
    s.clusterLeft = r.left + r.padding;
    s.clusterRight = s.clusterLeft + r.clusterWidth;
    s.trayLeft = s.clusterRight + r.clusterGap;
    s.trayRight = s.trayLeft + r.trayWidth;
    s.gap1 = 0.0;
    s.gap2 = s.trayLeft - s.clusterRight;
  }
  return s;
}

RigSample EvalRig(TaskbarState const& state, int64_t nowMs) {
  const double p =
      state.rigStartPending
          ? 0.0
          : (state.rigDurMs > 0
                 ? std::clamp(static_cast<double>(nowMs - state.rigStartMs) /
                                  static_cast<double>(state.rigDurMs),
                              0.0, 1.0)
                 : 1.0);
  const double e = static_cast<double>(EaseDockSlide(static_cast<float>(p)));
  auto lerp = [e](double a, double b) { return a + (b - a) * e; };
  return RigSample{lerp(state.rigFromLeft, state.rigToLeft),
                   lerp(state.rigFromWidth, state.rigToWidth),
                   lerp(state.rigFromPadding, state.rigToPadding),
                   lerp(state.rigFromWidgetWidth, state.rigToWidgetWidth),
                   lerp(state.rigFromWidgetGap, state.rigToWidgetGap),
                   lerp(state.rigFromClusterWidth, state.rigToClusterWidth),
                   lerp(state.rigFromClusterGap, state.rigToClusterGap),
                   lerp(state.rigFromTrayWidth, state.rigToTrayWidth),
                   state.rigToWidgetLeftmost,
                   state.rigToWidgetPresent};
}

winrt::event_token g_renderToken{};
bool g_renderTickerAttached{false};
int64_t g_renderBaseMs{0};
winrt::Windows::Foundation::TimeSpan g_renderBaseTime{};
bool g_renderBaseValid{false};
winrt::weak_ref<FrameworkElement> g_probeRoot{};
winrt::weak_ref<FrameworkElement> g_probeStart{};
std::atomic<int> g_probeSeq{0};
std::atomic<double> g_probeRootShift{0.0};
std::atomic<double> g_probeClusterLeft{0.0};
winrt::event_token g_layoutUpdatedToken{};
bool g_layoutUpdatedAttached{false};
std::atomic<bool> g_forceApplyOnce{false};
std::atomic<bool> g_forceTraceApply{false};
std::atomic<bool> g_immediateLayoutApplyQueued{false};
std::atomic<int> g_layoutRetryBudget{0};
constexpr int kLayoutRetryLimit = 5;

void StopRenderTicker();
void ReassertVerticalCarriers(TaskbarState& state, PCWSTR source);
void ReassertHorizontalCarriersOnLayoutPass(TaskbarState& state, std::wstring const& monitorName,
                                            PCWSTR source);

void RestoreTrackedChildClip(TaskbarState& state, FrameworkElement const& child,
                             TaskbarState::ClusterChildTrack& track) {
  if (track.ownedClipAbi) {
    state.ownedClipAbis.erase(track.ownedClipAbi);
    track.ownedClipAbi = nullptr;
  }
  if (!track.clipped) {
    track.savedClip = nullptr;
    return;
  }
  if (child) {
    try {
      if (auto v = winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::GetElementVisual(
              child)) {
        v.Clip(track.savedClip);
      }
    } catch (...) {
    }
  }
  track.savedClip = nullptr;
  track.clipped = false;
}

void ClearClusterChildClips(TaskbarState& state) {
  for (auto& [abi, track] : state.clusterChildTracks) {
    if (track.clipped || track.ownedClipAbi) {
      RestoreTrackedChildClip(state, track.element.get(), track);
    }
  }
  if (auto repeater = state.slideRepeater.get()) {
    int count = 0;
    try {
      count = Media::VisualTreeHelper::GetChildrenCount(repeater);
    } catch (...) {
      count = 0;
    }
    for (int i = 0; i < count; ++i) {
      try {
        auto child = Media::VisualTreeHelper::GetChild(repeater, i).try_as<FrameworkElement>();
        if (!child) continue;
        if (auto v = winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::GetElementVisual(
                child)) {
          if (auto cur = v.Clip(); cur && state.ownedClipAbis.contains(winrt::get_abi(cur))) {
            state.ownedClipAbis.erase(winrt::get_abi(cur));
            v.Clip(nullptr);
          }
        }
      } catch (...) {
      }
    }
  }
  state.ownedClipAbis.clear();
  state.hasClippedClusterChild = false;
}

void DriveClusterChildren(TaskbarState& state, double clusterLeft, double clusterRight,
                          double rootShift, bool emitTrace) {
  auto repeater = state.slideRepeater.get();
  if (!repeater) return;
  int count = 0;
  try {
    count = Media::VisualTreeHelper::GetChildrenCount(repeater);
  } catch (...) {
    return;
  }
  auto trayFrame = state.clusterTrayFrame.get();
  auto widgetButton = state.clusterWidgetButton.get();
  auto excludeButton = state.clusterExcludeButton.get();
  const bool membershipKnown = trayFrame != nullptr;
  std::vector<void*> seenAbis;
  seenAbis.reserve(static_cast<size_t>(count));
  bool anyClipped = false;

  struct ChildSnap {
    FrameworkElement child{nullptr};
    winrt::Windows::UI::Composition::Visual visual{nullptr};
    void* abi{nullptr};
    std::wstring name;
    double actualX{0.0};
    double actualTop{0.0};
    double width{0.0};
    winrt::Windows::Foundation::Numerics::float3 curOffset{};
    bool isRecycledOffscreen{false};
    bool isTaskListBtn{false};
    bool hadPrev{false};
    bool prevSettledLive{false};
    bool prevExiting{false};
    bool actualXChanged{false};
    bool iconDropped{false};
    bool overlapsAnyLive{false};
    bool overlapsShiftedLive{false};
    bool isExiting{false};
  };
  std::vector<ChildSnap> snaps;
  snaps.reserve(static_cast<size_t>(count));

  for (int i = 0; i < count; ++i) {
    FrameworkElement child{nullptr};
    double actualNow = 0.0, actualTop = 0.0, childW = 0.0;
    std::wstring name;
    try {
      child = Media::VisualTreeHelper::GetChild(repeater, i).try_as<FrameworkElement>();
      if (!child) continue;
      name = std::wstring(child.Name());
      const auto actual = child.ActualOffset();
      actualNow = static_cast<double>(actual.x);
      actualTop = static_cast<double>(actual.y);
      childW = static_cast<double>(child.ActualWidth());
    } catch (...) {
      continue;
    }
    const bool isContent =
        membershipKnown
            ? IsClusterContentChild(child, actualNow, actualTop, widgetButton, trayFrame,
                                    excludeButton)
            : (name == L"LaunchListButton" || name == L"TaskListButton");
    if (!isContent) {
      // Never leave a mod-applied InsetClip on a recycled/offscreen or excluded button:
      // ItemsRepeater reuses recycled TaskListButtons for newly opened apps, so any leaked
      // clip would permanently slice the next app's icon in half.
      void* abiSkip = winrt::get_abi(child);
      if (auto itSkip = state.clusterChildTracks.find(abiSkip);
          itSkip != state.clusterChildTracks.end()) {
        RestoreTrackedChildClip(state, child, itSkip->second);
      } else if (!state.ownedClipAbis.empty()) {
        try {
          if (auto vSkip =
                  winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::GetElementVisual(
                      child)) {
            if (auto cur = vSkip.Clip();
                cur && state.ownedClipAbis.contains(winrt::get_abi(cur))) {
              state.ownedClipAbis.erase(winrt::get_abi(cur));
              vSkip.Clip(nullptr);
            }
          }
        } catch (...) {
        }
      }
      continue;
    }
    auto v = winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::GetElementVisual(child);
    if (!v) continue;
    void* abi = winrt::get_abi(child);
    seenAbis.push_back(abi);

    ChildSnap snap;
    snap.child = std::move(child);
    snap.visual = std::move(v);
    snap.abi = abi;
    snap.name = std::move(name);
    snap.actualX = actualNow;
    snap.actualTop = actualTop;
    snap.width = childW;
    snap.curOffset = snap.visual.Offset();
    snap.isRecycledOffscreen = (snap.curOffset.x < -1000.0f || snap.curOffset.y < -1000.0f);
    snap.isTaskListBtn = (snap.name == L"TaskListButton");
    if (auto it = state.clusterChildTracks.find(abi); it != state.clusterChildTracks.end()) {
      snap.hadPrev = true;
      snap.prevSettledLive = it->second.settledLive;
      snap.prevExiting = it->second.exiting;
      snap.actualXChanged = std::abs(actualNow - it->second.lastActualX) > 0.5;
    }
    snap.iconDropped = snap.isTaskListBtn && !snap.isRecycledOffscreen &&
                       IsExitingTaskListButton(snap.child);
    snaps.push_back(std::move(snap));
  }

  // Pass 2: detect closing TaskListButtons on frame 0 (before Icon.Translation.y even begins
  // dropping). When Windows removes an app, ItemsRepeater immediately re-lays out the remaining
  // live items (+24 dip right on centered taskbar) while leaving the closing TaskListButton in the
  // visual tree at its stale pre-close ActualOffset.x, creating an immediate geometric overlap in
  // repeater layout coordinates against the shifted neighbor.
  for (size_t i = 0; i < snaps.size(); ++i) {
    auto& s = snaps[i];
    if (!s.isTaskListBtn || s.isRecycledOffscreen || !s.hadPrev) continue;
    for (size_t j = 0; j < snaps.size(); ++j) {
      if (i == j) continue;
      const auto& o = snaps[j];
      if (o.isRecycledOffscreen || o.prevExiting) continue;
      const double overlap =
          std::min(s.actualX + s.width, o.actualX + o.width) - std::max(s.actualX, o.actualX);
      if (overlap > 1.0) {
        s.overlapsAnyLive = true;
        if (!o.isTaskListBtn || o.actualXChanged || !o.prevSettledLive) {
          s.overlapsShiftedLive = true;
        }
      }
    }
    const bool stayExiting = s.prevExiting && (s.iconDropped || s.overlapsAnyLive);
    const bool newlyExitingByOverlap = !s.actualXChanged && s.overlapsShiftedLive;
    const bool newlyExitingByDrop = s.prevSettledLive && s.iconDropped;
    s.isExiting = stayExiting || newlyExitingByOverlap || newlyExitingByDrop;
  }

  for (auto& s : snaps) {
    auto& child = s.child;
    auto& v = s.visual;
    const double actualNow = s.actualX;
    const double actualTop = s.actualTop;
    const double childW = s.width;
    const auto& name = s.name;
    const bool hadPrev = s.hadPrev;
    const bool actualXChanged = s.actualXChanged;
    const auto cur = s.curOffset;
    const bool isRecycledOffscreen = s.isRecycledOffscreen;
    auto& track = state.clusterChildTracks[s.abi];
    track.element = winrt::make_weak(child);

    double childLeftInRoot = actualNow + rootShift;
    bool needOffsetSnap = false;

    try {
      if (s.isExiting) {
        // Pin the closing icon at its exact pre-close screen X while RootGrid shifts to absorb
        // the shell's +24 dip live-item reflow, so it drops straight down in place like native
        // Win11 instead of jumping -24 dip left onto its neighbor.
        if (!track.exiting) {
          track.exiting = true;
          track.exitScreenX = track.lastScreenX;
          track.exitStartMs = NowMs();
          ScheduleExitDropFollowup(kExitDropHoldMs + 10);
          if (g_layoutTraceEnabled) {
            wchar_t row[256];
            swprintf_s(row,
                       L"rig-child-exit: seg=%d actual=%.2f exitScreenX=%.2f rootShift=%.2f "
                       L"ovl=%d drop=%d",
                       state.rigSegId, actualNow, track.exitScreenX, rootShift,
                       s.overlapsShiftedLive ? 1 : 0, s.iconDropped ? 1 : 0);
            AppendTextTrace(row);
          }
        }
        const float exitLocalX = static_cast<float>(track.exitScreenX - rootShift);
        if (auto ia = v.ImplicitAnimations(); ia && ia.HasKey(L"Offset")) {
          ia.Remove(L"Offset");
        }
        if (std::abs(cur.x - exitLocalX) > 0.25f) {
          v.StopAnimation(L"Offset");
          v.Offset({exitLocalX, cur.y, cur.z});
        }
        childLeftInRoot = track.exitScreenX;
      } else {
        track.exiting = false;
        track.exitStartMs = 0;
        track.lastActualX = actualNow;
        track.lastScreenX = actualNow + rootShift;
        if (isRecycledOffscreen) {
          track.settledLive = false;
        } else if (!s.iconDropped) {
          track.settledLive = true;
        }
        const float targetX = static_cast<float>(actualNow);
        needOffsetSnap =
            hadPrev && !isRecycledOffscreen && (actualXChanged || std::abs(cur.x - targetX) > 0.5f);
        if (hadPrev && !isRecycledOffscreen) {
          if (auto ia = v.ImplicitAnimations(); ia && ia.HasKey(L"Offset")) {
            ia.Remove(L"Offset");
          }
        }
        if (needOffsetSnap) {
          v.StopAnimation(L"Offset");
          v.Offset({targetX, cur.y, cur.z});
        }
      }
      const double childRightInRoot = childLeftInRoot + childW;
      const double overflowLeft = clusterLeft - childLeftInRoot;
      const double overflowRight = childRightInRoot - clusterRight;
      if (overflowLeft > 0.5 || overflowRight > 0.5) {
        if (!track.clipped) {
          auto existing = v.Clip();
          if (existing && state.ownedClipAbis.contains(winrt::get_abi(existing))) {
            track.savedClip = nullptr;
          } else {
            track.savedClip = existing;
          }
          track.clipped = true;
        }
        if (track.ownedClipAbi) {
          state.ownedClipAbis.erase(track.ownedClipAbi);
          track.ownedClipAbi = nullptr;
        }
        const double vW = v.Size().x > 0.5f ? static_cast<double>(v.Size().x) : childW;
        auto newClip = v.Compositor().CreateInsetClip(
            static_cast<float>(std::clamp(overflowLeft, 0.0, vW)), 0.0f,
            static_cast<float>(std::clamp(overflowRight, 0.0, vW)), 0.0f);
        void* clipAbi = winrt::get_abi(newClip);
        state.ownedClipAbis.emplace(clipAbi, true);
        track.ownedClipAbi = clipAbi;
        v.Clip(newClip);
        anyClipped = true;
      } else if (track.clipped) {
        RestoreTrackedChildClip(state, child, track);
      } else if (!state.ownedClipAbis.empty()) {
        if (auto curClip = v.Clip();
            curClip && state.ownedClipAbis.contains(winrt::get_abi(curClip))) {
          state.ownedClipAbis.erase(winrt::get_abi(curClip));
          v.Clip(nullptr);
        }
      }
    } catch (...) {
    }
    if (!hadPrev && g_layoutTraceEnabled) {
      std::wstring cls;
      double defIconW = -1.0;
      try {
        cls = std::wstring(winrt::get_class_name(child));
        if (auto defIcon = FindChildByName(child, L"DefaultIcon")) {
          defIconW = static_cast<double>(defIcon.ActualWidth());
        }
      } catch (...) {
      }
      wchar_t row[320];
      swprintf_s(row,
                 L"rig-child-new: seg=%d cls=%s actual=(%.2f,%.2f) cur=(%.2f,%.2f) snap=%d "
                 L"childR=%.2f clusterR=%.2f clip=%d defIconW=%.2f",
                 state.rigSegId, cls.c_str(), actualNow, actualTop, static_cast<double>(cur.x),
                 static_cast<double>(cur.y), needOffsetSnap ? 1 : 0, actualNow + rootShift + childW,
                 clusterRight, track.clipped ? 1 : 0, defIconW);
      AppendTextTrace(row);
    }
    if (emitTrace && g_layoutTraceEnabled && name != L"LaunchListButton" &&
        name != L"TaskListButton") {
      std::wstring cls;
      try {
        cls = std::wstring(winrt::get_class_name(child));
      } catch (...) {
      }
      wchar_t row[256];
      swprintf_s(row, L"rig-child: seg=%d cls=%s actual=%.2f from=%.2f to=%.2f painted=%.2f",
                 state.rigSegId, cls.c_str(), actualNow, static_cast<double>(cur.x), actualNow,
                 actualNow);
      AppendTextTrace(row);
    }
  }

  for (auto it = state.clusterChildTracks.begin(); it != state.clusterChildTracks.end();) {
    if (std::find(seenAbis.begin(), seenAbis.end(), it->first) == seenAbis.end()) {
      RestoreTrackedChildClip(state, it->second.element.get(), it->second);
      it = state.clusterChildTracks.erase(it);
    } else {
      ++it;
    }
  }
  state.hasClippedClusterChild = anyClipped;
}

void ScheduleImmediateLayoutApply(std::wstring const& monitorName) {
  if (g_unloading || g_backgroundWorkersTerminal.load()) return;
  if (g_immediateLayoutApplyQueued.exchange(true)) return;
  auto queue = winrt::Windows::System::DispatcherQueue::GetForCurrentThread();
  if (!queue) {
    g_immediateLayoutApplyQueued = false;
    return;
  }
  std::wstring mon = monitorName;
  if (!queue.TryEnqueue([mon] {
        g_immediateLayoutApplyQueued = false;
        if (g_unloading || g_backgroundWorkersTerminal.load()) return;
        auto it = g_taskbarStates.find(mon);
        if (it == g_taskbarStates.end()) return;
        if (auto root = it->second.traceRoot.get()) {
          g_forceApplyOnce = true;
          ApplyStyle(root, mon, false);
        }
      })) {
    g_immediateLayoutApplyQueued = false;
  }
}

HWND FindTaskbarWndForMonitor(std::wstring const& monitorName) {
  HWND primary = FindCurrentProcessTaskbarWnd();
  auto matchesMonitor = [&](HWND hwnd) {
    if (!hwnd || !IsWindow(hwnd)) return false;
    if (monitorName.empty()) return true;
    HMONITOR hMon = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
    MONITORINFOEXW mi{};
    mi.cbSize = sizeof(mi);
    return GetMonitorInfoW(hMon, &mi) && _wcsicmp(mi.szDevice, monitorName.c_str()) == 0;
  };
  if (matchesMonitor(primary)) return primary;
  const DWORD myPid = GetCurrentProcessId();
  HWND secondary = nullptr;
  int secondaryCount = 0;
  while ((secondary = FindWindowExW(nullptr, secondary, L"Shell_SecondaryTrayWnd", nullptr)) !=
         nullptr) {
    DWORD pid = 0;
    GetWindowThreadProcessId(secondary, &pid);
    if (pid != myPid) continue;
    ++secondaryCount;
    if (matchesMonitor(secondary)) return secondary;
  }
  return (secondaryCount == 0 && primary && IsWindow(primary)) ? primary : nullptr;
}

void RestoreTaskbarHitRegion(HWND hWnd, TaskbarState* state) {
  if (hWnd && IsWindow(hWnd)) {
    SetWindowRgn(hWnd, nullptr, TRUE);
    if (g_layoutTraceEnabled && !g_unloading) {
      wchar_t row[160];
      swprintf_s(row, L"hit-rgn: cleared hwnd=0x%p", static_cast<void*>(hWnd));
      AppendTextTrace(row);
    }
  }
  if (state) {
    state->hitRgnApplied = false;
    state->hitRgnRect = {};
    state->hitRgnDiam = 0;
  }
}

void UpdateTaskbarHitRegion(TaskbarState& state, double pillLeftDip, double pillWidthDip,
                            bool fullWidthOrOverflow) {
  HWND hWnd = state.hitRgnHwnd;
  if (!hWnd || !IsWindow(hWnd)) return;
  if (g_unloading || fullWidthOrOverflow || g_settings.userDefinedFullWidthTaskbarBackground ||
      state.wasOverflowing) {
    if (state.hitRgnApplied) RestoreTaskbarHitRegion(hWnd, &state);
    return;
  }
  RECT taskbarRect{};
  if (!GetWindowRect(hWnd, &taskbarRect)) return;
  const int wndW = taskbarRect.right - taskbarRect.left;
  const int wndH = taskbarRect.bottom - taskbarRect.top;
  auto root = state.traceRoot.get();
  const double rootWidth =
      root ? static_cast<double>(root.ActualWidth()) : static_cast<double>(state.lastRootWidth);
  if (wndW <= 0 || wndH <= 0 || rootWidth <= 1.0 || pillWidthDip <= 1.0 || !state.pillShapeVisual) {
    return;
  }
  const double scale = static_cast<double>(wndW) / rootWidth;
  const double pillHeightDip = static_cast<double>(state.pillShapeVisual.Size().y);
  if (pillHeightDip <= 1.0) return;
  const double pillTopDip = state.pillLocalTopDip;
  const double cornerRadiusDip =
      state.pillCornerRadius >= 0.0f
          ? static_cast<double>(state.pillCornerRadius)
          : static_cast<double>(g_settings.userDefinedTaskbarCornerRadius);
  constexpr int kMarginPx = 1;
  const int leftPx =
      std::clamp(static_cast<int>(std::floor(pillLeftDip * scale)) - kMarginPx, 0, wndW);
  const int rightPx = std::clamp(
      static_cast<int>(std::ceil((pillLeftDip + pillWidthDip) * scale)) + kMarginPx, 0, wndW);
  const int topPx =
      std::clamp(static_cast<int>(std::floor(pillTopDip * scale)) - kMarginPx, 0, wndH);
  const int bottomUnclampedPx =
      std::max(topPx + 1,
               static_cast<int>(std::ceil((pillTopDip + pillHeightDip) * scale)) + kMarginPx);
  if (rightPx <= leftPx) return;
  int diamPx = std::max(0, static_cast<int>(std::lround(2.0 * (cornerRadiusDip * scale + kMarginPx))));
  diamPx = std::min(diamPx, std::min(rightPx - leftPx, bottomUnclampedPx - topPx));
  if (state.hitRgnApplied && state.hitRgnRect.left == leftPx && state.hitRgnRect.top == topPx &&
      state.hitRgnRect.right == rightPx && state.hitRgnRect.bottom == bottomUnclampedPx &&
      state.hitRgnDiam == diamPx) {
    RECT curBox{};
    const int curType = GetWindowRgnBox(hWnd, &curBox);
    const int expectedBottom = std::min(bottomUnclampedPx, wndH);
    if (curType != ERROR && std::abs(curBox.left - leftPx) <= 2 &&
        std::abs(curBox.top - topPx) <= 2 && std::abs(curBox.right - rightPx) <= 2 &&
        std::abs(curBox.bottom - expectedBottom) <= 2) {
      return;
    }
  }
  HRGN hRgn = CreateRoundRectRgn(leftPx, topPx, rightPx + 1, bottomUnclampedPx + 1, diamPx, diamPx);
  if (!hRgn) return;
  if (SetWindowRgn(hWnd, hRgn, FALSE) == 0) {
    DeleteObject(hRgn);
    return;
  }
  state.hitRgnApplied = true;
  state.hitRgnRect = {leftPx, topPx, rightPx, bottomUnclampedPx};
  state.hitRgnDiam = diamPx;
  if (g_layoutTraceEnabled) {
    wchar_t row[224];
    swprintf_s(row, L"hit-rgn: l=%d t=%d r=%d b=%d diam=%d wnd=%dx%d", leftPx, topPx, rightPx,
               bottomUnclampedPx, diamPx, wndW, wndH);
    AppendTextTrace(row);
  }
}

bool WriteHorizontalCarriers(TaskbarState& state, RigSample const& r, bool emitTrace,
                             int64_t nowMs) {
  auto root = state.traceRoot.get();
  auto startButton = state.traceStartButton.get();
  auto grid = state.slideTrayGrid.get();
  auto host = state.traceWidgetHost.get();
  auto panel = state.traceWidgetPanel.get();
  auto rootGridElement = state.traceRootGrid.get();
  if (!root || !startButton || !grid || !rootGridElement || !state.pillGeometry ||
      !state.pillShapeVisual || !state.pillBorderGeometry) {
    return false;
  }

  const double pl = r.left;
  const double pw = r.width;
  const RigSections s = ComputeRigSections(r);
  const double layoutNow = LayoutLeftInRoot(startButton, root);
  const double rootShift = s.clusterLeft - layoutNow;
  DriveClusterChildren(state, s.clusterLeft, s.clusterRight, rootShift, emitTrace);
  const double pillLocalOffset = pl - rootShift;
  g_probeRootShift.store(rootShift);
  g_probeClusterLeft.store(s.clusterLeft);
  const double trayLayoutNow = LayoutLeftInRoot(grid, root);
  const double trayOffsetNow = s.trayLeft - trayLayoutNow;

  if (emitTrace && g_layoutTraceEnabled) {
    const double rawP =
        state.rigStartPending
            ? 0.0
            : (state.rigDurMs > 0
                   ? std::clamp(static_cast<double>(nowMs - state.rigStartMs) /
                                    static_cast<double>(state.rigDurMs),
                                0.0, 1.0)
                   : 1.0);
    wchar_t row[544];
    swprintf_s(row,
               L"rig: seg=%d pl=%.2f pr=%.2f pw=%.2f wl=%.2f wr=%.2f cl=%.2f cr=%.2f tl=%.2f "
               L"tr=%.2f ckr=%.2f g1=%.2f g2=%.2f now=%lld rawP=%.3f layout=%.2f rootShift=%.2f "
               L"trayLayout=%.2f trayOff=%.2f wlm=%d wp=%d",
               state.rigSegId, pl, pl + pw, pw, s.widgetLeft, s.widgetRight, s.clusterLeft,
               s.clusterRight, s.trayLeft, s.trayRight, s.trayRight, s.gap1, s.gap2,
               static_cast<long long>(nowMs), rawP, layoutNow, rootShift, trayLayoutNow,
               trayOffsetNow, r.widgetLeftmost ? 1 : 0, r.widgetPresent ? 1 : 0);
    AppendTextTrace(row);
  }

  if (auto rootVisual =
          winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::GetElementVisual(
              rootGridElement)) {
    rootVisual.StopAnimation(L"Offset");
    rootVisual.Offset({static_cast<float>(rootShift), rootVisual.Offset().y, rootVisual.Offset().z});
  }
  const float clipHeight = state.pillShapeVisual.Size().y;
  state.pillGeometry.Size({static_cast<float>(pw), clipHeight});
  state.pillShapeVisual.Size({static_cast<float>(pw), clipHeight});
  state.pillBorderGeometry.Size(
      {static_cast<float>(pw - state.pillBorderThickness), clipHeight - state.pillBorderThickness});
  state.pillGeometry.Offset({static_cast<float>(pillLocalOffset), state.pillGeometry.Offset().y});
  state.pillShapeVisual.Offset(
      {static_cast<float>(pillLocalOffset), state.pillShapeVisual.Offset().y, 0.0f});

  if (emitTrace && g_layoutTraceEnabled) {
    const double rawPNow =
        state.rigStartPending
            ? 0.0
            : (state.rigDurMs > 0
                   ? std::clamp(static_cast<double>(nowMs - state.rigStartMs) /
                                    static_cast<double>(state.rigDurMs),
                                0.0, 1.0)
                   : 1.0);
    wchar_t row[288];
    swprintf_s(row,
               L"pillwrite: src=rig seg=%d rigActive=%d rawP=%.3f off=%.2f size=%.2f pl=%.2f "
               L"pw=%.2f wall=%lld",
               state.rigSegId, state.rigActive ? 1 : 0, rawPNow, pillLocalOffset, pw, pl, pw,
               static_cast<long long>(WallClockMs()));
    AppendTextTrace(row);
  }

  if (r.widgetPresent && panel) {
    double hostOffset = 0.0;
    if (host) {
      if (auto hv = winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::GetElementVisual(
              host)) {
        hostOffset = static_cast<double>(hv.Offset().x);
      }
    }
    if (auto pv = winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::GetElementVisual(
            panel)) {
      pv.StopAnimation(L"Offset");
      pv.Offset({static_cast<float>(s.widgetLeft - rootShift - hostOffset), pv.Offset().y,
                 pv.Offset().z});
    }
  }
  if (auto gv = winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::GetElementVisual(
          grid)) {
    gv.StopAnimation(L"Offset");
    gv.Offset({static_cast<float>(trayOffsetNow), gv.Offset().y, gv.Offset().z});
  }
  if (auto trayHost = state.slideTrayHost.get()) {
    const float desiredHostX =
        static_cast<float>(state.nativeTrayTranslationX - static_cast<float>(rootShift));
    const float desiredHostY = state.vAlignValid
                                   ? static_cast<float>(state.vAlignTargetTrayHostY)
                                   : static_cast<float>(trayHost.Translation().y);
    ApplyTrayHostTranslation(state, trayHost, desiredHostX, desiredHostY);
  }
  UpdateTaskbarHitRegion(state, pl, pw, false);
  return true;
}

void ReassertHorizontalCarriersOnLayoutPass(TaskbarState& state, std::wstring const& monitorName,
                                            PCWSTR source) {
  if (g_unloading || g_backgroundWorkersTerminal.load() || state.rigSegId <= 0 ||
      !state.pillGeometry) {
    return;
  }
  auto root = state.traceRoot.get();
  auto startButton = state.traceStartButton.get();
  auto grid = state.slideTrayGrid.get();
  auto rootGridElement = state.traceRootGrid.get();
  if (!root || !startButton || !grid || !rootGridElement) return;

  const int64_t evalMs =
      (state.rigActive && !state.rigStartPending && state.rigLastRenderMs > 0)
          ? state.rigLastRenderMs
          : NowMs();
  const RigSample r = EvalRig(state, evalMs);
  const RigSections s = ComputeRigSections(r);
  const double layoutNow = LayoutLeftInRoot(startButton, root);
  const double trayLayoutNow = LayoutLeftInRoot(grid, root);
  const double desiredRootShift = s.clusterLeft - layoutNow;
  const double desiredTrayOff = s.trayLeft - trayLayoutNow;

  double curRootShift = desiredRootShift;
  double curTrayOff = desiredTrayOff;
  if (auto rv = winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::GetElementVisual(
          rootGridElement)) {
    curRootShift = static_cast<double>(rv.Offset().x);
  }
  if (auto gv = winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::GetElementVisual(
          grid)) {
    curTrayOff = static_cast<double>(gv.Offset().x);
  }
  const double dRoot = desiredRootShift - curRootShift;
  const double dTray = desiredTrayOff - curTrayOff;
  const bool clusterShifted = std::abs(dRoot) > 0.5;
  const bool trayShifted = std::abs(dTray) > 0.5;

  double liveTrayW = static_cast<double>(grid.ActualWidth());
  if (auto tf = state.slideTrayFrame.get()) {
    liveTrayW = std::max(liveTrayW, static_cast<double>(tf.ActualWidth()));
  }
  const double targetTrayW = state.rigPending ? state.rigPendTrayWidth : state.rigToTrayWidth;
  const bool trayWidthChanged = liveTrayW > 1.0 && std::abs(liveTrayW - targetTrayW) >= 0.5;

  if (clusterShifted || trayShifted || state.hasClippedClusterChild) {
    WriteHorizontalCarriers(state, r, false, evalMs);
    if (g_layoutTraceEnabled) {
      wchar_t row[288];
      swprintf_s(row,
                 L"layout-sync: src=%s seg=%d active=%d dRoot=%.2f dTray=%.2f layout=%.2f "
                 L"trayLayout=%.2f trayW=%.2f targetTrayW=%.2f",
                 source, state.rigSegId, state.rigActive ? 1 : 0, dRoot, dTray, layoutNow,
                 trayLayoutNow, liveTrayW, targetTrayW);
      AppendTextTrace(row);
    }
  }
  if ((clusterShifted && !state.rigActive) || trayWidthChanged) {
    ScheduleImmediateLayoutApply(monitorName);
  }
}

void OnTraySizeChanged(winrt::Windows::Foundation::IInspectable const&,
                       SizeChangedEventArgs const& args) {
  if (g_unloading || g_backgroundWorkersTerminal.load()) return;
  const double prevW = static_cast<double>(args.PreviousSize().Width);
  const double curW = static_cast<double>(args.NewSize().Width);
  if (std::abs(curW - prevW) < 0.5) return;
  if (g_layoutTraceEnabled) {
    wchar_t row[192];
    swprintf_s(row, L"tray-size: prevW=%.2f newW=%.2f", prevW, curW);
    AppendTextTrace(row);
  }
  for (auto& entry : g_taskbarStates) {
    ReassertHorizontalCarriersOnLayoutPass(entry.second, entry.first, L"tray-size");
  }
}

void LogLayoutProbe(int source) {
  if (!g_layoutTraceEnabled) return;
  auto root = g_probeRoot.get();
  auto startButton = g_probeStart.get();
  if (!root || !startButton) return;
  const double layout = LayoutLeftInRoot(startButton, root);
  const double sbOffset = static_cast<double>(startButton.ActualOffset().x);
  const double ttv = static_cast<double>(
      startButton.TransformToVisual(root).TransformPoint({0.0f, 0.0f}).X);
  const int seq = g_probeSeq.fetch_add(1) + 1;
  wchar_t row[384];
  swprintf_s(row,
             L"lprobe: n=%d src=%d now=%lld tick=%llu layout=%.2f sbOffset=%.2f ttv=%.2f "
             L"rootShiftWritten=%.2f clusterLeft=%.2f",
             seq, source, static_cast<long long>(NowMs()),
             static_cast<unsigned long long>(GetTickCount64()), layout, sbOffset, ttv,
             g_probeRootShift.load(), g_probeClusterLeft.load());
  AppendTextTrace(row);
}

void DriveRigFrame(TaskbarState& state, int64_t nowMs) {
  if (!state.rigActive || !state.pillGeometry || state.rigDurMs <= 0) return;
  if (state.rigStartPending) {
    state.rigStartMs = nowMs;
    state.rigStartPending = false;
  }
  state.rigLastRenderMs = nowMs;
  if (g_layoutTraceEnabled) {
    LogLayoutProbe(0);
    if (auto queue = winrt::Windows::System::DispatcherQueue::GetForCurrentThread()) {
      queue.TryEnqueue([] { LogLayoutProbe(2); });
    }
  }
  const RigSample r = EvalRig(state, nowMs);
  if (!WriteHorizontalCarriers(state, r, true, nowMs)) return;

  if (nowMs - state.rigStartMs >= state.rigDurMs) {
    state.rigActive = false;
    state.rigLastRenderMs = 0;
    if (state.rigPending) {
      state.rigPending = false;
      const bool orderChanged = state.rigPendWidgetLeftmost != state.rigToWidgetLeftmost ||
                                state.rigPendWidgetPresent != state.rigToWidgetPresent;
      if (orderChanged || std::abs(state.rigPendLeft - state.rigToLeft) >= 1.0 ||
          std::abs(state.rigPendWidth - state.rigToWidth) >= 1.0) {
        state.rigFromLeft = state.rigToLeft;
        state.rigFromWidth = state.rigToWidth;
        state.rigFromPadding = state.rigToPadding;
        state.rigFromWidgetWidth = state.rigToWidgetWidth;
        state.rigFromWidgetGap = state.rigToWidgetGap;
        state.rigFromClusterWidth = state.rigToClusterWidth;
        state.rigFromClusterGap = state.rigToClusterGap;
        state.rigFromTrayWidth = state.rigToTrayWidth;
        state.rigToLeft = state.rigPendLeft;
        state.rigToWidth = state.rigPendWidth;
        state.rigToPadding = state.rigPendPadding;
        state.rigToWidgetWidth = state.rigPendWidgetWidth;
        state.rigToWidgetGap = state.rigPendWidgetGap;
        state.rigToClusterWidth = state.rigPendClusterWidth;
        state.rigToClusterGap = state.rigPendClusterGap;
        state.rigToTrayWidth = state.rigPendTrayWidth;
        state.rigToWidgetLeftmost = state.rigPendWidgetLeftmost;
        state.rigToWidgetPresent = state.rigPendWidgetPresent;
        state.rigStartMs = nowMs;
        state.rigStartPending = true;
        state.rigDurMs = kDockSlideMs;
        state.rigActive = true;
        ++state.rigSegId;
        if (utils::logging_enabled()) {
          wchar_t row[288];
          swprintf_s(row,
                     L"rig-arm: seg=%d armed=1 run=0 dLeft=%.2f dWidth=%.2f hold=%d skip=%d "
                     L"fromL=%.2f fromW=%.2f wlm=%d wp=%d",
                     state.rigSegId, state.rigToLeft - state.rigFromLeft,
                     state.rigToWidth - state.rigFromWidth, state.rigHoldApplies,
                     state.rigSkipApplies, state.rigFromLeft, state.rigFromWidth,
                     state.rigToWidgetLeftmost ? 1 : 0, state.rigToWidgetPresent ? 1 : 0);
          AppendTextTrace(row);
        }
      }
    }
  }
}

void OnRenderingTick(winrt::Windows::Foundation::IInspectable const&,
                     winrt::Windows::Foundation::IInspectable const& args) {
  int64_t now = NowMs();
  if (auto renderArgs = args.try_as<Media::RenderingEventArgs>()) {
    const auto rt = renderArgs.RenderingTime();
    if (!g_renderBaseValid) {
      g_renderBaseMs = now;
      g_renderBaseTime = rt;
      g_renderBaseValid = true;
    } else {
      now = g_renderBaseMs + (rt - g_renderBaseTime).count() / 10000;
    }
  }
  bool anyActive = false;
  for (auto& entry : g_taskbarStates) {
    ReassertVerticalCarriers(entry.second, L"render");
    DriveRigFrame(entry.second, now);
    if (entry.second.rigActive) anyActive = true;
  }
  if (!anyActive) StopRenderTicker();
}

void EnsureRenderTicker() {
  if (g_renderTickerAttached) return;
  g_renderBaseValid = false;
  g_renderToken = Media::CompositionTarget::Rendering(
      winrt::Windows::Foundation::EventHandler<winrt::Windows::Foundation::IInspectable>(
          &OnRenderingTick));
  g_renderTickerAttached = true;
}

void StopRenderTicker() {
  if (!g_renderTickerAttached) return;
  try {
    if (g_renderToken) Media::CompositionTarget::Rendering(g_renderToken);
    if (g_unloading) AppendTextTrace(L"unload-clean: CompositionTarget.Rendering unsubscribed");
  } catch (...) {
  }
  g_renderToken = {};
  g_renderTickerAttached = false;
  g_renderBaseValid = false;
}

void ReassertVerticalCarriers(TaskbarState& state, PCWSTR source) {
  if (g_unloading || !state.vAlignValid) return;
  auto rootElement = state.traceRoot.get();
  auto backgroundFill = state.traceBackgroundFill.get();
  auto startButton = state.traceStartButton.get();
  auto panelElement = state.traceWidgetPanel.get();
  auto repeaterElement = state.slideRepeater.get();
  auto gridElement = state.slideTrayGrid.get();
  auto hostElement = state.slideTrayHost.get();
  if (!rootElement || !backgroundFill || !startButton || !panelElement || !repeaterElement ||
      !gridElement || !hostElement || !state.pillShapeVisual || !state.pillGeometry) {
    return;
  }
  const double livePillH = static_cast<double>(state.pillShapeVisual.Size().y);
  const double liveClusterH = static_cast<double>(startButton.ActualHeight());
  const double liveWidgetH = static_cast<double>(panelElement.ActualHeight());
  const double liveTrayH = static_cast<double>(gridElement.ActualHeight());
  if (livePillH <= 0.5 || liveClusterH <= 0.5 || liveWidgetH <= 0.5 || liveTrayH <= 0.5) return;

  auto panelVisual =
      winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::GetElementVisual(panelElement);
  auto repeaterVisual =
      winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::GetElementVisual(repeaterElement);
  if (!panelVisual || !repeaterVisual) return;

  const double repeaterOwnNow = static_cast<double>(repeaterVisual.Offset().y);
  const double widgetOwnNow = static_cast<double>(panelVisual.Offset().y);
  const double livePillTop = CompositionOffsetYInRoot(backgroundFill, rootElement) +
                             static_cast<double>(state.pillShapeVisual.Offset().y) +
                             static_cast<double>(state.pillGeometry.Offset().y);
  const double livePillCenter = livePillTop + livePillH * 0.5;
  const double clusterOther = CompositionOffsetYInRoot(startButton, rootElement) - repeaterOwnNow;
  const double liveRepeaterTarget = livePillCenter - liveClusterH * 0.5 - clusterOther;
  const double widgetOther =
      CompositionOffsetYInRoot(panelElement, rootElement) - widgetOwnNow - repeaterOwnNow;
  const double liveWidgetTarget =
      livePillCenter - liveWidgetH * 0.5 - widgetOther - liveRepeaterTarget;
  const double liveGridTarget = livePillCenter - liveTrayH * 0.5;
  const double trayRawDesired =
      CompositionOffsetYInRoot(gridElement, rootElement) - repeaterOwnNow + liveRepeaterTarget;
  const double liveHostTarget = -trayRawDesired;
  if (!std::isfinite(liveRepeaterTarget) || !std::isfinite(liveWidgetTarget) ||
      !std::isfinite(liveGridTarget) || !std::isfinite(liveHostTarget)) {
    return;
  }
  state.vAlignTargetRepeaterY = liveRepeaterTarget;
  state.vAlignTargetWidgetY = liveWidgetTarget;
  state.vAlignTargetTrayGridY = liveGridTarget;
  state.vAlignTargetTrayHostY = liveHostTarget;

  const double gridYNow = static_cast<double>(TrayRenderShiftY(gridElement));
  const double hostYNow = static_cast<double>(hostElement.Translation().y);
  const bool widgetBad = std::abs(widgetOwnNow - liveWidgetTarget) > 0.5;
  const bool repeaterBad = std::abs(repeaterOwnNow - liveRepeaterTarget) > 0.5;
  const bool gridBad = std::abs(gridYNow - liveGridTarget) > 0.5;
  const bool hostBad = std::abs(hostYNow - liveHostTarget) > 0.5;
  if (!widgetBad && !repeaterBad && !gridBad && !hostBad) return;

  if (widgetBad) {
    const auto cur = panelVisual.Offset();
    panelVisual.StopAnimation(L"Offset");
    panelVisual.Offset({cur.x, static_cast<float>(liveWidgetTarget), cur.z});
  }
  if (repeaterBad) {
    const auto cur = repeaterVisual.Offset();
    repeaterVisual.StopAnimation(L"Offset");
    repeaterVisual.Offset({cur.x, static_cast<float>(liveRepeaterTarget), cur.z});
  }
  if (gridBad) {
    if (auto tr = gridElement.RenderTransform().try_as<Media::TranslateTransform>()) {
      tr.Y(static_cast<float>(liveGridTarget));
    } else {
      ApplyTrayRenderShift(gridElement, TrayRenderShiftX(gridElement),
                           static_cast<float>(liveGridTarget));
    }
  }
  if (hostBad) {
    auto val = hostElement.Translation();
    val.y = static_cast<float>(liveHostTarget);
    hostElement.Translation(val);
  }
  if (g_layoutTraceEnabled) {
    wchar_t line[512];
    swprintf_s(line,
               L"v-align-reassert: source=%s seg=%d before=[widget=%.2f repeater=%.2f "
               L"gridRTY=%.2f hostTY=%.2f] targets=[%.2f,%.2f,%.2f,%.2f] wrote=%d%d%d%d",
               source, state.rigSegId, widgetOwnNow, repeaterOwnNow, gridYNow, hostYNow,
               liveWidgetTarget, liveRepeaterTarget, liveGridTarget, liveHostTarget,
               widgetBad ? 1 : 0, repeaterBad ? 1 : 0, gridBad ? 1 : 0, hostBad ? 1 : 0);
    AppendTextTrace(line);
  }
}

void OnRootLayoutUpdated(winrt::Windows::Foundation::IInspectable const&,
                         winrt::Windows::Foundation::IInspectable const&) {
  if (g_layoutTraceEnabled) LogLayoutProbe(1);
  for (auto& entry : g_taskbarStates) {
    ReassertVerticalCarriers(entry.second, L"layout");
    ReassertHorizontalCarriersOnLayoutPass(entry.second, entry.first, L"layout");
  }
}

void EnsureLayoutProbe(FrameworkElement const& root, FrameworkElement const& startButton) {
  if (!root || !startButton) return;
  g_probeRoot = winrt::make_weak(root);
  g_probeStart = winrt::make_weak(startButton);
  if (!g_layoutUpdatedAttached) {
    g_layoutUpdatedToken = root.LayoutUpdated({&OnRootLayoutUpdated});
    g_layoutUpdatedAttached = true;
  }
}

void DetachLayoutProbe() {
  if (g_layoutUpdatedAttached) {
    try {
      if (auto root = g_probeRoot.get(); root && g_layoutUpdatedToken) {
        root.LayoutUpdated(g_layoutUpdatedToken);
      }
      AppendTextTrace(L"unload-clean: root.LayoutUpdated unsubscribed");
    } catch (...) {
    }
    g_layoutUpdatedToken = {};
    g_layoutUpdatedAttached = false;
  }
  g_probeRoot = {};
  g_probeStart = {};
}

// ---------------------------------------------------------------------------
// Headless XAML dump (used by tools/xaml_tree.py via %TEMP%\windock-dump-tree)
// ---------------------------------------------------------------------------
void DumpXamlSubtree(DependencyObject const& node, int depth, int maxDepth, std::wstring& sink) {
  if (!node || depth > maxDepth) return;
  const int childCount = Media::VisualTreeHelper::GetChildrenCount(node);
  if (auto element = node.try_as<FrameworkElement>()) {
    const auto offset = element.ActualOffset();
    const auto width = element.Width();
    const auto height = element.Height();
    const auto margin = element.Margin();
    Thickness padding{-1.0, -1.0, -1.0, -1.0};
    if (auto ctrl = element.try_as<Controls::Control>()) padding = ctrl.Padding();
    const auto translation = element.Translation();
    float vx = 0.0f, vy = 0.0f;
    if (auto vis =
            winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::GetElementVisual(element)) {
      vx = vis.Offset().x;
      vy = vis.Offset().y;
    }
    wchar_t line[1024];
    swprintf_s(line,
               L"xaml: %d|%s|%s|x=%.2f|y=%.2f|w=%.2f|h=%.2f|setw=%.2f|seth=%.2f|"
               L"margin=%.2f,%.2f,%.2f,%.2f|padding=%.2f,%.2f,%.2f,%.2f|children=%d|"
               L"translation=%.2f,%.2f|visual=%.2f,%.2f\r\n",
               depth, winrt::get_class_name(node).c_str(), element.Name().c_str(), offset.x,
               offset.y, element.ActualWidth(), element.ActualHeight(),
               std::isnan(width) ? -1.0f : width, std::isnan(height) ? -1.0f : height, margin.Left,
               margin.Top, margin.Right, margin.Bottom, padding.Left, padding.Top, padding.Right,
               padding.Bottom, childCount, translation.x, translation.y, vx, vy);
    sink += line;
  } else {
    wchar_t line[512];
    swprintf_s(line, L"xaml: %d|%s||children=%d\r\n", depth, winrt::get_class_name(node).c_str(),
               childCount);
    sink += line;
  }
  for (int i = 0; i < childCount; ++i) {
    DumpXamlSubtree(Media::VisualTreeHelper::GetChild(node, i), depth + 1, maxDepth, sink);
  }
}

void DumpXamlTreeIfRequested(FrameworkElement const& root, std::wstring const& header) {
  if (!root) return;
  static const std::wstring markerPath = TempPathFor(L"windock-dump-tree");
  if (GetFileAttributesW(markerPath.c_str()) == INVALID_FILE_ATTRIBUTES) return;
  DeleteFileW(markerPath.c_str());

  std::wstring sink = header;
  sink += L"xaml-dump: begin\r\n";
  try {
    DumpXamlSubtree(root, 0, 40, sink);
  } catch (...) {
  }
  sink += L"xaml-dump: end\r\n";

  HANDLE file = CreateFileW(TempPathFor(L"windock-xaml-dump.txt").c_str(), GENERIC_WRITE, 0,
                            nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
  if (file == INVALID_HANDLE_VALUE) return;
  const int bytes = WideCharToMultiByte(CP_UTF8, 0, sink.c_str(), static_cast<int>(sink.size()),
                                        nullptr, 0, nullptr, nullptr);
  if (bytes > 0) {
    std::string utf8(static_cast<size_t>(bytes), '\0');
    WideCharToMultiByte(CP_UTF8, 0, sink.c_str(), static_cast<int>(sink.size()), utf8.data(), bytes,
                        nullptr, nullptr);
    DWORD written = 0;
    WriteFile(file, utf8.data(), static_cast<DWORD>(utf8.size()), &written, nullptr);
  }
  CloseHandle(file);
}

// ---------------------------------------------------------------------------
// Modular ApplyStyle helpers
// ---------------------------------------------------------------------------
struct TaskbarTreeElements {
  FrameworkElement taskFrame{nullptr};
  FrameworkElement rootGrid{nullptr};
  FrameworkElement repeater{nullptr};
  FrameworkElement trayFrame{nullptr};
  FrameworkElement trayHost{nullptr};
  FrameworkElement trayGrid{nullptr};
  FrameworkElement showDesktop{nullptr};
  FrameworkElement taskbarBg{nullptr};
  FrameworkElement bgFillParent{nullptr};
  FrameworkElement bgFillChild{nullptr};
  FrameworkElement notifyStack{nullptr};
  bool trayInRepeater{false};
};

bool ResolveTaskbarElements(FrameworkElement const& root, TaskbarTreeElements& out) {
  out.taskFrame = FindChildByClassName(root, L"Taskbar.TaskbarFrame");
  if (!out.taskFrame && winrt::get_class_name(root) == L"Taskbar.TaskbarFrame") {
    out.taskFrame = root;
  }
  if (!out.taskFrame) {
    AppendTextTrace(L"bail: no TaskbarFrame");
    return false;
  }
  out.rootGrid = FindChildByName(out.taskFrame, L"RootGrid");
  out.repeater = out.rootGrid ? FindChildByName(out.rootGrid, L"TaskbarFrameRepeater") : nullptr;
  if (!out.rootGrid || !out.repeater) {
    AppendTextTrace(L"bail: no RootGrid/repeater");
    return false;
  }
  out.trayFrame = FindChildByClassName(root, L"SystemTray.SystemTrayFrame");
  if (!out.trayFrame && !g_unloading) {
    out.trayFrame = FindDescendantByClassName(root, L"SystemTray.SystemTrayFrame");
  }
  if (!out.trayFrame) {
    AppendTextTrace(L"bail: no trayFrame");
    return false;
  }
  out.trayInRepeater = !g_unloading && IsDescendantOf(out.trayFrame, out.repeater);
  if (out.trayInRepeater) {
    for (FrameworkElement node = out.trayFrame; node;) {
      auto parent = Media::VisualTreeHelper::GetParent(node).try_as<FrameworkElement>();
      if (!parent) break;
      if (parent == out.repeater) {
        out.trayHost = node;
        break;
      }
      node = parent;
    }
  }
  out.trayGrid = FindChildByName(out.trayFrame, L"SystemTrayFrameGrid");
  out.showDesktop = out.trayGrid ? FindChildByName(out.trayGrid, L"ShowDesktopStack") : nullptr;
  out.taskbarBg = FindChildByClassName(out.rootGrid, L"Taskbar.TaskbarBackground");
  out.bgFillParent =
      out.taskbarBg ? FindChildByClassName(out.taskbarBg, L"Windows.UI.Xaml.Controls.Grid") : nullptr;
  out.bgFillChild = out.bgFillParent ? FindChildByName(out.bgFillParent, L"BackgroundFill") : nullptr;
  auto notifyIcons =
      out.trayGrid ? FindChildByName(out.trayGrid, L"NotificationAreaIcons") : nullptr;
  auto presenter =
      notifyIcons ? FindChildByClassName(notifyIcons, L"Windows.UI.Xaml.Controls.ItemsPresenter")
                  : nullptr;
  out.notifyStack =
      presenter ? FindChildByClassName(presenter, L"Windows.UI.Xaml.Controls.StackPanel") : nullptr;
  return out.trayGrid && out.showDesktop && out.taskbarBg && out.bgFillParent && out.bgFillChild &&
         out.notifyStack;
}

struct VerticalTargets {
  bool valid{false};
  double rootTopDip{0.0};
  double dpiScale{1.0};
  double desiredRepeaterY{0.0};
  double desiredWidgetY{0.0};
  double desiredTrayGridY{0.0};
  double desiredTrayHostY{0.0};
};

VerticalTargets ComputeVerticalTargets(TaskbarState const& state,
                                       FrameworkElement const& root,
                                       TaskbarTreeElements const& el,
                                       FrameworkElement const& startButton,
                                       FrameworkElement const& widgetMainView,
                                       bool widgetPresent, double rootWidth,
                                       winrt::Windows::UI::Composition::Visual const& repeaterVis) {
  VerticalTargets vt;
  HWND taskbarWnd = state.hitRgnHwnd ? state.hitRgnHwnd : FindCurrentProcessTaskbarWnd();
  RECT taskbarRect{};
  if (!taskbarWnd || !GetWindowRect(taskbarWnd, &taskbarRect) ||
      taskbarRect.right <= taskbarRect.left || rootWidth <= 0.0) {
    return vt;
  }
  const double scale = static_cast<double>(taskbarRect.right - taskbarRect.left) / rootWidth;
  if (!(scale > 0.01) || !el.bgFillChild || !el.trayGrid || !startButton || !widgetPresent ||
      !widgetMainView) {
    return vt;
  }
  const double targetH = !g_settings.userDefinedFullWidthTaskbarBackground
                             ? static_cast<double>(g_settings.userDefinedTaskbarHeight)
                             : static_cast<double>(root.ActualHeight());
  const double clipFallback =
      targetH + (g_settings.userDefinedFlatTaskbarBottomCorners
                     ? targetH - static_cast<double>(g_settings.userDefinedTaskbarCornerRadius)
                     : 0.0);
  const double measuredPillH =
      state.pillShapeVisual ? static_cast<double>(state.pillShapeVisual.Size().y) : 0.0;
  const double pillH = measuredPillH > 0.5 ? measuredPillH : clipFallback;
  const double pillLocalTop =
      CompositionOffsetYInRoot(el.bgFillChild, root) +
      (state.pillShapeVisual ? static_cast<double>(state.pillShapeVisual.Offset().y) : 0.0) +
      (state.pillGeometry ? static_cast<double>(state.pillGeometry.Offset().y) : 0.0);
  const double pillCenterGeo = pillLocalTop + pillH * 0.5;
  vt.rootTopDip = static_cast<double>(taskbarRect.top) / scale;
  vt.dpiScale = scale;

  PublishDockGapReservation(taskbarWnd, scale, vt.rootTopDip + pillLocalTop,
                            vt.rootTopDip + pillLocalTop + pillH);

  const double clusterH = static_cast<double>(startButton.ActualHeight());
  const double widgetH = static_cast<double>(widgetMainView.ActualHeight());
  const double trayH = static_cast<double>(el.trayGrid.ActualHeight());
  if (clusterH <= 0.5 || widgetH <= 0.5 || trayH <= 0.5) return vt;

  const double repeaterOwnY = repeaterVis ? static_cast<double>(repeaterVis.Offset().y) : 0.0;
  auto panelVis =
      winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::GetElementVisual(widgetMainView);
  const double widgetOwnY = panelVis ? static_cast<double>(panelVis.Offset().y) : 0.0;

  const double clusterOther = CompositionOffsetYInRoot(startButton, root) - repeaterOwnY;
  vt.desiredRepeaterY = pillCenterGeo - clusterH * 0.5 - clusterOther;
  const double widgetOther =
      CompositionOffsetYInRoot(widgetMainView, root) - widgetOwnY - repeaterOwnY;
  vt.desiredWidgetY = pillCenterGeo - widgetH * 0.5 - widgetOther - vt.desiredRepeaterY;
  vt.desiredTrayGridY = pillCenterGeo - trayH * 0.5;
  const double trayRawDesired =
      CompositionOffsetYInRoot(el.trayGrid, root) - repeaterOwnY + vt.desiredRepeaterY;
  vt.desiredTrayHostY = -trayRawDesired;
  vt.valid = std::isfinite(vt.desiredRepeaterY) && std::isfinite(vt.desiredWidgetY) &&
             std::isfinite(vt.desiredTrayGridY) && std::isfinite(vt.desiredTrayHostY);
  return vt;
}

void EmitVAlignGate(TaskbarState const& state, VerticalTargets const& vt,
                    FrameworkElement const& root, TaskbarTreeElements const& el,
                    FrameworkElement const& startButton, FrameworkElement const& widgetMainView,
                    bool widgetPresent,
                    winrt::Windows::UI::Composition::Visual const& repeaterVis) {
  if (g_unloading || !utils::logging_enabled()) return;
  auto pinch = [](double v) { return std::isfinite(v) ? v : 0.0; };
  const bool have = vt.valid && state.pillShapeVisual && el.bgFillChild && widgetPresent &&
                    widgetMainView && startButton && el.trayGrid && root;
  double wY = std::numeric_limits<double>::quiet_NaN();
  double cY = std::numeric_limits<double>::quiet_NaN();
  double tY = std::numeric_limits<double>::quiet_NaN();
  double pY = std::numeric_limits<double>::quiet_NaN();
  double wOff = 0.0, rOff = 0.0, gRTY = 0.0, hTY = 0.0;
  if (have) {
    auto pv =
        winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::GetElementVisual(widgetMainView);
    const double pillH = static_cast<double>(state.pillShapeVisual.Size().y);
    const double pillTop =
        CompositionOffsetYInRoot(el.bgFillChild, root) +
        static_cast<double>(state.pillShapeVisual.Offset().y) +
        (state.pillGeometry ? static_cast<double>(state.pillGeometry.Offset().y) : 0.0);
    pY = vt.rootTopDip + pillTop + (pillH - 1.0 / vt.dpiScale) * 0.5;
    wY = vt.rootTopDip + CompositionOffsetYInRoot(widgetMainView, root) +
         static_cast<double>(widgetMainView.ActualHeight()) * 0.5;
    cY = vt.rootTopDip + CompositionOffsetYInRoot(startButton, root) +
         static_cast<double>(startButton.ActualHeight()) * 0.5;
    hTY = el.trayHost ? static_cast<double>(el.trayHost.Translation().y) : 0.0;
    gRTY = static_cast<double>(TrayRenderShiftY(el.trayGrid));
    tY = vt.rootTopDip + CompositionOffsetYInRoot(el.trayGrid, root) + hTY + gRTY +
         static_cast<double>(el.trayGrid.ActualHeight()) * 0.5;
    wOff = pv ? static_cast<double>(pv.Offset().y) : 0.0;
    rOff = repeaterVis ? static_cast<double>(repeaterVis.Offset().y) : 0.0;
  }
  const double dW = std::abs(wY - pY);
  const double dC = std::abs(cY - pY);
  const double dT = std::abs(tY - pY);
  const double dX = std::max({wY, cY, tY}) - std::min({wY, cY, tY});
  const bool vOk = have && std::isfinite(dW) && std::isfinite(dC) && std::isfinite(dT) &&
                   std::isfinite(dX) && dW <= 1.0 && dC <= 1.0 && dT <= 1.0 && dX <= 1.0;
  const bool vUnproven =
      state.rigSegId == 1 && state.rigStartMs > 0 && (NowMs() - state.rigStartMs) < 300;
  const bool vPass = vOk && !vUnproven;
  wchar_t vrow[512];
  swprintf_s(vrow,
             L"v-align: widget=%.2f cluster=%.2f tray=%.2f pill=%.2f dW=%.2f dC=%.2f dT=%.2f "
             L"dX=%.2f result=%s",
             pinch(wY), pinch(cY), pinch(tY), pinch(pY), pinch(dW), pinch(dC), pinch(dT), pinch(dX),
             vPass ? L"OK" : L"FAIL");
  if (!vPass) {
    wchar_t tail[256];
    swprintf_s(tail,
               L" carriers: widgetOffsetY=%.2f repeaterOffsetY=%.2f trayGridRTY=%.2f "
               L"trayHostTY=%.2f reason=%s",
               wOff, rOff, gRTY, hTY,
               have && vOk ? L"startup-pre-present" : L"measured-over-limit");
    wcscat_s(vrow, tail);
  }
  AppendTextTrace(vrow);
}

void ApplyBackgroundAndPillGeometry(TaskbarState& state, TaskbarTreeElements const& el,
                                    float targetWidthRect, float clipHeight, float pillScreenLeft,
                                    float newClusterT) {
  auto hideStroke = [](FrameworkElement const& stroke) {
    if (!stroke) return;
    auto weakStroke = winrt::make_weak(stroke);
    SetOnce<double>(UndoKey(winrt::get_abi(stroke), L"Opacity"), g_unloading ? 1.0 : 0.0,
                    [stroke] { return stroke.Opacity(); },
                    [weakStroke](double v) {
                      if (auto s = weakStroke.get()) s.Opacity(v);
                    });
  };
  hideStroke(FindChildByName(el.bgFillParent, L"BackgroundStroke"));
  hideStroke(FindChildByName(el.rootGrid, L"ScreenEdgeStroke"));

  if (g_settings.userDefinedCustomizeTaskbarBackground) {
    void* bgAbi = winrt::get_abi(el.bgFillChild);
    if (state.styledElementGen[bgAbi] != g_settings.settingsGeneration) {
      if (auto fillRect = el.bgFillChild.try_as<winrt::Windows::UI::Xaml::Shapes::Rectangle>()) {
        const std::wstring brushKey = UndoKey(bgAbi, L"FillBrush");
        if (g_undoKeys.insert(brushKey).second) {
          auto origBrush = fillRect.Fill();
          auto weakBg = winrt::make_weak(el.bgFillChild);
          g_undoLog.emplace_back(brushKey, [weakBg, origBrush] {
            if (auto bg = weakBg.get()) {
              if (auto r = bg.try_as<winrt::Windows::UI::Xaml::Shapes::Rectangle>()) {
                r.Fill(origBrush);
              }
            }
          });
        }
      }
      const std::wstring lum =
          std::to_wstring(g_settings.userDefinedTaskbarBackgroundLuminosity / 100.0f);
      const std::wstring op =
          std::to_wstring(g_settings.userDefinedTaskbarBackgroundOpacity / 100.0f);
      const std::wstring tint =
          std::to_wstring(g_settings.userDefinedTaskbarBackgroundTint / 100.0f);
      SetElementPropertyFromString(
          el.bgFillChild, L"Windows.UI.Xaml.Shapes.Rectangle", L"Fill",
          L"<AcrylicBrush TintColor=\"{ThemeResource CardStrokeColorDefaultSolid}\" "
          L"FallbackColor=\"{ThemeResource CardStrokeColorDefaultSolid}\" TintOpacity=\"" +
              tint + L"\" TintLuminosityOpacity=\"" + lum + L"\" Opacity=\"" + op + L"\"/>",
          true);
      state.styledElementGen[bgAbi] = g_settings.settingsGeneration;
    }
  }

  auto bgVis =
      winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::GetElementVisual(el.bgFillChild);
  auto comp = bgVis ? bgVis.Compositor() : nullptr;
  if (!bgVis || !comp) return;

  if (!g_unloading) {
    const float cr = g_settings.userDefinedTaskbarCornerRadius;
    const float bt = static_cast<float>(g_settings.userDefinedTaskbarBorderThickness);
    winrt::Windows::UI::Color borderColor{g_settings.userDefinedTaskbarBorderOpacity,
                                          static_cast<BYTE>(g_settings.borderColorR),
                                          static_cast<BYTE>(g_settings.borderColorG),
                                          static_cast<BYTE>(g_settings.borderColorB)};
    if (!state.pillShapeVisual || state.pillCornerRadius != cr || state.pillBorderThickness != bt) {
      state.pillGeometry = comp.CreateRoundedRectangleGeometry();
      state.pillGeometry.CornerRadius({cr, cr});
      state.pillBorderGeometry = comp.CreateRoundedRectangleGeometry();
      state.pillBorderGeometry.CornerRadius({cr - bt * 0.5f, cr - bt * 0.5f});
      state.pillBorderGeometry.Offset({bt * 0.5f, bt * 0.5f});
      state.pillShapeVisual = comp.CreateShapeVisual();
      auto borderShape = comp.CreateSpriteShape(state.pillBorderGeometry);
      borderShape.StrokeBrush(comp.CreateColorBrush(borderColor));
      borderShape.StrokeThickness(bt);
      borderShape.FillBrush(nullptr);
      state.pillShapeVisual.Shapes().Append(borderShape);
      state.pillCornerRadius = cr;
      state.pillBorderThickness = bt;

      const std::wstring childKey = UndoKey(winrt::get_abi(el.bgFillChild), L"childVisual");
      if (g_undoKeys.insert(childKey).second) {
        auto origChild =
            winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::GetElementChildVisual(
                el.bgFillChild);
        auto weakBg = winrt::make_weak(el.bgFillChild);
        g_undoLog.emplace_back(childKey, [weakBg, origChild] {
          if (auto bg = weakBg.get()) {
            AppendTextTrace(L"undo-restore-detail: backgroundFill childVisual -> original object");
            winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::SetElementChildVisual(
                bg, origChild);
          }
        });
      }
      winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::SetElementChildVisual(
          el.bgFillChild, state.pillShapeVisual);
    }
    const std::wstring clipKey = UndoKey(winrt::get_abi(bgVis), L"clip");
    if (g_undoKeys.insert(clipKey).second) {
      auto origClip = bgVis.Clip();
      auto weakBg = winrt::make_weak(el.bgFillChild);
      g_undoLog.emplace_back(clipKey, [weakBg, origClip] {
        if (auto bg = weakBg.get()) {
          if (auto v = winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::GetElementVisual(
                  bg)) {
            AppendTextTrace(L"undo-restore-detail: backgroundFillVisual Clip -> original clip object");
            v.Clip(origClip);
          }
        }
      });
    }
    bgVis.Clip(comp.CreateGeometricClip(state.pillGeometry));

    if (!g_settings.userDefinedFullWidthTaskbarBackground) {
      if (state.pillGeometry.Size().x <= 0.5f) {
        double placeLeft = static_cast<double>(pillScreenLeft);
        double placeWidth = static_cast<double>(targetWidthRect);
        if (state.rigSegId > 0) {
          const RigSample cur = EvalRig(state, NowMs());
          placeLeft = cur.left;
          placeWidth = cur.width;
        }
        const double placeLocal = placeLeft - static_cast<double>(newClusterT);
        state.pillGeometry.Offset({static_cast<float>(placeLocal), 0.0f});
        state.pillGeometry.Size({static_cast<float>(placeWidth), clipHeight});
        state.pillBorderGeometry.Size({static_cast<float>(placeWidth - bt), clipHeight - bt});
        state.pillShapeVisual.Offset({static_cast<float>(placeLocal), 0.0f, 0.0f});
        state.pillShapeVisual.Size({static_cast<float>(placeWidth), clipHeight});
        if (g_layoutTraceEnabled) {
          wchar_t row[256];
          swprintf_s(row,
                     L"pillwrite: src=seed seg=%d rigActive=%d off=%.2f size=%.2f pl=%.2f "
                     L"pw=%.2f wall=%lld",
                     state.rigSegId, state.rigActive ? 1 : 0, placeLocal, placeWidth, placeLeft,
                     placeWidth, static_cast<long long>(WallClockMs()));
          AppendTextTrace(row);
        }
      }
    } else {
      state.pillGeometry.StopAnimation(L"Offset");
      state.pillShapeVisual.StopAnimation(L"Offset");
      state.pillGeometry.Offset({0.0f, 0.0f});
      state.pillShapeVisual.Offset({0.0f, 0.0f, 0.0f});
      state.pillGeometry.Size({targetWidthRect, clipHeight});
      state.pillShapeVisual.Size({targetWidthRect, clipHeight});
    }
  } else {
    bgVis.Clip(nullptr);
    auto weakBg = winrt::make_weak(el.bgFillChild);
    RunOnce(
        L"background.childVisual",
        [elBg = el.bgFillChild, comp] {
          winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::SetElementChildVisual(
              elBg, comp.CreateShapeVisual());
        },
        [weakBg] {
          if (auto bg = weakBg.get()) {
            winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::SetElementChildVisual(
                bg, nullptr);
          }
        });
  }
}

// ---------------------------------------------------------------------------
// Main ApplyStyle entry point
// ---------------------------------------------------------------------------
bool ApplyStyle(FrameworkElement const& xamlRootContent, std::wstring monitorName, bool fast) {
  if (g_unloading || g_backgroundWorkersTerminal.load() || !xamlRootContent) return false;
  const int64_t tPerfStartUs = NowQpcUs();
  g_layoutTraceEnabled = LayoutTraceMarker();

  auto& state = g_taskbarStates[monitorName];
  g_scheduled_low_priority_update = false;

  const auto now = std::chrono::steady_clock::now();
  const bool forcedByDiagnostic = g_forceTraceApply.exchange(false);
  const bool forced =
      fast || g_invalidateDimensions || g_forceApplyOnce.exchange(false) || forcedByDiagnostic;
  if (!fast && !forced && !g_unloading &&
      now - state.lastApplyStyleTime < std::chrono::milliseconds(200)) {
    const auto rem = std::chrono::duration_cast<std::chrono::milliseconds>(
                         std::chrono::milliseconds(200) - (now - state.lastApplyStyleTime))
                         .count();
    g_forceApplyOnce = true;
    ApplySettingsDebounced(static_cast<int>(rem) + 10);
    return true;
  }
  if (!fast) state.lastApplyStyleTime = now;

  TaskbarTreeElements el;
  if (!ResolveTaskbarElements(xamlRootContent, el)) return false;

  const double rootWidth = static_cast<double>(xamlRootContent.ActualWidth());
  state.lastRootWidth = static_cast<float>(rootWidth);
  if (!g_unloading && rootWidth < 100.0) return false;

  const bool widgetsEnabled = IsTaskbarWidgetsEnabled();
  const RepeaterScanResult scan = ScanAndStyleRepeaterChildren(
      el.repeater, state, el.trayFrame, el.trayInRepeater, widgetsEnabled, !fast);

  FrameworkElement widgetElement = scan.widgetElement;
  FrameworkElement widgetMainView =
      widgetElement ? FindChildByName(widgetElement, L"ExperienceToggleButtonRootPanel") : nullptr;
  if (widgetElement && !widgetMainView) widgetMainView = widgetElement;
  const bool widgetPresent = widgetsEnabled && widgetMainView != nullptr;
  if (widgetPresent && widgetMainView.ActualWidth() <= 0) return false;
  FrameworkElement widgetInnerChild =
      widgetPresent ? FindChildByClassName(widgetElement, L"Taskbar.TaskListButtonPanel") : nullptr;
  const double widgetVisibleW = widgetInnerChild ? static_cast<double>(widgetInnerChild.ActualWidth()) : 0.0;
  if (widgetInnerChild && (widgetVisibleW <= 0.0 || widgetInnerChild.ActualHeight() <= 0.0)) {
    return false;
  }

  double clusterWidthDbl = scan.clusterWidth;
  if (!g_unloading && state.lastMeasuredClusterWidth > 10.0 &&
      clusterWidthDbl + 0.5 < state.lastMeasuredClusterWidth &&
      HasActiveExitDrop(state, NowMs())) {
    // Hold dock width during the 150 ms downward exit drop so the closing icon drops straight
    // down in place without neighboring icons sliding into it or the tray clipping its edge
    // (matches native Windows 11 two-phase close choreography).
    clusterWidthDbl = state.lastMeasuredClusterWidth;
  }
  if (state.lastMeasuredClusterWidth > 10.0 &&
      std::abs(clusterWidthDbl - state.lastMeasuredClusterWidth) < kDockSizeHoldDip) {
    clusterWidthDbl = state.lastMeasuredClusterWidth;
  }
  state.lastMeasuredClusterWidth = clusterWidthDbl;

  if (!g_unloading && clusterWidthDbl <= 0.0) {
    const int attempt = g_layoutRetryBudget.fetch_add(1) + 1;
    if (attempt <= kLayoutRetryLimit) ApplySettingsDebounced(250);
    return false;
  }
  g_layoutRetryBudget = 0;

  const unsigned int childrenWidthTaskbar = static_cast<unsigned int>(clusterWidthDbl);
  if (!g_unloading && (scan.childrenCount < 1 || childrenWidthTaskbar <= 10)) return false;

  el.trayFrame.Clip(nullptr);
  EnsureTrayFrameCentered(el.trayFrame);
  EnsureTraySizeHandlers(el.trayFrame, el.trayGrid);
  if (el.trayFrame.GetValue(FrameworkElement::HorizontalAlignmentProperty())
          .as<winrt::Windows::Foundation::IReference<HorizontalAlignment>>()
          .Value() == HorizontalAlignment::Center) {
    el.trayFrame.SetValue(FrameworkElement::HorizontalAlignmentProperty(),
                          winrt::box_value(HorizontalAlignment::Right));
  }

  int childrenCountTray = 0;
  double trayWidthDbl = MeasureAndStyleTrayGrid(el.trayGrid, childrenCountTray, state, !fast);
  if (!g_unloading) {
    trayWidthDbl = std::max(trayWidthDbl, static_cast<double>(el.trayFrame.ActualWidth()));
  }
  if (!g_unloading && (trayWidthDbl <= 0.0 || childrenCountTray <= 0)) return false;

  DockInputs inputs;
  inputs.rootWidth = rootWidth;
  inputs.clusterWidth = clusterWidthDbl;
  inputs.trayContentWidth = trayWidthDbl;
  if (widgetElement && el.repeater) {
    inputs.widgetInCluster = Media::VisualTreeHelper::GetParent(widgetElement) == el.repeater;
  }
  inputs.widgetLayoutWidth = widgetVisibleW;
  inputs.widgetVisualWidth = widgetVisibleW;
  inputs.widgetDefaultStart =
      (widgetElement ? static_cast<double>(widgetElement.ActualOffset().x) : 0.0) +
      (widgetInnerChild ? static_cast<double>(widgetInnerChild.ActualOffset().x) : 0.0);
  inputs.clusterDefaultStart = scan.clusterDefaultStart;
  inputs.showDesktopWidth =
      g_settings.userDefinedIgnoreShowDesktopButton ? static_cast<double>(el.showDesktop.ActualWidth()) : 0.0;
  inputs.widgetPresent = widgetPresent;
  inputs.widgetLeftmost = g_settings.userDefinedWidgetLeftmost;
  inputs.trayInRepeater = el.trayInRepeater;
  inputs.startButtonSection = scan.startButtonSection;
  inputs.startButtonWidth = scan.startButtonWidth;
  inputs.startButtonDefaultStart = scan.startButtonStart;
  inputs.padding = g_settings.userDefinedTaskbarBackgroundHorizontalPadding;
  inputs.trayGap = g_settings.userDefinedTrayTaskGap;

  // Diagnostic ink insets only when trace marker is active (zero work on hot path).
  if (g_layoutTraceEnabled) {
    if (widgetMainView) {
      const double panelW = static_cast<double>(widgetMainView.ActualWidth());
      FrameworkElement content = FindChildByName(widgetMainView, L"WholeItemsPanel");
      if (!content) content = FindChildByName(widgetMainView, L"AugmentedEntryPointContentGrid");
      double wInk = content ? LayoutLeftOf(content, widgetMainView)
                            : MeasureInkExtent(widgetMainView).left;
      if (std::isfinite(wInk) && wInk > 0.0) {
        inputs.widgetInkInset = std::clamp(wInk, 0.0, panelW > 0.0 ? panelW : wInk);
      }
    }
    const double tW = static_cast<double>(el.trayFrame.ActualWidth());
    const InkExtent tInk = MeasureInkExtent(el.trayFrame);
    if (std::isfinite(tInk.right) && tInk.right > 0.0 && tW > tInk.right) {
      inputs.trayInkInset = std::clamp(tW - tInk.right, 0.0, tW);
    }
  }

  if (!g_unloading && (inputs.rootWidth < 100.0 || inputs.clusterWidth <= 10.0 ||
                       inputs.trayContentWidth <= 0.0 || inputs.padding < 0 ||
                       (inputs.widgetPresent && inputs.widgetLayoutWidth <= 0.0))) {
    return false;
  }

  const DockLayout layout = ComputeDockLayout(inputs);
  if (!g_unloading && !g_settings.userDefinedFullWidthTaskbarBackground &&
      state.lastTargetWidth > 0.0f &&
      std::abs(layout.dockWidth - static_cast<double>(state.lastTargetWidth)) >
          static_cast<double>(state.lastTargetWidth) * kUnstableJumpRatio) {
    if (state.pendingDockWidth <= 0.0 || std::abs(layout.dockWidth - state.pendingDockWidth) > 0.5) {
      state.pendingDockWidth = layout.dockWidth;
      state.pendingDockSince = now;
    }
    if (std::chrono::duration_cast<std::chrono::milliseconds>(now - state.pendingDockSince).count() <
        kUnstableSettleMs) {
      ApplySettingsDebounced(200);
      return false;
    }
    state.pendingDockWidth = 0.0;
  }

  const double offsetTaskbar = DockSectionOffset(layout, DockSection::Taskbar);
  const double offsetTray = DockSectionOffset(layout, DockSection::Tray);
  const double offsetWidget = DockSectionOffset(layout, DockSection::Widget);
  const double offsetStartButton = DockSectionOffset(layout, DockSection::StartButton);

  const int dockRightEdge =
      static_cast<int>((inputs.rootWidth - layout.dockWidth) * 0.5 + layout.dockWidth);
  g_dockRightEdgeForFlyout = dockRightEdge;
  PublishDockRightEdge(dockRightEdge);
  if constexpr (kEnableFlyoutAlignment) {
    StartDockEdgePipeServer();
    StartFlyoutWorker();
  }
  if (!g_unloading) {
    if (g_notificationCenterWnd && IsWindowVisible(g_notificationCenterWnd)) {
      SyncNotificationCenterWindowPosition(false);
    }
    if (g_controlCenterWnd && IsWindowVisible(g_controlCenterWnd)) {
      SyncControlCenterWindowPosition(false);
    }
  }

  g_taskbarClusterDeltaX = offsetTaskbar;
  g_taskbarClusterDeltaValid = true;

  const bool widgetLeftmost = layout.widgetLeftmost;
  const bool widgetSwappedSides =
      state.lastAppliedWidgetLeftmost >= 0 &&
      state.lastAppliedWidgetLeftmost != (widgetLeftmost ? 1 : 0);
  state.lastAppliedWidgetLeftmost = widgetLeftmost ? 1 : 0;

  const unsigned int trayFrameWidth = static_cast<unsigned int>(layout.trayWidth);
  if (!g_unloading && trayFrameWidth <= 1) return false;

  auto trayGridVis =
      winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::GetElementVisual(el.trayGrid);
  auto repeaterVis =
      winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::GetElementVisual(el.repeater);
  if (!trayGridVis || !repeaterVis) return false;

  RememberUiDispatcherQueue();
  state.hitRgnHwnd = FindTaskbarWndForMonitor(monitorName);

  const double nextWidth = g_settings.userDefinedFullWidthTaskbarBackground ? rootWidth : layout.dockWidth;
  const double nextLeft = (rootWidth - nextWidth) * 0.5;
  const RigSample nextSample{nextLeft,
                             nextWidth,
                             layout.padding,
                             inputs.widgetPresent ? inputs.widgetLayoutWidth : 0.0,
                             inputs.widgetPresent ? static_cast<double>(inputs.trayGap) : 0.0,
                             inputs.clusterWidth,
                             static_cast<double>(inputs.trayGap),
                             inputs.trayContentWidth,
                             widgetLeftmost,
                             inputs.widgetPresent};
  const RigSections nextSec = ComputeRigSections(nextSample);

  const bool modelUnchanged =
      state.rigSegId > 0 && state.rigToWidgetLeftmost == widgetLeftmost &&
      state.rigToWidgetPresent == inputs.widgetPresent &&
      std::abs(state.rigToLeft - nextLeft) <= 0.5 &&
      std::abs(state.rigToWidth - nextWidth) <= 0.5 &&
      std::abs(state.rigToPadding - layout.padding) <= 0.5 &&
      std::abs(state.rigToWidgetWidth - nextSample.widgetWidth) <= 0.5 &&
      std::abs(state.rigToWidgetGap - nextSample.widgetGap) <= 0.5 &&
      std::abs(state.rigToClusterWidth - nextSample.clusterWidth) <= 0.5 &&
      std::abs(state.rigToClusterGap - nextSample.clusterGap) <= 0.5 &&
      std::abs(state.rigToTrayWidth - nextSample.trayWidth) <= 0.5 &&
      childrenWidthTaskbar == state.lastChildrenWidthTaskbar &&
      trayFrameWidth == state.lastTrayFrameWidth;

  auto rootGridVis =
      winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::GetElementVisual(el.rootGrid);
  const double layoutAtGate = scan.startButtonElement
                                  ? LayoutLeftInRoot(scan.startButtonElement, xamlRootContent)
                                  : std::numeric_limits<double>::quiet_NaN();
  const double trayLayoutAtGate = LayoutLeftInRoot(el.trayGrid, xamlRootContent);
  const bool visualsHold =
      state.rigSegId > 0 &&
      (!rootGridVis || !std::isfinite(layoutAtGate) ||
       std::abs(rootGridVis.Offset().x - static_cast<float>(nextSec.clusterLeft - layoutAtGate)) <=
           0.5f) &&
      (!std::isfinite(trayLayoutAtGate) ||
       std::abs(trayGridVis.Offset().x - static_cast<float>(nextSec.trayLeft - trayLayoutAtGate)) <=
           0.5f) &&
      std::abs(repeaterVis.Offset().x) <= 0.5f;

  const VerticalTargets vt = ComputeVerticalTargets(
      state, xamlRootContent, el, scan.startButtonElement, widgetMainView, widgetPresent,
      rootWidth, repeaterVis);
  if (!g_unloading && vt.valid) {
    state.vAlignValid = true;
    state.vAlignTargetRepeaterY = vt.desiredRepeaterY;
    state.vAlignTargetWidgetY = vt.desiredWidgetY;
    state.vAlignTargetTrayGridY = vt.desiredTrayGridY;
    state.vAlignTargetTrayHostY = vt.desiredTrayHostY;
  } else if (g_unloading) {
    state.vAlignValid = false;
  }

  // Fast steady-state gate: zero redundant compositor / layout writes.
  if (!forcedByDiagnostic && !g_invalidateDimensions && !g_unloading && modelUnchanged &&
      visualsHold) {
    if (state.hasClippedClusterChild || !state.ownedClipAbis.empty()) {
      const double curRootShift =
          rootGridVis ? static_cast<double>(rootGridVis.Offset().x) : (nextSec.clusterLeft - layoutAtGate);
      DriveClusterChildren(state, nextSec.clusterLeft, nextSec.clusterRight, curRootShift, false);
    }
    ReassertVerticalCarriers(state, L"gate-early");
    if (el.bgFillChild) {
      state.pillLocalTopDip =
          CompositionOffsetYInRoot(el.bgFillChild, xamlRootContent) +
          (state.pillShapeVisual ? static_cast<double>(state.pillShapeVisual.Offset().y) : 0.0) +
          (state.pillGeometry ? static_cast<double>(state.pillGeometry.Offset().y) : 0.0);
    }
    UpdateTaskbarHitRegion(state, state.rigToLeft, state.rigToWidth,
                           g_settings.userDefinedFullWidthTaskbarBackground || scan.isOverflowing);
    EmitVAlignGate(state, vt, xamlRootContent, el, scan.startButtonElement, widgetMainView,
                   widgetPresent, repeaterVis);
    if (g_layoutTraceEnabled) {
      wchar_t perf[128];
      swprintf_s(perf, L"apply-perf: total_us=%lld gate_early=1 seg=%d",
                 static_cast<long long>(NowQpcUs() - tPerfStartUs), state.rigSegId);
      AppendTextTrace(perf);
    }
    return true;
  }

  state.lastChildrenWidthTaskbar = childrenWidthTaskbar < 1 ? 1 : childrenWidthTaskbar;
  state.lastTrayFrameWidth = trayFrameWidth < 1 ? 1 : trayFrameWidth;

  if (GetFileAttributesW(TempPathFor(L"windock-dump-tree").c_str()) != INVALID_FILE_ATTRIBUTES) {
    wchar_t header[512];
    swprintf_s(header,
               L"layout: root=%.1f cluster=%.1f trayContent=%.1f widget=%d/%.1f/%.1f | "
               L"trayGap=%.1f trayWidth=%.1f dock=%.1f dockLeft=%.1f | "
               L"offsets taskbar=%.1f tray=%.1f widget=%.1f\r\n",
               layout.rootWidth, inputs.clusterWidth, inputs.trayContentWidth,
               inputs.widgetPresent ? 1 : 0, inputs.widgetLayoutWidth, inputs.widgetVisualWidth,
               layout.trayGapWithWidget, layout.trayWidth, layout.dockWidth, layout.dockLeft,
               offsetTaskbar, offsetTray, offsetWidget);
    DumpXamlTreeIfRequested(el.repeater, header);
  }

  const signed int effOffsetY =
      (g_settings.userDefinedFlatTaskbarBottomCorners ||
       g_settings.userDefinedFullWidthTaskbarBackground)
          ? 0
          : static_cast<signed int>(g_settings.userDefinedTaskbarOffsetY);
  const float targetWidth = g_unloading ? static_cast<float>(rootWidth) : static_cast<float>(layout.dockWidth);
  if (targetWidth < 1.0f) return false;
  const unsigned int heightValue =
      g_settings.userDefinedTaskbarHeight + (effOffsetY < 0 ? static_cast<unsigned int>(-effOffsetY * 2) : 0u);
  if (heightValue < g_settings.userDefinedTaskbarHeight / 2) return false;

  if (g_invalidateDimensions) {
    g_invalidateDimensions = false;
    const double nativeH = g_originalTaskbarHeight > 0 ? static_cast<double>(g_originalTaskbarHeight) : 48.0;
    auto weakTray = winrt::make_weak(el.trayFrame);
    auto weakTask = winrt::make_weak(el.taskFrame);
    auto weakRep = winrt::make_weak(el.repeater);
    RecordUndo(L"native.trayFrame.Height", [weakTray, nativeH] {
      if (auto t = weakTray.get()) t.Height(nativeH);
    });
    ClearDpOnUndoOnce(el.trayFrame, FrameworkElement::MaxHeightProperty(), L"MaxHeight");
    RecordUndo(L"native.taskFrame.Height", [weakTask, nativeH] {
      if (auto t = weakTask.get()) t.Height(nativeH);
    });
    ClearDpOnUndoOnce(el.taskFrame, FrameworkElement::MaxHeightProperty(), L"MaxHeight");
    ClearDpOnUndoOnce(el.repeater, FrameworkElement::HeightProperty(), L"Height");
    ClearDpOnUndoOnce(el.repeater, FrameworkElement::MaxHeightProperty(), L"MaxHeight");
    ClearDpOnUndoOnce(el.repeater, FrameworkElement::WidthProperty(), L"Width");
    ClearDpOnUndoOnce(el.repeater, FrameworkElement::MaxWidthProperty(), L"MaxWidth");

    el.trayFrame.Height(g_settings.userDefinedTaskbarHeight);
    el.trayFrame.MaxHeight(g_settings.userDefinedTaskbarHeight);
    el.taskFrame.Height(heightValue);
    el.taskFrame.MaxHeight(heightValue);
    el.repeater.Height(g_settings.userDefinedTaskbarHeight);
    el.repeater.MaxHeight(g_settings.userDefinedTaskbarHeight);
    el.repeater.Width(rootWidth);
    el.repeater.MaxWidth(rootWidth);
  }

  auto widgetVis =
      widgetMainView
          ? winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::GetElementVisual(widgetMainView)
          : nullptr;
  if (!g_unloading && widgetPresent && widgetVis && vt.valid) {
    RecordVisualOffsetVectorOnce(widgetMainView, widgetVis, L"widget.panel");
    const auto cur = widgetVis.Offset();
    if (std::abs(cur.y - static_cast<float>(vt.desiredWidgetY)) > 0.001f) {
      widgetVis.StopAnimation(L"Offset");
      widgetVis.Offset({cur.x, static_cast<float>(vt.desiredWidgetY), cur.z});
    }
  }

  const float pillScreenLeft = static_cast<float>((rootWidth - targetWidth) * 0.5);
  const float newClusterT = static_cast<float>(offsetTaskbar);
  const int64_t segmentStart = NowMs();

  if (rootGridVis) {
    if (!g_unloading) {
      if (vt.valid) {
        RecordVisualOffsetVectorOnce(el.repeater, repeaterVis,
                                     L"cluster.repeater");
        const auto cur = repeaterVis.Offset();
        const float repY = static_cast<float>(vt.desiredRepeaterY);
        if (std::abs(cur.x) > 0.5f || std::abs(cur.y - repY) > 0.001f) {
          repeaterVis.StopAnimation(L"Offset");
          repeaterVis.Offset({0.0f, repY, cur.z});
        }
      } else if (std::abs(repeaterVis.Offset().x) > 0.5f) {
        const auto cur = repeaterVis.Offset();
        repeaterVis.StopAnimation(L"Offset");
        repeaterVis.Offset({0.0f, cur.y, cur.z});
      }
      RecordVisualOffsetOnce(el.rootGrid, rootGridVis);

      state.slideRepeater = winrt::make_weak(el.repeater);
      state.slideTrayFrame = winrt::make_weak(el.trayFrame);
      state.slideTrayGrid = winrt::make_weak(el.trayGrid);
      state.slideTrayHost =
          el.trayHost ? winrt::make_weak(el.trayHost) : winrt::weak_ref<FrameworkElement>{};
      state.clusterWidgetButton =
          widgetElement ? winrt::make_weak(widgetElement) : winrt::weak_ref<FrameworkElement>{};
      state.clusterTrayFrame = winrt::make_weak(el.trayFrame);
      state.clusterExcludeButton = (scan.startButtonSection && scan.startButtonElement)
                                       ? winrt::make_weak(scan.startButtonElement)
                                       : winrt::weak_ref<FrameworkElement>{};
      state.traceRoot = winrt::make_weak(xamlRootContent);
      state.traceStartButton = scan.startButtonElement ? winrt::make_weak(scan.startButtonElement)
                                                       : winrt::weak_ref<FrameworkElement>{};
      state.traceWidgetPanel =
          widgetMainView ? winrt::make_weak(widgetMainView) : winrt::weak_ref<FrameworkElement>{};
      state.traceWidgetHost =
          widgetElement ? winrt::make_weak(widgetElement) : winrt::weak_ref<FrameworkElement>{};
      state.traceRootGrid = winrt::make_weak(el.rootGrid);
      state.traceBackgroundFill = winrt::make_weak(el.bgFillChild);
      EnsureLayoutProbe(xamlRootContent, scan.startButtonElement);

      const bool rigRunning = state.rigActive && state.rigStartMs + state.rigDurMs > segmentStart;
      const double dLeftNow = std::abs(nextLeft - state.rigToLeft);
      const double dWidthNow = std::abs(nextWidth - state.rigToWidth);
      const bool rigEverArmed = state.rigSegId > 0;
      const bool orderChanged =
          rigEverArmed && (state.rigToWidgetLeftmost != widgetLeftmost ||
                           state.rigToWidgetPresent != inputs.widgetPresent);
      bool rigArmed = false;
      if (rigRunning) {
        state.rigPending = true;
        state.rigPendLeft = nextLeft;
        state.rigPendWidth = nextWidth;
        state.rigPendPadding = layout.padding;
        state.rigPendWidgetWidth = nextSample.widgetWidth;
        state.rigPendWidgetGap = nextSample.widgetGap;
        state.rigPendClusterWidth = nextSample.clusterWidth;
        state.rigPendClusterGap = nextSample.clusterGap;
        state.rigPendTrayWidth = nextSample.trayWidth;
        state.rigPendWidgetLeftmost = widgetLeftmost;
        state.rigPendWidgetPresent = inputs.widgetPresent;
        ++state.rigHoldApplies;
      } else if (!rigEverArmed || orderChanged || dLeftNow >= 1.0 || dWidthNow >= 1.0 ||
                 !visualsHold) {
        rigArmed = true;
        RigSample from = rigEverArmed ? EvalRig(state, segmentStart) : nextSample;
        from.widgetLeftmost = widgetLeftmost;
        from.widgetPresent = inputs.widgetPresent;
        state.rigActive = true;
        state.rigPending = false;
        ++state.rigSegId;
        state.rigStartMs = segmentStart;
        state.rigStartPending = true;
        state.rigLastRenderMs = 0;
        state.rigDurMs = kDockSlideMs;
        state.rigFromLeft = from.left;
        state.rigFromWidth = from.width;
        state.rigFromPadding = from.padding;
        state.rigFromWidgetWidth = from.widgetWidth;
        state.rigFromWidgetGap = from.widgetGap;
        state.rigFromClusterWidth = from.clusterWidth;
        state.rigFromClusterGap = from.clusterGap;
        state.rigFromTrayWidth = from.trayWidth;
        state.rigToLeft = nextLeft;
        state.rigToWidth = nextWidth;
        state.rigToPadding = layout.padding;
        state.rigToWidgetWidth = nextSample.widgetWidth;
        state.rigToWidgetGap = nextSample.widgetGap;
        state.rigToClusterWidth = nextSample.clusterWidth;
        state.rigToClusterGap = nextSample.clusterGap;
        state.rigToTrayWidth = nextSample.trayWidth;
        state.rigToWidgetLeftmost = widgetLeftmost;
        state.rigToWidgetPresent = inputs.widgetPresent;
        rootGridVis.StopAnimation(L"Offset");
        if (widgetVis) widgetVis.StopAnimation(L"Offset");
        trayGridVis.StopAnimation(L"Offset");
        WriteHorizontalCarriers(state, from, false, segmentStart);
        EnsureRenderTicker();
      } else {
        ++state.rigSkipApplies;
        if (state.hasClippedClusterChild || !state.ownedClipAbis.empty()) {
          DriveClusterChildren(state, nextSec.clusterLeft, nextSec.clusterRight,
                               static_cast<double>(rootGridVis.Offset().x), false);
        }
      }
      if (utils::logging_enabled()) {
        wchar_t row[320];
        swprintf_s(row,
                   L"rig-arm: seg=%d armed=%d run=%d dLeft=%.2f dWidth=%.2f hold=%d skip=%d "
                   L"fromL=%.2f fromW=%.2f toL=%.2f toW=%.2f wlm=%d wp=%d",
                   state.rigSegId, rigArmed ? 1 : 0, rigRunning ? 1 : 0, dLeftNow, dWidthNow,
                   state.rigHoldApplies, state.rigSkipApplies, state.rigFromLeft,
                   state.rigFromWidth, state.rigToLeft, state.rigToWidth, widgetLeftmost ? 1 : 0,
                   inputs.widgetPresent ? 1 : 0);
        AppendTextTrace(row);
      }
    } else {
      rootGridVis.StopAnimation(L"Offset");
      rootGridVis.Offset({0.0f, 0.0f, rootGridVis.Offset().z});
      repeaterVis.StopAnimation(L"Offset");
      repeaterVis.Offset({0.0f, 0.0f, repeaterVis.Offset().z});
    }
  }

  // Tray vertical paint-surface alignment + host Translation counterweight.
  if (!g_unloading) {
    RecordVisualOffsetOnce(el.trayGrid, trayGridVis);
    double insetNow = static_cast<double>(el.repeater.ActualOffset().y);
    const double limitNow = std::max(0.0, static_cast<double>(el.taskFrame.ActualHeight()) -
                                              static_cast<double>(el.repeater.ActualHeight()));
    if (insetNow <= 0.5 && limitNow > 0.5) insetNow = limitNow * 0.5;
    state.trayPaintedInset =
        static_cast<float>(std::clamp(insetNow, 0.0, limitNow > 0.0 ? limitNow : insetNow));
    const float trayGridDesiredY = vt.valid ? static_cast<float>(vt.desiredTrayGridY) : 0.0f;
    if (el.trayInRepeater && el.trayHost) {
      ApplyTrayRenderShift(el.trayGrid, 0.0f, trayGridDesiredY);
    } else if (std::abs(TrayRenderShiftY(el.trayGrid) - trayGridDesiredY) > 0.01f) {
      ApplyTrayRenderShift(el.trayGrid, TrayRenderShiftX(el.trayGrid), trayGridDesiredY);
    }
    if (el.trayHost) {
      const float desiredHostY =
          vt.valid ? static_cast<float>(vt.desiredTrayHostY) : -state.trayPaintedInset;
      const float desiredHostX =
          (state.rigSegId > 0 && state.pillGeometry && rootGridVis)
              ? static_cast<float>(state.nativeTrayTranslationX - rootGridVis.Offset().x)
              : static_cast<float>(state.nativeTrayTranslationX - newClusterT);
      ApplyTrayHostTranslation(state, el.trayHost, desiredHostX, desiredHostY);
    }
  } else {
    trayGridVis.Offset({0.0f, 0.0f, 0.0f});
  }

  if (widgetPresent && widgetVis && widgetSwappedSides && !g_unloading) {
    if (auto comp = widgetVis.Compositor()) {
      auto fade = comp.CreateScalarKeyFrameAnimation();
      fade.Duration(std::chrono::milliseconds(kDockSlideMs));
      fade.InsertKeyFrame(0.0f, 0.0f);
      fade.InsertKeyFrame(1.0f, 1.0f);
      widgetVis.StartAnimation(L"Opacity", fade);
    }
  }

  if (scan.startButtonSection && scan.startButtonElement) {
    if (auto sbVis = winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::GetElementVisual(
            scan.startButtonElement)) {
      if (!g_unloading) {
        RecordVisualOffsetVectorOnce(scan.startButtonElement, sbVis, L"start.button");
        sbVis.StopAnimation(L"Offset");
        sbVis.Offset({static_cast<float>(offsetStartButton), sbVis.Offset().y, sbVis.Offset().z});
      } else {
        sbVis.Offset({0.0f, 0.0f, 0.0f});
      }
    }
  }

  g_lastAppliedOffsets[0] = offsetTaskbar;
  g_lastAppliedOffsets[1] = offsetTray;
  g_lastAppliedOffsets[2] = offsetWidget;

  const float targetWidthRect =
      g_settings.userDefinedFullWidthTaskbarBackground ? static_cast<float>(rootWidth) : targetWidth;
  if (!g_unloading && targetWidthRect <= 0.0f) return false;

  if (state.lastRightMostEdgeTray != dockRightEdge) {
    state.lastRightMostEdgeTray = dockRightEdge;
    Wh_SetIntValue((L"lastRightMostEdgeTray_" + monitorName).c_str(), dockRightEdge);
    if (!g_unloading && g_notificationCenterWnd) SyncNotificationCenterWindowPosition(false);
    if (!g_unloading && g_controlCenterWnd) SyncControlCenterWindowPosition(false);
  }
  const float leftMostEdgeTray = static_cast<float>(dockRightEdge) - static_cast<float>(trayFrameWidth);
  if (leftMostEdgeTray != state.lastLeftMostEdgeTray) {
    state.lastLeftMostEdgeTray = leftMostEdgeTray;
    Wh_SetIntValue((L"lastLeftMostEdgeTray_" + monitorName).c_str(),
                   static_cast<int>(leftMostEdgeTray));
  }

  const double targetHeightPrelim = !g_settings.userDefinedFullWidthTaskbarBackground
                                        ? static_cast<double>(g_settings.userDefinedTaskbarHeight)
                                        : static_cast<double>(xamlRootContent.ActualHeight());
  if (!g_unloading && targetHeightPrelim <= 0.0) return false;
  const float clipHeight = static_cast<float>(
      targetHeightPrelim +
      (g_settings.userDefinedFlatTaskbarBottomCorners
           ? (targetHeightPrelim - static_cast<double>(g_settings.userDefinedTaskbarCornerRadius))
           : 0.0));
  if (!g_unloading && clipHeight <= 0.0f) return false;

  ProcessStackPanelChildren(state, el.notifyStack);
  ChangeControlCenterIconSize(state, el.trayGrid);
  auto notifyIconStack = FindChildByName(el.trayGrid, L"NotifyIconStack");
  SetDividerForElement(state, notifyIconStack ? notifyIconStack : el.notifyStack, clipHeight,
                       g_settings.userDefinedTrayAreaDivider, true);

  ApplyBackgroundAndPillGeometry(state, el, targetWidthRect, clipHeight, pillScreenLeft, newClusterT);

  state.wasOverflowing = scan.isOverflowing;
  state.lastTargetWidth = targetWidthRect;
  if (!g_unloading) {
    state.pillLocalTopDip =
        CompositionOffsetYInRoot(el.bgFillChild, xamlRootContent) +
        (state.pillShapeVisual ? static_cast<double>(state.pillShapeVisual.Offset().y) : 0.0) +
        (state.pillGeometry ? static_cast<double>(state.pillGeometry.Offset().y) : 0.0);
    const double hitLeft = state.rigSegId > 0 ? state.rigToLeft : static_cast<double>(pillScreenLeft);
    const double hitWidth = state.rigSegId > 0 ? state.rigToWidth : static_cast<double>(targetWidthRect);
    UpdateTaskbarHitRegion(state, hitLeft, hitWidth,
                           g_settings.userDefinedFullWidthTaskbarBackground || scan.isOverflowing);
  }

  // Trace gates (R21 pad-eq, R22 overlap + overlap-measured, R27 v-align, perf timing).
  if (utils::logging_enabled()) {
    const double padEqWidget = inputs.widgetPresent ? inputs.widgetLayoutWidth : 0.0;
    const double padEqStart = inputs.startButtonSection ? inputs.startButtonWidth : 0.0;
    const double padEqSum =
        layout.padding * 2.0 + padEqWidget + inputs.clusterWidth + layout.trayWidth + padEqStart;
    const double padEqPainted =
        state.pillGeometry ? static_cast<double>(state.pillGeometry.Size().x) : 0.0;
    wchar_t row[448];
    swprintf_s(row,
               L"pad-eq: pad=%d widget=%.2f cluster=%.2f tray=%.2f sum=%.2f dockWidth=%.2f "
               L"painted=%.2f start=%.2f paintedTarget=%.2f settled=%d",
               inputs.padding, padEqWidget, inputs.clusterWidth, layout.trayWidth, padEqSum,
               layout.dockWidth, padEqPainted, padEqStart, static_cast<double>(targetWidthRect),
               state.rigActive ? 0 : 1);
    AppendTextTrace(row);

    const RigSample rEnd =
        state.rigSegId > 0
            ? RigSample{state.rigToLeft,          state.rigToWidth,         state.rigToPadding,
                        state.rigToWidgetWidth,   state.rigToWidgetGap,     state.rigToClusterWidth,
                        state.rigToClusterGap,    state.rigToTrayWidth,     state.rigToWidgetLeftmost,
                        state.rigToWidgetPresent}
            : nextSample;
    const RigSections sEnd = ComputeRigSections(rEnd);
    const bool overlap = (rEnd.widgetPresent && sEnd.gap1 < -0.5) || sEnd.gap2 < -0.5;
    swprintf_s(row,
               L"overlap: space=root widget=[%.2f,%.2f] cluster=[%.2f,%.2f] tray=[%.2f,%.2f] "
               L"gaps=%.2f,%.2f seg=%d wlm=%d result=%s",
               sEnd.widgetLeft, sEnd.widgetRight, sEnd.clusterLeft, sEnd.clusterRight,
               sEnd.trayLeft, sEnd.trayRight, sEnd.gap1, sEnd.gap2, state.rigSegId,
               rEnd.widgetLeftmost ? 1 : 0, overlap ? L"OVERLAP" : L"OK");
    AppendTextTrace(row);

    if (scan.startButtonElement && (!rEnd.widgetPresent || widgetMainView)) {
      double wL = 0.0, wW = 0.0, cL = 0.0, tL = 0.0;
      try {
        auto ttvX = [&](FrameworkElement const& f) {
          return static_cast<double>(f.TransformToVisual(xamlRootContent).TransformPoint({0, 0}).X);
        };
        if (rEnd.widgetPresent && widgetMainView) {
          wL = ttvX(widgetMainView);
          wW = static_cast<double>(widgetMainView.ActualWidth());
        }
        cL = ttvX(scan.startButtonElement);
        tL = ttvX(el.trayGrid);
      } catch (...) {
      }
      const double cR = cL + rEnd.clusterWidth;
      const double tR = tL + rEnd.trayWidth;
      const double g1 = rEnd.widgetPresent ? (rEnd.widgetLeftmost ? (cL - (wL + wW)) : (wL - cR)) : 0.0;
      const double g2 = rEnd.widgetPresent ? (rEnd.widgetLeftmost ? (tL - cR) : (tL - (wL + wW))) : (tL - cR);
      const bool ovM = (rEnd.widgetPresent && g1 < -0.5) || g2 < -0.5;
      swprintf_s(row,
                 L"overlap-measured: widget=[%.2f,%.2f] cluster=[%.2f,%.2f] tray=[%.2f,%.2f] "
                 L"gaps=%.2f,%.2f cl=%.2f dcl=%.2f dtr=%.2f wlm=%d result=%s",
                 wL, wL + wW, cL, cR, tL, tR, g1, g2, sEnd.clusterLeft, cL - sEnd.clusterLeft,
                 tL - sEnd.trayLeft, rEnd.widgetLeftmost ? 1 : 0, ovM ? L"OVERLAP" : L"OK");
      AppendTextTrace(row);
    }
    EmitVAlignGate(state, vt, xamlRootContent, el, scan.startButtonElement, widgetMainView,
                   widgetPresent, repeaterVis);
    swprintf_s(row, L"apply-perf: total_us=%lld gate_early=0 seg=%d",
               static_cast<long long>(NowQpcUs() - tPerfStartUs), state.rigSegId);
    AppendTextTrace(row);
  }

  g_applyStyleSuccessCount++;
  if (!g_initTimingLogged.exchange(true) && utils::logging_enabled()) {
    const int64_t nowMs = NowMs();
    const int64_t initStart = g_initStartMs.load();
    const int64_t preloadMs = g_initPreloadMs.load();
    const int64_t hooksMs = g_initHooksDoneMs.load();
    const int64_t afterStart = g_afterInitStartMs.load();
    wchar_t timing[320];
    swprintf_s(timing,
               L"init-timing: total=%lldms preload=%lldms hooks=%lldms after_gap=%lldms "
               L"tbicon=%lldms startbtn=%lldms first_style=%lldms",
               static_cast<long long>(initStart > 0 ? nowMs - initStart : 0),
               static_cast<long long>(preloadMs), static_cast<long long>(hooksMs),
               static_cast<long long>(afterStart > 0 && initStart > 0
                                          ? afterStart - initStart - preloadMs - hooksMs
                                          : 0),
               static_cast<long long>(g_afterInitTbIconMs.load()),
               static_cast<long long>(g_afterInitStartBtnMs.load()),
               static_cast<long long>(afterStart > 0 ? nowMs - afterStart : 0));
    AppendTextTrace(timing);
  }
  return true;
}

void ApplySettings(HWND hTaskbarWnd) {
  RunFromWindowThread(hTaskbarWnd, [](void*) { ApplySettingsFromTaskbarThread(); }, nullptr);
}

// ---------------------------------------------------------------------------
// Event-driven %TEMP% diagnostic watcher (0.0 Hz idle, replaces 20 Hz poll)
// ---------------------------------------------------------------------------
std::atomic<bool> g_startupRetryStop{false};
std::atomic<HANDLE> g_startupRetryStopEvent{nullptr};
std::thread g_startupRetryThread;
std::atomic<bool> g_forceApplyWatcherStop{false};
std::atomic<HANDLE> g_forceApplyStopEvent{nullptr};
std::thread g_forceApplyWatcher;

void StartForceApplyWatcher() {
  if (g_PartialMode || g_unloading || g_backgroundWorkersTerminal.load() ||
      g_forceApplyWatcher.joinable()) {
    return;
  }
  g_forceApplyWatcherStop = false;
  HANDLE stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
  if (HANDLE oldEv = g_forceApplyStopEvent.exchange(stopEvent, std::memory_order_acq_rel)) {
    CloseHandle(oldEv);
  }
  g_forceApplyWatcher = std::thread([stopEvent] {
    const std::wstring dir = TempDir();
    const std::wstring forcePath = TempPathFor(L"windock-force-apply");
    const std::wstring dumpPath = TempPathFor(L"windock-dump-tree");
    HANDLE changeHandle =
        FindFirstChangeNotificationW(dir.c_str(), FALSE, FILE_NOTIFY_CHANGE_FILE_NAME);

    auto checkMarkers = [&] {
      const bool force = GetFileAttributesW(forcePath.c_str()) != INVALID_FILE_ATTRIBUTES;
      const bool dump = GetFileAttributesW(dumpPath.c_str()) != INVALID_FILE_ATTRIBUTES;
      if (!force && !dump) return;
      if (force) DeleteFileW(forcePath.c_str());
      g_forceApplyOnce = true;
      g_forceTraceApply = true;
      if (HWND wnd = FindCurrentProcessTaskbarWnd()) ApplySettings(wnd);
    };

    checkMarkers();
    while (!g_forceApplyWatcherStop.load()) {
      if (changeHandle != INVALID_HANDLE_VALUE) {
        HANDLE handles[2] = {stopEvent, changeHandle};
        const DWORD wait = WaitForMultipleObjects(2, handles, FALSE, INFINITE);
        if (wait == WAIT_OBJECT_0 || g_forceApplyWatcherStop.load()) break;
        if (wait == WAIT_OBJECT_0 + 1) {
          checkMarkers();
          if (!FindNextChangeNotification(changeHandle)) break;
        }
      } else {
        WaitForSingleObject(stopEvent, 250);
        if (g_forceApplyWatcherStop.load()) break;
        checkMarkers();
      }
    }
    if (changeHandle != INVALID_HANDLE_VALUE) FindCloseChangeNotification(changeHandle);
  });
}

void SignalForceApplyWatcherStop() {
  g_forceApplyWatcherStop = true;
  if (HANDLE ev = g_forceApplyStopEvent.load(std::memory_order_acquire)) SetEvent(ev);
}

void JoinForceApplyWatcher() {
  SignalForceApplyWatcherStop();
  if (g_forceApplyWatcher.joinable()) g_forceApplyWatcher.join();
  if (HANDLE ev = g_forceApplyStopEvent.exchange(nullptr, std::memory_order_acq_rel)) {
    CloseHandle(ev);
  }
}

void SignalStartupRetryStop() {
  g_startupRetryStop = true;
  if (HANDLE ev = g_startupRetryStopEvent.load(std::memory_order_acquire)) SetEvent(ev);
}

void JoinStartupRetry() {
  SignalStartupRetryStop();
  if (g_startupRetryThread.joinable()) g_startupRetryThread.join();
  if (HANDLE ev = g_startupRetryStopEvent.exchange(nullptr, std::memory_order_acq_rel)) {
    CloseHandle(ev);
  }
}

// ---------------------------------------------------------------------------
// State resets & settings changed
// ---------------------------------------------------------------------------
int g_lastAppliedNotificationCenterX = INT_MIN;
bool g_PartialMode = false;

void RefreshSettings() {
  g_invalidateDimensions = true;
  Wh_ModSettingsChangedTBIconSize();
  Wh_ModSettingsChangedStartButtonPosition();
  UpdateGlobalSettings();
}

void ResetModRestoreState() {
  g_controlCenterWnd = nullptr;
  g_controlCenterOriginalX = -1;
  g_controlCenterRestorePending = false;
  g_notificationCenterWnd = nullptr;
  g_notificationCenterOriginalX = -1;
  g_notificationCenterRestorePending = false;
  g_lastAppliedNotificationCenterX = INT_MIN;
  g_searchMenuWnd = nullptr;
  g_searchMenuOriginalX = 0;
  g_taskbarStates.clear();
  g_taskbarHeight = 0;
  g_originalTaskbarHeight = 0;
  g_unloading = false;
}

void ResetGlobalVars() {
  g_invalidateDimensions = true;
  for (auto& [key, state] : g_taskbarStates) {
    state.lastChildrenWidthTaskbar = 0;
    state.lastTrayFrameWidth = 0;
    state.lastTargetWidth = 0;
    state.wasOverflowing = false;
    state.lastRootWidth = 0.0f;
    state.lastLeftMostEdgeTray = 0;
    state.lastRightMostEdgeTray = 0;
  }
}

void Wh_ModSettingsChanged() {
  AppendTextTrace(L"settings: changed entry");
  RefreshCachedFlyoutSettings();
  if (g_PartialMode) {
    LoadSettingsStartButtonPosition();
    g_controlCenterRestorePending = !Wh_GetIntSetting(L"MoveFlyoutControlCenter");
    g_notificationCenterRestorePending = !Wh_GetIntSetting(L"MoveFlyoutNotificationCenter");
    SyncControlCenterWindowPosition(g_controlCenterRestorePending);
    SyncNotificationCenterWindowPosition(g_notificationCenterRestorePending);
    return;
  }
  ResetGlobalVars();
  RefreshSettings();
  g_invalidateDimensions = true;
  g_forceApplyOnce = true;
  g_controlCenterRestorePending = !Wh_GetIntSetting(L"MoveFlyoutControlCenter");
  g_notificationCenterRestorePending = !Wh_GetIntSetting(L"MoveFlyoutNotificationCenter");
  if (g_controlCenterWnd || g_controlCenterRestorePending) {
    SyncControlCenterWindowPosition(g_controlCenterRestorePending);
  }
  if (g_notificationCenterWnd || g_notificationCenterRestorePending) {
    SyncNotificationCenterWindowPosition(g_notificationCenterRestorePending);
  }
}

// ---------------------------------------------------------------------------
// Process identity, flyout classification & SetWindowPos hook
// ---------------------------------------------------------------------------
std::wstring const& GetCurrentExeName() {
  static const std::wstring exeName = [] {
    wchar_t path[MAX_PATH]{};
    if (GetModuleFileNameW(nullptr, path, ARRAYSIZE(path))) {
      if (const wchar_t* slash = wcsrchr(path, L'\\')) return std::wstring(slash + 1);
      return std::wstring(path);
    }
    return std::wstring();
  }();
  return exeName;
}

bool IsExplorer() { return _wcsicmp(GetCurrentExeName().c_str(), L"explorer.exe") == 0; }

std::wstring GetProcessExeName(DWORD processId) {
  if (processId == GetCurrentProcessId()) return GetCurrentExeName();
  std::wstring result = L"<unknown>";
  if (HANDLE hProc = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, processId)) {
    WCHAR path[MAX_PATH];
    DWORD size = ARRAYSIZE(path);
    if (QueryFullProcessImageNameW(hProc, 0, path, &size)) {
      const wchar_t* slash = wcsrchr(path, L'\\');
      result = slash ? std::wstring(slash + 1) : std::wstring(path);
    }
    CloseHandle(hProc);
  }
  return result;
}

using SetWindowPos_t = BOOL(WINAPI*)(HWND, HWND, int, int, int, int, UINT);
SetWindowPos_t SetWindowPos_Original = nullptr;

std::atomic<bool> g_cachedMoveFlyoutControlCenter{true};
std::atomic<bool> g_cachedMoveFlyoutNotificationCenter{true};
std::atomic<bool> g_cachedAlignFlyoutInner{true};

void RefreshCachedFlyoutSettings() {
  g_cachedMoveFlyoutControlCenter = Wh_GetIntSetting(L"MoveFlyoutControlCenter") != 0;
  g_cachedMoveFlyoutNotificationCenter = Wh_GetIntSetting(L"MoveFlyoutNotificationCenter") != 0;
  g_cachedAlignFlyoutInner = Wh_GetIntSetting(L"AlignFlyoutInner") != 0;
}

bool IsNotificationCenterWindow(HWND hWnd, const std::wstring& processFileName) {
  if (_wcsicmp(processFileName.c_str(), L"ShellExperienceHost.exe") != 0) return false;
  static const std::unordered_set<std::wstring> kTitles = {
      L"Benachrichtigungscenter", L"Bildirim Merkezi", L"Centar za obaveštenja",
      L"Centar za obavijesti", L"Centre de notificacions", L"Centre de notifications",
      L"Centro de Notificações", L"Centro de notificaciones", L"Centro de notificacións",
      L"Centro notifiche", L"Centru de notificare", L"Centrum oznámení",
      L"Centrum powiadomień", L"Ilmoituskeskus", L"Jakinarazpenen zentroa",
      L"Meddelandecenter", L"Meddelelsescenter", L"Meldingencentrum",
      L"Notification Center", L"Notification Centre", L"Paziņojumu centrs",
      L"Pranešimų centras", L"Pusat Pemberitahuan", L"Središče za obvestila",
      L"Teatiste keskus", L"Trung Tâm thông báo", L"Varslingssenter",
      L"Értesítési központ", L"Κέντρο ειδοποιήσεων", L"Центр сповіщень",
      L"Центр уведомлений", L"Център за известия", L"מרכז ההודעות",
      L"مركز الإعلام", L"ศูนย์การแจ้งเตือน", L"通知センター", L"通知中心", L"알림 센터",
  };
  WCHAR title[256];
  return GetWindowTextW(hWnd, title, ARRAYSIZE(title)) != 0 && kTitles.contains(title);
}

bool IsControlCenterWindowByTitle(HWND hWnd, const std::wstring& processFileName) {
  if (_wcsicmp(processFileName.c_str(), L"ShellExperienceHost.exe") != 0) return false;
  static const std::unordered_set<std::wstring> kTitles = {
      L"Brze postavke", L"Configuració ràpida", L"Configuración rápida",
      L"Configurações rápidas", L"Cài đặt nhanh", L"Definições rápidas",
      L"Ezarpen bizkorrak", L"Gyorsbeállítások", L"Hitre nastavitve",
      L"Hurtigindstillinger", L"Hurtiginnstillinger", L"Hızlı ayarlar",
      L"Impostazioni rapide", L"Kiirsätted", L"Paramètres rapides",
      L"Pengaturan cepat", L"Pika-asetukset", L"Quick settings",
      L"Rychlé nastavení", L"Rýchle nastavenia", L"Schnelleinstellungen",
      L"Setări rapide", L"Snabbinställningar", L"Snelle instellingen",
      L"Spartieji parametrai", L"Szybkie ustawienia", L"Ātrie iestatījumi",
      L"Γρήγορες ρυθμίσεις", L"Бързи настройки", L"Быстрые настройки",
      L"Швидкі налаштування", L"הגדרות מהירות", L"الإعدادات السريعة",
      L"การตั้งค่าด่วน", L"クイック設定", L"快速設定", L"快速设置", L"빠른 설정",
  };
  WCHAR title[256];
  return GetWindowTextW(hWnd, title, ARRAYSIZE(title)) != 0 && kTitles.contains(title);
}

bool IsColumnFlyoutShape(int width, int height) {
  RECT workArea{};
  if (!SystemParametersInfoW(SPI_GETWORKAREA, 0, &workArea, 0)) return false;
  const int workH = workArea.bottom - workArea.top;
  const int screenW = GetSystemMetrics(SM_CXSCREEN);
  return workH > 0 && height >= workH * 95 / 100 && width > 50 &&
         (screenW <= 0 || width < screenW / 2);
}

bool IsLikelyDefaultRightAlignedFlyout(HWND hWnd, int left, int width) {
  if (width <= 0 || width > 950) return false;
  HMONITOR mon = MonitorFromWindow(hWnd, MONITOR_DEFAULTTONEAREST);
  MONITORINFO mi{sizeof(mi)};
  if (!GetMonitorInfoW(mon, &mi)) return false;
  UINT dpiX = 96, dpiY = 96;
  GetDpiForMonitor(mon, MDT_DEFAULT, &dpiX, &dpiY);
  const int tol = std::max(40, static_cast<int>(80 * (dpiX / 96.0f)));
  return abs(left - (mi.rcMonitor.right - width)) <= tol;
}

bool IsLikelyTrayAlignedNotificationFlyout(HWND hWnd, int left, int width) {
  if (width <= 0 || width > 950) return false;
  HMONITOR mon = MonitorFromWindow(hWnd, MONITOR_DEFAULTTONEAREST);
  auto monName = GetMonitorName(mon);
  const int rightEdge = Wh_GetIntValue((L"lastRightMostEdgeTray_" + monName).c_str(), -1);
  const int leftEdge = Wh_GetIntValue((L"lastLeftMostEdgeTray_" + monName).c_str(), -1);
  if (rightEdge <= 0) return false;
  UINT dpiX = 96, dpiY = 96;
  GetDpiForMonitor(mon, MDT_DEFAULT, &dpiX, &dpiY);
  const float scale = dpiX / 96.0f;
  const float trayCenter =
      leftEdge >= 0 ? (rightEdge + leftEdge) * 0.5f : (rightEdge - width * 0.5f);
  const int expectedX = static_cast<int>(trayCenter * scale - width * 0.5f);
  const int tol = std::max(40, static_cast<int>(80 * scale));
  return abs(left - expectedX) <= tol;
}

bool IsNotificationCenterWindowCandidate(HWND hWnd, const std::wstring& processFileName,
                                         const std::wstring& windowClassName, int left, int width,
                                         int height) {
  if (_wcsicmp(processFileName.c_str(), L"ShellExperienceHost.exe") != 0 ||
      _wcsicmp(windowClassName.c_str(), L"Windows.UI.Core.CoreWindow") != 0) {
    return false;
  }
  if (IsNotificationCenterWindow(hWnd, processFileName) || g_notificationCenterWnd == hWnd) {
    return true;
  }
  if (IsColumnFlyoutShape(width, height)) return true;
  if (IsControlCenterWindowByTitle(hWnd, processFileName)) return false;
  return IsLikelyDefaultRightAlignedFlyout(hWnd, left, width) ||
         IsLikelyTrayAlignedNotificationFlyout(hWnd, left, width);
}

bool IsNotificationCenterWindowCandidate(HWND hWnd, const std::wstring& processFileName,
                                         const std::wstring& windowClassName, int left, int width) {
  RECT rect{};
  return GetWindowRect(hWnd, &rect) &&
         IsNotificationCenterWindowCandidate(hWnd, processFileName, windowClassName, left, width,
                                             rect.bottom - rect.top);
}

bool IsControlCenterWindowCandidate(HWND hWnd, const std::wstring& processFileName,
                                    const std::wstring& windowClassName, int width) {
  if (_wcsicmp(processFileName.c_str(), L"ShellExperienceHost.exe") == 0 &&
      _wcsicmp(windowClassName.c_str(), L"Windows.UI.Core.CoreWindow") == 0 &&
      (IsNotificationCenterWindow(hWnd, processFileName) || g_notificationCenterWnd == hWnd)) {
    return false;
  }
  if (_wcsicmp(processFileName.c_str(), L"ShellHost.exe") == 0 &&
      _wcsicmp(windowClassName.c_str(), L"ControlCenterWindow") == 0) {
    return true;
  }
  if (_wcsicmp(processFileName.c_str(), L"ShellExperienceHost.exe") == 0 &&
      _wcsicmp(windowClassName.c_str(), L"Windows.UI.Core.CoreWindow") == 0 &&
      IsControlCenterWindowByTitle(hWnd, processFileName)) {
    RECT rect{};
    return GetWindowRect(hWnd, &rect) && IsColumnFlyoutShape(width, rect.bottom - rect.top);
  }
  return g_controlCenterWnd == hWnd;
}

HWND FindNotificationCenterWindow() {
  if (OnUiThread()) return nullptr;
  if (HWND reported = QueryReportedNotificationCenterHwnd(); reported && IsWindow(reported)) {
    return reported;
  }
  HWND found = nullptr;
  EnumWindows(
      [](HWND hwnd, LPARAM lp) -> BOOL {
        if (!IsWindowVisible(hwnd)) return TRUE;
        DWORD pid = 0;
        GetWindowThreadProcessId(hwnd, &pid);
        if (!pid) return TRUE;
        WCHAR cls[256];
        if (!GetClassNameW(hwnd, cls, ARRAYSIZE(cls))) return TRUE;
        if (_wcsicmp(cls, L"Windows.UI.Core.CoreWindow") != 0) return TRUE;
        RECT r{};
        if (!GetWindowRect(hwnd, &r)) return TRUE;
        if (IsNotificationCenterWindowCandidate(hwnd, GetProcessExeName(pid), cls, r.left,
                                                r.right - r.left, r.bottom - r.top)) {
          *reinterpret_cast<HWND*>(lp) = hwnd;
          return FALSE;
        }
        return TRUE;
      },
      reinterpret_cast<LPARAM>(&found));
  return found;
}

HWND FindControlCenterWindow() {
  if (OnUiThread()) return nullptr;
  HWND found = nullptr;
  EnumWindows(
      [](HWND hwnd, LPARAM lp) -> BOOL {
        if (!IsWindowVisible(hwnd)) return TRUE;
        DWORD pid = 0;
        GetWindowThreadProcessId(hwnd, &pid);
        if (!pid) return TRUE;
        WCHAR cls[256];
        if (!GetClassNameW(hwnd, cls, ARRAYSIZE(cls))) return TRUE;
        if (_wcsicmp(cls, L"ControlCenterWindow") != 0 &&
            _wcsicmp(cls, L"Windows.UI.Core.CoreWindow") != 0) {
          return TRUE;
        }
        RECT r{};
        if (!GetWindowRect(hwnd, &r)) return TRUE;
        const std::wstring proc = GetProcessExeName(pid);
        if (IsNotificationCenterWindowCandidate(hwnd, proc, cls, r.left, r.right - r.left,
                                                r.bottom - r.top)) {
          return TRUE;
        }
        if (IsControlCenterWindowCandidate(hwnd, proc, cls, r.right - r.left)) {
          *reinterpret_cast<HWND*>(lp) = hwnd;
          return FALSE;
        }
        return TRUE;
      },
      reinterpret_cast<LPARAM>(&found));
  return found;
}

int GetDefaultFlyoutRightAlignedX(HWND hWnd, int width) {
  HMONITOR mon = MonitorFromWindow(hWnd, MONITOR_DEFAULTTONEAREST);
  MONITORINFO mi{sizeof(mi)};
  return GetMonitorInfoW(mon, &mi) ? (mi.rcMonitor.right - width) : 0;
}

int ResolveFlyoutAnchorEdge(HMONITOR monitor, bool allowPipeQuery) {
  if (allowPipeQuery && g_dockRightEdgeForFlyout.load() <= 0) {
    if (int fromPipe = QueryDockEdgeFromPipe(); fromPipe > 0) {
      g_dockEdgeFromPeer = fromPipe;
    }
  }
  if (int edge = ResolveDockRightEdge(); edge > 0) return edge;
  if (int published = ReadPublishedDockRightEdge(); published > 0) return published;
  return Wh_GetIntValue((L"lastRightMostEdgeTray_" + GetMonitorName(monitor)).c_str(), -1);
}

int ComputeFlyoutTargetX(HMONITOR monitor, int anchorEdgeDip, int flyoutWidthPx, bool alignInner) {
  UINT dpiX = 96, dpiY = 96;
  GetDpiForMonitor(monitor, MDT_DEFAULT, &dpiX, &dpiY);
  const float scale = dpiX / 96.0f;
  int x = static_cast<int>(anchorEdgeDip * scale -
                           (alignInner ? static_cast<float>(flyoutWidthPx) : flyoutWidthPx * 0.5f));
  MONITORINFO mi{sizeof(mi)};
  if (GetMonitorInfoW(monitor, &mi)) {
    const int minX = static_cast<int>(mi.rcMonitor.left);
    const int maxX = static_cast<int>(mi.rcMonitor.right - flyoutWidthPx);
    x = std::clamp(x, minX, maxX);
  }
  return x;
}

bool SyncFlyoutWindowPosition(bool isNotificationCenter, bool restoreOriginal) {
  if ((!restoreOriginal && g_unloading) || !SetWindowPos_Original) return false;
  HWND& trackedWnd = isNotificationCenter ? g_notificationCenterWnd : g_controlCenterWnd;
  int& trackedOrigX = isNotificationCenter ? g_notificationCenterOriginalX : g_controlCenterOriginalX;
  bool& restorePending =
      isNotificationCenter ? g_notificationCenterRestorePending : g_controlCenterRestorePending;

  HWND hWnd = trackedWnd;
  if (restoreOriginal) {
    if (!hWnd || !IsWindow(hWnd) || (!isNotificationCenter && trackedOrigX < 0)) {
      trackedWnd = nullptr;
      trackedOrigX = -1;
      restorePending = false;
      return false;
    }
  } else if (!hWnd || !IsWindow(hWnd)) {
    hWnd = isNotificationCenter ? FindNotificationCenterWindow() : FindControlCenterWindow();
  }
  if (!hWnd) return false;

  RECT rect{};
  if (!GetWindowRect(hWnd, &rect)) return false;
  const int w = rect.right - rect.left;
  const int h = rect.bottom - rect.top;

  if (restoreOriginal) {
    const int restoreX = isNotificationCenter ? GetDefaultFlyoutRightAlignedX(hWnd, w) : trackedOrigX;
    if (rect.left != restoreX) {
      SetWindowPos_Original(hWnd, nullptr, restoreX, rect.top, w, h, SWP_NOZORDER | SWP_NOACTIVATE);
    }
    trackedWnd = nullptr;
    trackedOrigX = -1;
    restorePending = false;
    return true;
  }

  if (!isNotificationCenter && !g_cachedMoveFlyoutControlCenter.load()) return false;

  DWORD pid = 0;
  GetWindowThreadProcessId(hWnd, &pid);
  if (!pid) return false;
  WCHAR cls[256] = L"<unknown>";
  GetClassNameW(hWnd, cls, ARRAYSIZE(cls));
  const std::wstring proc = GetProcessExeName(pid);
  if (isNotificationCenter) {
    if (IsControlCenterWindowCandidate(hWnd, proc, cls, w) ||
        !IsNotificationCenterWindowCandidate(hWnd, proc, cls, rect.left, w, h)) {
      return false;
    }
  } else {
    if (IsNotificationCenterWindowCandidate(hWnd, proc, cls, rect.left, w, h) ||
        !IsControlCenterWindowCandidate(hWnd, proc, cls, w)) {
      return false;
    }
  }

  if (trackedWnd != hWnd || trackedOrigX < 0) {
    trackedWnd = hWnd;
    trackedOrigX = isNotificationCenter ? GetDefaultFlyoutRightAlignedX(hWnd, w) : rect.left;
  }

  HMONITOR monitor = MonitorFromWindow(hWnd, MONITOR_DEFAULTTONEAREST);
  const int anchor = ResolveFlyoutAnchorEdge(monitor, isNotificationCenter);
  if (anchor <= 0) return false;

  const int x = ComputeFlyoutTargetX(monitor, anchor, w, g_cachedAlignFlyoutInner.load());
  if (x != rect.left) {
    if (isNotificationCenter) g_lastAppliedNotificationCenterX = x;
    SetWindowPos_Original(hWnd, nullptr, x, rect.top, w, h, SWP_NOZORDER | SWP_NOACTIVATE);
  }
  return true;
}

bool SyncNotificationCenterWindowPosition(bool restoreOriginal) {
  return SyncFlyoutWindowPosition(true, restoreOriginal);
}

bool SyncControlCenterWindowPosition(bool restoreOriginal) {
  return SyncFlyoutWindowPosition(false, restoreOriginal);
}

bool IsWindowCloaked(HWND hWnd) {
  DWORD cloaked = 0;
  return SUCCEEDED(DwmGetWindowAttribute(hWnd, DWMWA_CLOAKED, &cloaked, sizeof(cloaked))) &&
         cloaked != 0;
}

BOOL WINAPI SetWindowPos_Hook(HWND hWnd, HWND hWndInsertAfter, int X, int Y, int cx, int cy,
                              UINT uFlags) {
  if (!hWnd || g_unloading) {
    return SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags);
  }
  const bool moveCC = g_cachedMoveFlyoutControlCenter.load(std::memory_order_relaxed);
  const bool moveNC = g_cachedMoveFlyoutNotificationCenter.load(std::memory_order_relaxed);
  if (!moveCC && !moveNC && !g_controlCenterRestorePending && !g_notificationCenterRestorePending) {
    return SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags);
  }
  WCHAR cls[64]{};
  if (!GetClassNameW(hWnd, cls, ARRAYSIZE(cls))) {
    return SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags);
  }
  const bool isCoreWin = (_wcsicmp(cls, L"Windows.UI.Core.CoreWindow") == 0);
  const bool isCtrlWin = !isCoreWin && (_wcsicmp(cls, L"ControlCenterWindow") == 0);
  if (!isCoreWin && !isCtrlWin) {
    return SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags);
  }
  DWORD pid = 0;
  if (!GetWindowThreadProcessId(hWnd, &pid)) {
    return SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags);
  }
  const std::wstring proc = GetProcessExeName(pid);
  const std::wstring clsStr(cls);
  RECT matchRect{};
  GetWindowRect(hWnd, &matchRect);
  const bool isNC =
      isCoreWin && _wcsicmp(proc.c_str(), L"ShellExperienceHost.exe") == 0 &&
      IsNotificationCenterWindowCandidate(hWnd, proc, clsStr, X, cx,
                                          matchRect.bottom - matchRect.top);
  const bool isCC = IsControlCenterWindowCandidate(hWnd, proc, clsStr, cx);
  if (!isNC && !isCC) {
    return SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags);
  }

  if (!moveNC && g_notificationCenterRestorePending && isNC) {
    X = GetDefaultFlyoutRightAlignedX(hWnd, cx);
    g_notificationCenterWnd = hWnd;
    g_notificationCenterOriginalX = -1;
    g_notificationCenterRestorePending = false;
    return SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags);
  }
  if (!moveCC && g_controlCenterRestorePending && isCC && g_controlCenterOriginalX >= 0) {
    X = g_controlCenterOriginalX;
    g_controlCenterWnd = hWnd;
    g_controlCenterRestorePending = false;
    return SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags);
  }

  const bool shouldMoveNC = kEnableFlyoutAlignment && moveNC && isNC && !IsWindowCloaked(hWnd);
  const bool shouldMoveCC = kEnableFlyoutAlignment && moveCC && isCC;
  if (shouldMoveNC && g_notificationCenterWnd == hWnd && X == g_lastAppliedNotificationCenterX) {
    return SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags);
  }
  if (shouldMoveNC || shouldMoveCC) {
    const int originalX = X;
    HMONITOR mon = MonitorFromWindow(hWnd, MONITOR_DEFAULTTONEAREST);
    const int anchor = ResolveFlyoutAnchorEdge(mon, false);
    if (anchor > 0) {
      X = ComputeFlyoutTargetX(mon, anchor, cx, g_cachedAlignFlyoutInner.load());
      if (shouldMoveNC) {
        if (g_notificationCenterWnd != hWnd || g_notificationCenterOriginalX < 0) {
          g_notificationCenterOriginalX = originalX;
        }
        g_notificationCenterWnd = hWnd;
        g_lastAppliedNotificationCenterX = X;  // Fixed ping-pong guard!
      } else {
        if (g_controlCenterWnd != hWnd || g_controlCenterOriginalX < 0) {
          g_controlCenterOriginalX = originalX;
        }
        g_controlCenterWnd = hWnd;
      }
    }
  }
  return SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags);
}

// ---------------------------------------------------------------------------
// Lifecycle: Init, AfterInit, BeforeUninit, Uninit
// ---------------------------------------------------------------------------
bool HookFlyoutDwmApi() {
  HMODULE dwm = LoadLibraryExW(L"dwmapi.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
  if (!dwm) return false;
  auto pFn = reinterpret_cast<decltype(&DwmSetWindowAttribute)>(
      GetProcAddress(dwm, "DwmSetWindowAttribute"));
  if (!pFn) return false;
  if (DwmSetWindowAttribute_Original) return true;
  return WindhawkUtils::Wh_SetFunctionHookT(pFn, DwmSetWindowAttribute_Hook,
                                            &DwmSetWindowAttribute_Original);
}

HMODULE g_preloadedModules[3];
void PreloadModulesInParallel() {
  struct Preload {
    PCWSTR name;
    DWORD flags;
  };
  static const Preload kModules[3] = {
      {L"user32.dll", 0},
      {L"taskbar.dll", LOAD_LIBRARY_SEARCH_SYSTEM32},
      {L"dwmapi.dll", LOAD_LIBRARY_SEARCH_SYSTEM32},
  };
  const int64_t start = NowMs();
  std::vector<std::thread> workers;
  workers.reserve(3);
  for (size_t i = 0; i < 3; ++i) {
    if (HMODULE loaded = GetModuleHandleW(kModules[i].name)) {
      g_preloadedModules[i] = loaded;
      continue;
    }
    try {
      workers.emplace_back([i] {
        g_preloadedModules[i] = LoadLibraryExW(kModules[i].name, nullptr, kModules[i].flags);
      });
    } catch (...) {
      g_preloadedModules[i] = LoadLibraryExW(kModules[i].name, nullptr, kModules[i].flags);
    }
  }
  for (auto& w : workers) {
    if (w.joinable()) w.join();
  }
  g_initPreloadMs = NowMs() - start;
}

BOOL Wh_ModInit() {
  g_initStartMs = NowMs();
  g_initPreloadMs = 0;
  g_initHooksDoneMs = 0;
  g_afterInitStartMs = 0;
  g_afterInitTbIconMs = 0;
  g_afterInitStartBtnMs = 0;
  g_initTimingLogged = false;
  if (IsExplorer()) PreloadModulesInParallel();

  if (HMODULE user32 = GetModuleHandleW(L"user32.dll") ? GetModuleHandleW(L"user32.dll")
                                                       : LoadLibraryW(L"user32.dll")) {
    if (auto pSwp = reinterpret_cast<SetWindowPos_t>(GetProcAddress(user32, "SetWindowPos"))) {
      WindhawkUtils::Wh_SetFunctionHookT(pSwp, SetWindowPos_Hook, &SetWindowPos_Original);
    }
  }
  if (!IsExplorer()) {
    g_PartialMode = true;
    LoadSettingsStartButtonPosition();
    RefreshCachedFlyoutSettings();
    if (_wcsicmp(GetCurrentExeName().c_str(), L"ShellExperienceHost.exe") == 0) {
      HookFlyoutDwmApi();
    }
    if (HMODULE startDocked = GetModuleHandleW(L"StartDocked.dll")) {
      WindhawkUtils::SYMBOL_HOOK hook[] = {
          {{LR"(private: void __cdecl StartDocked::StartSizingFrame::UpdateWindowRegion(class Windows::Foundation::Size))"},
           &StartDocked__StartSizingFrame_UpdateWindowRegion_WithArgs_Original,
           StartDocked__StartSizingFrame_UpdateWindowRegion_WithArgs_Hook}};
      return WindhawkUtils::HookSymbols(startDocked, hook, ARRAYSIZE(hook));
    }
    return TRUE;
  }
  g_unloading = false;
  const int64_t hooksStart = NowMs();
  if (!Wh_ModInitTBIconSize()) return FALSE;
  if (!Wh_ModInitStartButtonPosition()) return FALSE;
  g_initHooksDoneMs = NowMs() - hooksStart;
  return TRUE;
}

void CleanupXamlBindingsOnUiThread() {
  StopCoalesceTimer();
  StopRenderTicker();
  DetachLayoutProbe();
  UnbindTraySizeHandlers();
  UnbindTrayFrameCentered();
  for (auto& entry : g_taskbarStates) {
    entry.second.rigActive = false;  // Mutated strictly on UI thread (fixes race!).
    ClearClusterChildClips(entry.second);
    RestoreTaskbarHitRegion(entry.second.hitRgnHwnd, &entry.second);
  }
  if (g_uiTaskbarHwnd && IsWindow(g_uiTaskbarHwnd)) {
    SetWindowRgn(g_uiTaskbarHwnd, nullptr, TRUE);
  }
  AppendTextTrace(L"unload-clean: taskbar window region cleared");
  try {
    CleanupDebounce();
  } catch (...) {
  }
  AppendTextTrace(L"unload-clean: XAML bindings and timers complete");
}

void RestoreTrayHostTranslationXOnUiThread() {
  for (auto& entry : g_taskbarStates) {
    auto& state = entry.second;
    try {
      auto host = state.translatedTrayHost.get();
      if (!host || !state.trayNativeCaptured || !state.trayNativeStable) continue;
      const auto current = host.Translation();
      if (std::abs(current.x - state.appliedTrayTranslationX) > 0.5f) continue;
      auto restored = current;
      restored.x = state.nativeTrayTranslationX;
      restored.y = state.nativeTrayTranslationY;
      host.Translation(restored);
      const auto verified = host.Translation();
      if (utils::logging_enabled()) {
        const bool ok = std::abs(verified.x - restored.x) <= 0.01f &&
                        std::abs(verified.y - restored.y) <= 0.01f &&
                        std::abs(verified.z - restored.z) <= 0.01f;
        wchar_t line[300];
        swprintf_s(line,
                   L"unload-clean: tray.host TranslationX restore outcome=%s "
                   L"wrote=(%.2f,%.2f,%.2f) verified=(%.2f,%.2f,%.2f)",
                   ok ? L"OK" : L"FAIL", static_cast<double>(restored.x),
                   static_cast<double>(restored.y), static_cast<double>(restored.z),
                   static_cast<double>(verified.x), static_cast<double>(verified.y),
                   static_cast<double>(verified.z));
        AppendTextTrace(line);
      }
    } catch (...) {
    }
  }
}

void ReleaseUiOwnedReferencesOnUiThread() {
  RestoreTrayHostTranslationXOnUiThread();
  ClearXamlStyleCache();
  g_probeRoot = {};
  g_probeStart = {};
  g_taskbarStates.clear();
  g_uiDispatcherQueue = nullptr;
  g_uiTaskbarHwnd = nullptr;
  g_uiThreadId = 0;
  AppendTextTrace(L"unload-clean: UI-owned WinRT references released");
}

void SignalNonAppBarWorkersStop() {
  g_backgroundWorkersTerminal = true;
  SignalForceApplyWatcherStop();
  SignalStartupRetryStop();
  SignalFlyoutServicesStop();
  SignalTaskbarViewRetryStop();
}

void JoinNonAppBarWorkers() {
  JoinForceApplyWatcher();
  JoinStartupRetry();
  JoinFlyoutServicesForUnload();
  JoinTaskbarViewRetryThread();
}

void Wh_ModAfterInit() {
  g_afterInitStartMs = NowMs();
  if (g_PartialMode) {
    if constexpr (kEnableFlyoutAlignment) StartFlyoutWorker();
    LoadSettingsStartButtonPosition();
    RefreshCachedFlyoutSettings();
    g_lastRecordedStartMenuWidth =
        Wh_GetIntValue(L"lastRecordedStartMenuWidth", g_lastRecordedStartMenuWidth);
    if (g_cachedMoveFlyoutControlCenter.load()) SyncControlCenterWindowPosition(false);
    if (g_cachedMoveFlyoutNotificationCenter.load()) SyncNotificationCenterWindowPosition(false);
    return;
  }
  ResetGlobalVars();
  UpdateGlobalSettings();
  g_invalidateDimensions = true;
  g_forceApplyOnce = true;
  StartForceApplyWatcher();
  if constexpr (kEnableFlyoutAlignment) StartDockEdgePipeServer();

  const int64_t tTbStart = NowMs();
  Wh_ModAfterInitTBIconSize();
  g_afterInitTbIconMs = NowMs() - tTbStart;
  const int64_t tSbStart = NowMs();
  Wh_ModAfterInitStartButtonPosition();
  g_afterInitStartBtnMs = NowMs() - tSbStart;
  StartDockGapAppBar();

  if (utils::logging_enabled()) {
    wchar_t line[192];
    swprintf_s(line, L"after-init-timing: tbicon=%lldms startbtn=%lldms total_after=%lldms",
               static_cast<long long>(g_afterInitTbIconMs.load()),
               static_cast<long long>(g_afterInitStartBtnMs.load()),
               static_cast<long long>(NowMs() - g_afterInitStartMs.load()));
    AppendTextTrace(line);
  }
  if (g_applyStyleSuccessCount.load() == 0) {
    JoinStartupRetry();
    g_startupRetryStop = false;
    HANDLE stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_startupRetryStopEvent.store(stopEvent, std::memory_order_release);
    g_startupRetryThread = std::thread([stopEvent] {
      for (int attempt = 0; attempt < 60 && !g_startupRetryStop.load() && !g_unloading; ++attempt) {
        if (g_applyStyleSuccessCount.load() > 0) return;
        const DWORD delayMs = (attempt < 10) ? 25 : 100;
        if (stopEvent) WaitForSingleObject(stopEvent, delayMs);
        if (g_startupRetryStop.load() || g_unloading) return;
        if (HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd()) ApplySettings(hTaskbarWnd);
      }
    });
  }
}

void Wh_ModBeforeUninit() {
  const int64_t tBegin = NowMs();
  AppendTextTrace(L"unload: begin");
  g_unloading = true;
  SignalNonAppBarWorkersStop();
  if (g_PartialMode) {
    JoinFlyoutServicesForUnload();
    try {
      SyncControlCenterWindowPosition(true);
      SyncNotificationCenterWindowPosition(true);
    } catch (...) {
    }
    try {
      CleanupDebounce();
      StopCoalesceTimer();
    } catch (...) {
    }
    if (utils::logging_enabled()) {
      wchar_t timing[128];
      swprintf_s(timing, L"unload-timing: partial total=%lldms",
                 static_cast<long long>(NowMs() - tBegin));
      AppendTextTrace(timing);
    }
    AppendTextTrace(L"unload: partial mode done");
    return;
  }

  HWND uiWindow = g_uiTaskbarHwnd;
  const int64_t tUiCleanStart = NowMs();
  const bool cleanedOnUi =
      uiWindow && IsWindow(uiWindow) &&
      RunFromWindowThread(uiWindow, [](void*) { CleanupXamlBindingsOnUiThread(); }, nullptr);
  const int64_t uiCleanMs = NowMs() - tUiCleanStart;
  AppendTextTrace(cleanedOnUi ? L"unload-clean: synchronous XAML cleanup returned"
                              : L"unload-clean: no live XAML window; delegate cleanup skipped");

  const int64_t tJoinStart = NowMs();
  JoinNonAppBarWorkers();
  const int64_t joinFastMs = NowMs() - tJoinStart;

  const int64_t tRestoreStart = NowMs();
  try {
    Wh_ModBeforeUninitTBIconSize();
    Wh_ModBeforeUninitStartButtonPosition();
    SyncControlCenterWindowPosition(true);
    SyncNotificationCenterWindowPosition(true);
  } catch (...) {
  }
  const int64_t restoreMs = NowMs() - tRestoreStart;

  const int64_t tUndoStart = NowMs();
  RunUndoLogAndReleaseOnUiThread();
  const int64_t undoMs = NowMs() - tUndoStart;

  const int64_t tAbmStart = NowMs();
  JoinDockGapAppBar();
  const int64_t abmJoinMs = NowMs() - tAbmStart;
  AppendTextTrace(L"unload-clean: background workers stopped and joined");
  if (utils::logging_enabled()) {
    wchar_t timing[256];
    swprintf_s(timing,
               L"unload-timing: total=%lldms ui_clean=%lldms join_fast=%lldms restore=%lldms "
               L"undo_rel=%lldms abm_join=%lldms",
               static_cast<long long>(NowMs() - tBegin), static_cast<long long>(uiCleanMs),
               static_cast<long long>(joinFastMs), static_cast<long long>(restoreMs),
               static_cast<long long>(undoMs), static_cast<long long>(abmJoinMs));
    AppendTextTrace(timing);
  }
  AppendTextTrace(L"unload: done");
}

void Wh_ModUninit() {
  const int64_t tBegin = NowMs();
  AppendTextTrace(L"uninit: begin");
  if (g_undoUiTimedOut.load()) {
    AppendTextTrace(L"uninit: timeout failure path leaves pinned module intact");
    return;
  }
  if (!g_PartialMode) {
    Wh_ModUninitTBIconSize();
    Wh_ModUninitStartButtonPosition();
    ResetModRestoreState();
    ResetGlobalVars();
  }
  try {
    CleanupDebounce();
    StopCoalesceTimer();
  } catch (...) {
  }
  CloseDockEdgeMapping();
  g_pipeServerHandle = nullptr;
  if (g_flyoutSubclassedWnd) {
    try {
      RemoveWindowSubclass(g_flyoutSubclassedWnd, FlyoutEdgeSubclassProc, 1);
    } catch (...) {
    }
    g_flyoutSubclassedWnd = nullptr;
  }
  if (utils::logging_enabled()) {
    wchar_t timing[128];
    swprintf_s(timing, L"uninit-timing: total=%lldms", static_cast<long long>(NowMs() - tBegin));
    AppendTextTrace(timing);
  }
  AppendTextTrace(L"unload-clean: common teardown reached logger shutdown");
  utils::log_shutdown();
}
