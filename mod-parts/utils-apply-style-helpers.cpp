bool IsWeirdFrameworkElement(winrt::Windows::UI::Xaml::FrameworkElement const& element) {
  if (!element) return false;
  auto transform = element.TransformToVisual(nullptr);
  winrt::Windows::Foundation::Rect rect = transform.TransformBounds(
      winrt::Windows::Foundation::Rect(0, 0, element.ActualWidth(), element.ActualHeight()));
  return rect.X < 0 || rect.Y < 0;
}

std::atomic<int64_t> g_widgetsEnabledCacheMs{0};
std::atomic<int> g_widgetsEnabledCacheVal{-1};

void InvalidateTaskbarWidgetsEnabledCache() {
  g_widgetsEnabledCacheMs.store(0, std::memory_order_release);
}

bool IsTaskbarWidgetsEnabled() {
  const int64_t now = static_cast<int64_t>(GetTickCount64());
  const int cached = g_widgetsEnabledCacheVal.load(std::memory_order_acquire);
  if (cached >= 0 && now - g_widgetsEnabledCacheMs.load(std::memory_order_acquire) < 2000) {
    return cached != 0;
  }
  bool enabled = false;
  DWORD value = 0;
  DWORD size = sizeof(value);
  HKEY hKey = nullptr;
  if (RegOpenKeyExW(HKEY_CURRENT_USER,
                    L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Advanced",
                    0, KEY_READ, &hKey) == ERROR_SUCCESS) {
    if (RegQueryValueExW(hKey, L"TaskbarDa", nullptr, nullptr,
                         reinterpret_cast<LPBYTE>(&value), &size) == ERROR_SUCCESS) {
      enabled = (value == 1);
    }
    RegCloseKey(hKey);
  }
  g_widgetsEnabledCacheVal.store(enabled ? 1 : 0, std::memory_order_release);
  g_widgetsEnabledCacheMs.store(now, std::memory_order_release);
  return enabled;
}
