//------- source: mod-parts/win-dock-mod-header.txt | upstream: no (generated header: README + mod settings substituted) -------
// ==WindhawkMod==
// @id              taskbar-dock-like
// @name            WinDock (taskbar as a dock) for Windows 11
// @description     Centers and floats the taskbar, moves the system tray next to the task area, and serves as an all-in-one, one-click mod to transform the taskbar into a macOS-style dock. Based on m417z's code. For Windows 11.
// @version         1.4.251
// @author          DarkionAvey
// @github          https://github.com/DarkionAvey/windhawk-taskbar-centered-condensed
// @include         explorer.exe
// @include         StartMenuExperienceHost.exe
// @include         ShellHost.exe
// @include         ShellExperienceHost.exe
// @architecture    x86-64
// @compilerOptions -ldwmapi -lole32 -loleaut32 -lruntimeobject -lshcore -lcomctl32 -lversion -ladvapi32 -luiautomationcore -lshell32 -lgdi32 -Wl,--export-all-symbols
// ==/WindhawkMod==
// This mod is based on code released under the GNU General Public License v3.0.
// For bug reports and feedback:
// https://github.com/DarkionAvey/windhawk-taskbar-centered-condensed
// ==WindhawkModReadme==
/*
![Screenshot](https://github.com/DarkionAvey/windhawk-taskbar-centered-condensed/raw/main/screenshot.png)
# WinDock Windhawk Mod
Transform your Windows 11 taskbar into a smooth, MacOS-style dock — without losing any of the original functionality!
---
## 🚀 How to Install (Development Build)
⚠️ **Note:** Please disable any mods that affect taskbar height or taskbar icons—this mod already includes those
features.
1. [Install Windhawk](https://windhawk.net/) if you haven't already.
2. Copy the contents of [
   `assembled-mod.cpp`](https://raw.githubusercontent.com/DarkionAvey/windhawk-taskbar-centered-condensed/main/assembled-mod.cpp)
   to your clipboard.
3. Open **WindHawk** and navigate to: `Explore` → `Create a new mod`.
4. Press `Ctrl+A` to select all, then `Ctrl+V` to paste.
5. Click **Compile Mod** button on the top left corner.
6. Change the mod's settings to fit your preference.
7. If your explorer.exe is not responding, disable the mod from Windhawk, open task manager, restart explorer.exe, wait
   for the default taskbar to appear, then apply WinDock.
---
## 🛠 Source Code
The actual mod code is split into files under [
`mod-parts/`](https://github.com/DarkionAvey/windhawk-taskbar-centered-condensed/blob/main/mod-parts/), which are later merged together using a Python script.
❗ **Do not edit `assembled-mod.cpp` manually**, as any changes will be overwritten in the next build cycle. Instead,
modify the source files in the `mod-parts` directory.
---
## 🛣️ To-do
1. Proper unloading
2. Fix overflowing
---
## 🙌 Credits
Huge thanks to these awesome developers who made this mod possible -- your contributions to modding Windows are truly appreciated!:
- [`Michael Maltsev (m417z)`](https://github.com/m417z)
- [`Valentin Radu (valinet)`](https://github.com/valinet)
---
## 🔥 Recommended Mods
- [Smart Auto Hide for Taskbar](https://windhawk.net/mods/taskbar-auto-hide-when-maximized)
- [Taskbar Auto-Hide Speed/Frame Rate](https://windhawk.net/mods/taskbar-auto-hide-speed)
- [Show All Tray Icons](https://windhawk.net/mods/taskbar-notification-icons-show-all)
---
# Options
| Property | Name | Description | Accepted values |
| --- | --- | --- | --- |
| `TaskbarHeight` | Taskbar height | Set the height of the taskbar (Default is 74) | Non-negative integer |
| `TaskbarIconSize` | Taskbar icon size | Set the width and height of taskbar icons (Default is 42) | Non-negative integer |
| `TaskbarButtonSize` | Taskbar button size | Set the size (width and height) of taskbar buttons (Default is 74) | Non-negative integer |
| `IconSizeSmall` | Small taskbar icon size | Icon size used for the small taskbar mode (Default is 16) | Non-negative integer |
| `TaskbarButtonWidthSmall` | Small taskbar button size | Button width used for the small taskbar mode (Default is 32) | Non-negative integer |
| `TaskbarOffsetY` | Taskbar vertical offset | Move the taskbar up or down. Padding of the same value is applied to the top (Default is 6) | Non-negative integer |
| `TrayTaskGap` | Tray task gap | Adjust the space between the task area and the tray area (Default is 10) | Non-negative integer |
| `TaskbarBackgroundHorizontalPadding` | Taskbar background horizontal padding | Set the horizontal padding on both sides of the taskbar background (Default is 2) | Non-negative integer |
| `FullWidthTaskbarBackground` | Full-width taskbar background | When enabled, the taskbar background fills the entire width of the screen, similar to the default Windows behavior (Default is off) | Boolean (true/false) |
| `IgnoreShowDesktopButton` | Ignore "Show Desktop" button | When enabled, the "Show Desktop" button is ignored in width calculations (Default is off) | Boolean (true/false) |
| `TaskbarCornerRadius` | Taskbar corner radius | Controls how rounded the taskbar corners appear (Default is 22) | Non-negative integer |
| `TaskButtonCornerRadius` | Task button corner radius | Controls how rounded the corners of individual task buttons are (Default is 16) | Non-negative integer |
| `FlatTaskbarBottomCorners` | Flat bottom corners | When enabled, the bottom corners of the taskbar will be squared and the taskbar will dock to the screen edge. This overrides the taskbar offset; this is always on with the full-width taskbar background option (Default is off) | Boolean (true/false) |
| `CustomizeTaskbarBackground` | Stylize the taskbar background | When enabled, the taskbar background will be changed to acrylic blur. Disable this option if you are using other mods that change the taskbar background. You may need to restart explorer.exe to restore the default taskbar background (Default is on) | Boolean (true/false) |
| `TaskbarBackgroundOpacity` | Background opacity | Adjust the opacity of the taskbar background. 0 = fully transparent, 100 = fully opaque (Default is 100) | Non-negative integer |
| `TaskbarBackgroundTint` | Background tint | Modify the taskbar tint level. Higher values = more tint. Range 0-100 (Default is 0) | Non-negative integer |
| `TaskbarBackgroundLuminosity` | Background luminosity | Adjust luminosity of the taskbar background. Higher values = more opaque, lower values = more glass-like. Range 0-100 (Default is 30) | Non-negative integer |
| `TaskbarBorderOpacity` | Border opacity | Set the opacity of the taskbar border, as well as the app dividers. Range 0-100 (Default is 20) | Non-negative integer |
| `TaskbarBorderColorHex` | Border color (HEX) | Set the color of the taskbar border and app dividers, Hex color as `#RRGGBB` (Default is `#ffffff`) | string hex color |
| `TaskbarBorderThickness` | Taskbar border thickness scale (%) | Set the scale of the taskbar border. Range 0-100 (Default is 8) | unsigned int percentage |
| `AppsDividerThickness` | Apps divider thickness scale (%) | Set the thickness scale of the taskbar dividers. Range 0-100 (Default is 8) | unsigned int percentage |
| `AppsDividerVerticalScale` | Apps divider vertical scale (%) | Set the vertical scale of the taskbar dividers. Range 0-100 (Default is 40) | unsigned int percentage |
| `AppsDividerAlignment` | Choose the side on which the app dividers should appear |  |  |
| `DividedAppNames` | App names for divider placement | Type partial app names where you'd like a divider to appear. Use ; to separate multiple entries (e.g., Steam; Notepad\+\+; Settings). Case-insensitive and supports regex. | string regex |
| `TrayAreaDivider` | Tray area divider | When enabled, the tray area will be separated by a divider (Default is on) | Boolean (true/false) |
| `StyleTrayArea` | Modify the tray area appearance | When enabled, the options for tray icon size will take effect (Default is off) | Boolean (true/false) |
| `TrayIconSize` | Tray icon size | Set the width and height of tray icons. Minimum is 15. (Default is 15) | Non-negative integer |
| `TrayButtonSize` | Tray button size | Set the size (width and height) of tray buttons. Minimum is 20. (Default is 30) | Non-negative integer |
| `WidgetLeftmost` | Place widget on leftmost side | When enabled, the taskbar widget is moved to the leftmost side instead of its default position | Boolean (true/false) |
| `PinStartButtonLeft` | Keep the start button at the dock's leading edge | The dock places the start button as its own section at the front of the cluster. Turn this on to exercise that path even when the shell does not pin the button itself; the button is never left outside the pill. | Boolean (true/false) |
| `MoveFlyoutStartMenu` | Move Start Menu with Taskbar | When enabled, the Start and Search menus are moved to align with taskbar size and location (Default is on). | Boolean (true/false) |
| `MoveFlyoutControlCenter` | Move Control Center with Taskbar | When enabled, the Control Center is moved to align with taskbar size and location (Default is on). | Boolean (true/false) |
| `otherSystemButtonsOnTheLeft` | Move other system buttons to the left | "In addition to the Start button, also move the search and task view buttons to the left, keeping only the app icons centered" | Boolean (true/false) |
| `searchMenuPositionInAllCases` | Position the search menu in all cases | "By default the search menu is only repositioned when opened from the Start menu; enable to reposition it in all cases" | Boolean (true/false) |
| `MoveFlyoutNotificationCenter` | Move Notification Center with Taskbar | When enabled, the Notification Center is moved to align with taskbar size and location (Default is on). | Boolean (true/false) |
| `AlignFlyoutInner` | Align flyout windows to the inside of the taskbar | When enabled, the flyout windows will be aligned within the bounds of the taskbar. When off, they will be 50% inside the taskbar bounds (Default is on). | Boolean (true/false) |
*/
// ==/WindhawkModReadme==
// ==WindhawkModSettings==
/*
- TaskbarHeight: 74
  $name: Taskbar height
  $description: Set the height of the taskbar (Default is 74)
- TaskbarIconSize: 42
  $name: Taskbar icon size
  $description: Set the width and height of taskbar icons (Default is 42)
- TaskbarButtonSize: 74
  $name: Taskbar button size
  $description: Set the size (width and height) of taskbar buttons (Default is 74)
- IconSizeSmall: 16
  $name: Small taskbar icon size
  $description: Icon size used for the small taskbar mode (Default is 16)
- TaskbarButtonWidthSmall: 32
  $name: Small taskbar button size
  $description: Button width used for the small taskbar mode (Default is 32)
- TaskbarOffsetY: 6
  $name: Taskbar vertical offset
  $description: Move the taskbar up or down. Padding of the same value is applied to the top (Default is 6)
- TrayTaskGap: 10
  $name: Tray task gap
  $description: Adjust the space between the task area and the tray area (Default is 10)
- TaskbarBackgroundHorizontalPadding: 2
  $name: Taskbar background horizontal padding
  $description: Set the horizontal padding on both sides of the taskbar background (Default is 2)
- FullWidthTaskbarBackground: false
  $name: Full-width taskbar background
  $description: When enabled, the taskbar background fills the entire width of the screen, similar to the default Windows behavior (Default is off)
- IgnoreShowDesktopButton: false
  $name: Ignore "Show Desktop" button
  $description: When enabled, the "Show Desktop" button is ignored in width calculations (Default is off)
- TaskbarCornerRadius: 22
  $name: Taskbar corner radius
  $description: Controls how rounded the taskbar corners appear (Default is 22)
- TaskButtonCornerRadius: 16
  $name: Task button corner radius
  $description: Controls how rounded the corners of individual task buttons are (Default is 16)
- FlatTaskbarBottomCorners: false
  $name: Flat bottom corners
  $description: When enabled, the bottom corners of the taskbar will be squared and the taskbar will dock to the screen edge. This overrides the taskbar offset; this is always on with the full-width taskbar background option (Default is off)
- CustomizeTaskbarBackground: true
  $name: Stylize the taskbar background
  $description: When enabled, the taskbar background will be changed to acrylic blur. Disable this option if you are using other mods that change the taskbar background. You may need to restart explorer.exe to restore the default taskbar background (Default is on)
- TaskbarBackgroundOpacity: 100
  $name: Background opacity
  $description: Adjust the opacity of the taskbar background. 0 = fully transparent, 100 = fully opaque (Default is 100)
- TaskbarBackgroundTint: 0
  $name: Background tint
  $description: Modify the taskbar tint level. Higher values = more tint. Range 0-100 (Default is 0)
- TaskbarBackgroundLuminosity: 30
  $name: Background luminosity
  $description: Adjust luminosity of the taskbar background. Higher values = more opaque, lower values = more glass-like. Range 0-100 (Default is 30)
- TaskbarBorderOpacity: 20
  $name: Border opacity
  $description: Set the opacity of the taskbar border, as well as the app dividers. Range 0-100 (Default is 20)
- TaskbarBorderColorHex: "#ffffff"
  $name: Border color (HEX)
  $description: Set the color of the taskbar border and app dividers, Hex color as `#RRGGBB` (Default is `#ffffff`)
- TaskbarBorderThickness: 8
  $name: Taskbar border thickness scale (%)
  $description: Set the scale of the taskbar border. Range 0-100 (Default is 8)
- AppsDividerThickness: 8
  $name: Apps divider thickness scale (%)
  $description: Set the thickness scale of the taskbar dividers. Range 0-100 (Default is 8)
- AppsDividerVerticalScale: 40
  $name: Apps divider vertical scale (%)
  $description: Set the vertical scale of the taskbar dividers. Range 0-100 (Default is 40)
- AppsDividerAlignment: ""
  $name: Choose the side on which the app dividers should appear
  $options:
  - left: Left side
  - right: Right side
- DividedAppNames: ""
  $name: App names for divider placement
  $description: Type partial app names where you'd like a divider to appear. Use ; to separate multiple entries (e.g., Steam; Notepad\+\+; Settings). Case-insensitive and supports regex.
- TrayAreaDivider: true
  $name: Tray area divider
  $description: When enabled, the tray area will be separated by a divider (Default is on)
- StyleTrayArea: false
  $name: Modify the tray area appearance
  $description: When enabled, the options for tray icon size will take effect (Default is off)
- TrayIconSize: 15
  $name: Tray icon size
  $description: Set the width and height of tray icons. Minimum is 15. (Default is 15)
- TrayButtonSize: 30
  $name: Tray button size
  $description: Set the size (width and height) of tray buttons. Minimum is 20. (Default is 30)
- WidgetLeftmost: false
  $name: Place widget on leftmost side
  $description: When enabled, the taskbar widget is moved to the leftmost side instead of its default position
- PinStartButtonLeft: false
  $name: Keep the start button at the dock's leading edge
  $description: The dock places the start button as its own section at the front of the cluster. Turn this on to exercise that path even when the shell does not pin the button itself; the button is never left outside the pill.
- MoveFlyoutStartMenu: true
  $name: Move Start Menu with Taskbar
  $description: When enabled, the Start and Search menus are moved to align with taskbar size and location (Default is on).
- MoveFlyoutControlCenter: true
  $name: Move Control Center with Taskbar
  $description: When enabled, the Control Center is moved to align with taskbar size and location (Default is on).
- otherSystemButtonsOnTheLeft: false
  $name: Move other system buttons to the left
  $description: "In addition to the Start button, also move the search and task view buttons to the left, keeping only the app icons centered"
- searchMenuPositionInAllCases: false
  $name: Position the search menu in all cases
  $description: "By default the search menu is only repositioned when opened from the Start menu; enable to reposition it in all cases"
- MoveFlyoutNotificationCenter: true
  $name: Move Notification Center with Taskbar
  $description: When enabled, the Notification Center is moved to align with taskbar size and location (Default is on).
- AlignFlyoutInner: true
  $name: Align flyout windows to the inside of the taskbar
  $description: When enabled, the flyout windows will be aligned within the bounds of the taskbar. When off, they will be 50% inside the taskbar bounds (Default is on).
*/
// ==/WindhawkModSettings==
//------- end: mod-parts/win-dock-mod-header.txt -------
//------- source: dependencies/modified-dependencies/a_taskbar-icon-size.wh.cpp | upstream: yes (upstream source + dependencies/patches/a_taskbar-icon-size.wh.cpp.patch) -------
////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////
////  .___________..______    __    ______   ______   .__   __.      _______. __   ________   _______   ////
////  |           ||   _  \  |  |  /      | /  __  \  |  \ |  |     /       ||  | |       /  |   ____|  ////
////  `---|  |----`|  |_)  | |  | |  ,----'|  |  |  | |   \|  |    |   (----`|  | `---/  /   |  |__     ////
////      |  |     |   _  <  |  | |  |     |  |  |  | |  . `  |     \   \    |  |    /  /    |   __|    ////
////      |  |     |  |_)  | |  | |  `----.|  `--'  | |  |\   | .----)   |   |  |   /  /----.|  |____   ////
////      |__|     |______/  |__|  \______| \______/  |__| \__| |_______/    |__|  /________||_______|  ////
////                                                                                                    ////
////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////
#include <windhawk_utils.h>

#undef GetCurrentTime

#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Media.h>

#include <atomic>
#include <cmath>
#include <functional>
#include <limits>
#include <mutex>
#include <optional>
#include <regex>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

using namespace winrt::Windows::UI::Xaml;

struct {
    int taskbarHeight;
    int iconSize;
    int taskbarButtonWidth;
    int iconSizeSmall;
    int taskbarButtonWidthSmall;
} g_settings_tbiconsize;

std::atomic<bool> g_systemTrayModuleHooked;
std::atomic<bool> g_taskbarViewDllLoadedTBIconSize;
std::atomic<bool> g_searchUxUiDllLoaded;
std::atomic<bool> g_applyingSettings;
std::atomic<bool> g_pendingMeasureOverride;
std::atomic<HANDLE> g_measureOverrideDoneEvent{nullptr};
std::atomic<bool> g_unifiedTaskbarDllHooked{false};
void* g_experienceToggleButton_UpdateButtonPadding_Addr = nullptr;
std::atomic<int64_t> g_lastHandleSettingOrigMs{0};
std::atomic<int64_t> g_lastStuckTrayChangeMs{0};
std::atomic<HWND> g_cachedPrimaryTaskbarWnd{nullptr};
std::atomic<void*> g_trayUIInstance{nullptr};
std::atomic<void*> g_trayUISettingChangeHwnd{nullptr};
void AppendTextTrace(PCWSTR text);
using RunFromWindowThreadProc_t = void(WINAPI*)(void* parameter);
bool RunFromWindowThread(HWND hWnd,
                         RunFromWindowThreadProc_t proc,
                         void* procParam);

extern std::atomic<bool> g_taskbarViewDllLoadedStartButtonPosition;
void AppendTaskbarDllHooksStartButtonPosition(
    std::vector<WindhawkUtils::SYMBOL_HOOK>& hooks);
void AppendTaskbarViewDllHooksStartButtonPosition(
    std::vector<WindhawkUtils::SYMBOL_HOOK>& hooks);
void PostHookTaskbarViewDllSymbolsStartButtonPosition();

HANDLE EnsureMeasureOverrideDoneEvent() {
    HANDLE ev = g_measureOverrideDoneEvent.load(std::memory_order_acquire);
    if (!ev) {
        HANDLE created = CreateEventW(nullptr, TRUE, FALSE, nullptr);
        if (created) {
            HANDLE expected = nullptr;
            if (!g_measureOverrideDoneEvent.compare_exchange_strong(
                    expected, created, std::memory_order_acq_rel)) {
                CloseHandle(created);
                ev = expected;
            } else {
                ev = created;
            }
        }
    }
    return ev;
}

void WaitForPendingMeasureOverride(DWORD timeoutMs) {
    const ULONGLONG deadline = GetTickCount64() + timeoutMs;
    HANDLE ev = g_measureOverrideDoneEvent.load(std::memory_order_acquire);
    while (g_pendingMeasureOverride.load(std::memory_order_acquire)) {
        const ULONGLONG now = GetTickCount64();
        if (now >= deadline) {
            break;
        }
        const DWORD remaining = static_cast<DWORD>(deadline - now);
        if (ev) {
            WaitForSingleObject(ev, remaining < 50 ? remaining : 50);
        } else {
            Sleep(1);
        }
    }
}

std::atomic<bool> g_unloading;
std::atomic<int> g_hookCallCounter;

bool g_hasDynamicIconScaling;
std::atomic<bool> g_smallIconSize;
int g_originalTaskbarHeight;
int g_taskbarHeight;
std::atomic<DWORD> g_shellIconLoaderV2_LoadAsyncIcon__ResumeCoro_ThreadId;
bool g_inSystemTrayController_UpdateFrameSize;
bool g_taskbarButtonWidthCustomized;

double* double_48_value_Original;

typedef enum MONITOR_DPI_TYPE {
    MDT_EFFECTIVE_DPI = 0,
    MDT_ANGULAR_DPI = 1,
    MDT_RAW_DPI = 2,
    MDT_DEFAULT = MDT_EFFECTIVE_DPI
} MONITOR_DPI_TYPE;

// Single-clock dock state (Card 48): all horizontal carriers are driven from the pill's
// rigFrom*/rigTo*/rigStartMs/rigDurMs timeline on CompositionTarget::Rendering.
struct TaskbarState {
  std::chrono::steady_clock::time_point lastApplyStyleTime{};
  unsigned int lastChildrenWidthTaskbar{0};
  unsigned int lastTrayFrameWidth{0};
  float lastTargetWidth{0};
  bool wasOverflowing{false};
  float lastRootWidth{0.0f};
  float lastLeftMostEdgeTray{0};
  int lastRightMostEdgeTray{0};
  double pendingDockWidth{0.0};
  std::chrono::steady_clock::time_point pendingDockSince{};
  int lastAppliedWidgetLeftmost{-1};

  // Tray host Translation & detached paint surface RenderTransform Y.
  winrt::weak_ref<FrameworkElement> translatedTrayHost;
  float nativeTrayTranslationX{0};
  float nativeTrayTranslationY{0};
  float nativeTrayTranslationZ{0};
  bool trayNativeCaptured{false};
  bool trayNativeStable{false};
  float appliedTrayTranslationX{0};
  float trayPaintedInset{0};
  double lastMeasuredClusterWidth{0.0};

  // R27 vertical carrier targets measured on ApplyStyle.
  bool vAlignValid{false};
  double vAlignTargetRepeaterY{0.0};
  double vAlignTargetWidgetY{0.0};
  double vAlignTargetTrayGridY{0.0};
  double vAlignTargetTrayHostY{0.0};

  // Single clock (rig) state.
  bool rigActive{false};
  int rigSegId{0};
  int64_t rigStartMs{0};
  bool rigStartPending{false};
  int64_t rigDurMs{0};
  double rigFromLeft{0.0}, rigToLeft{0.0};
  double rigFromWidth{0.0}, rigToWidth{0.0};
  double rigFromPadding{0.0}, rigToPadding{0.0};
  double rigFromWidgetWidth{0.0}, rigToWidgetWidth{0.0};
  double rigFromWidgetGap{0.0}, rigToWidgetGap{0.0};
  double rigFromClusterWidth{0.0}, rigToClusterWidth{0.0};
  double rigFromClusterGap{0.0}, rigToClusterGap{0.0};
  double rigFromTrayWidth{0.0}, rigToTrayWidth{0.0};
  bool rigToWidgetLeftmost{false};
  bool rigToWidgetPresent{false};
  bool rigPending{false};
  double rigPendLeft{0.0}, rigPendWidth{0.0}, rigPendPadding{0.0}, rigPendWidgetWidth{0.0};
  double rigPendWidgetGap{0.0}, rigPendClusterWidth{0.0}, rigPendClusterGap{0.0}, rigPendTrayWidth{0.0};
  bool rigPendWidgetLeftmost{false};
  bool rigPendWidgetPresent{false};
  int rigHoldApplies{0};
  int rigSkipApplies{0};
  int64_t rigLastRenderMs{0};

  // Weak references to live XAML elements driven by the rig.
  winrt::weak_ref<FrameworkElement> traceStartButton;
  winrt::weak_ref<FrameworkElement> traceRoot;
  winrt::weak_ref<FrameworkElement> traceWidgetPanel;
  winrt::weak_ref<FrameworkElement> traceWidgetHost;
  winrt::weak_ref<FrameworkElement> traceRootGrid;
  winrt::weak_ref<FrameworkElement> traceBackgroundFill;
  winrt::weak_ref<FrameworkElement> slideRepeater;
  winrt::weak_ref<FrameworkElement> slideTrayFrame;
  winrt::weak_ref<FrameworkElement> slideTrayHost;
  winrt::weak_ref<FrameworkElement> slideTrayGrid;
  winrt::weak_ref<FrameworkElement> clusterWidgetButton;
  winrt::weak_ref<FrameworkElement> clusterTrayFrame;
  winrt::weak_ref<FrameworkElement> clusterExcludeButton;

  // Per-child horizontal tracking & overflow clip (preserves entrance/exit animations and R22).
  struct ClusterChildTrack {
    double lastActualX{0.0};
    double lastScreenX{0.0};
    bool settledLive{false};
    bool exiting{false};
    double exitScreenX{0.0};
    int64_t exitStartMs{0};
    bool clipped{false};
    winrt::weak_ref<FrameworkElement> element;
    winrt::Windows::UI::Composition::CompositionClip savedClip{nullptr};
    void* ownedClipAbi{nullptr};
  };
  std::unordered_map<void*, ClusterChildTrack> clusterChildTracks;
  std::unordered_map<void*, bool> ownedClipAbis;
  bool hasClippedClusterChild{false};

  // Styling generation cache: skip redundant XAML/Compositor writes on unchanged elements.
  std::unordered_map<void*, uint64_t> styledElementGen;
  std::unordered_map<void*, bool> dividerAttached;
  uint64_t acrylicAppliedGen{0};

  // Reused pill compositor objects.
  winrt::Windows::UI::Composition::CompositionRoundedRectangleGeometry pillGeometry{nullptr};
  winrt::Windows::UI::Composition::CompositionRoundedRectangleGeometry pillBorderGeometry{nullptr};
  winrt::Windows::UI::Composition::ShapeVisual pillShapeVisual{nullptr};
  float pillCornerRadius{-1.0f};
  float pillBorderThickness{-1.0f};

  // Taskbar hit-test window region matching the drawn pill.
  HWND hitRgnHwnd{nullptr};
  bool hitRgnApplied{false};
  RECT hitRgnRect{};
  int hitRgnDiam{0};
  double pillLocalTopDip{0.0};
};
static std::unordered_map<std::wstring, TaskbarState> g_taskbarStates;

struct {
  int userDefinedTrayTaskGap;
  int userDefinedTaskbarBackgroundHorizontalPadding;
  unsigned int userDefinedTaskbarOffsetY;
  unsigned int userDefinedTaskbarHeight;
  unsigned int userDefinedTaskbarIconSize;
  unsigned int userDefinedTrayIconSize;
  unsigned int userDefinedTaskbarButtonSize;
  unsigned int userDefinedTrayButtonSize;
  float userDefinedTaskbarCornerRadius;
  unsigned int userDefinedTaskButtonCornerRadius;
  bool userDefinedFlatTaskbarBottomCorners;
  unsigned int userDefinedTaskbarBackgroundOpacity;
  unsigned int userDefinedTaskbarBackgroundTint;
  unsigned int userDefinedTaskbarBackgroundLuminosity;
  uint8_t userDefinedTaskbarBorderOpacity;
  double userDefinedTaskbarBorderThickness;
  bool userDefinedFullWidthTaskbarBackground;
  bool userDefinedIgnoreShowDesktopButton;
  bool userDefinedStyleTrayArea;
  bool userDefinedWidgetLeftmost = false;
  // Treat the start button as its own dock section (and keep it inside the pill when the shell
  // pins it to the taskbar's left edge).
  bool userDefinedPinStartButtonLeft = false;
  bool userDefinedTrayAreaDivider;
  unsigned int borderColorR, borderColorG, borderColorB;
  std::vector<std::wstring> userDefinedDividedAppNames;
  bool userDefinedAlignFlyoutInner;
  bool userDefinedCustomizeTaskbarBackground;
  double userDefinedAppsDividerThickness;
  float userDefinedAppsDividerVerticalScale{0.7};
  bool userDefinedDividerLeftAligned=false;
  uint64_t settingsGeneration{0};
} g_settings;

void ApplySettingsDebounced(int delayMs);
void ApplySettingsDebounced();
void ApplySettingsFromTaskbarThreadIfRequired();
bool g_invalidateDimensions =true;
int g_lastRecordedStartMenuWidth=670;
std::atomic<bool> g_already_requested_debounce_initializing = false;
STDAPI GetDpiForMonitor(HMONITOR hmonitor, MONITOR_DPI_TYPE dpiType, UINT* dpiX, UINT* dpiY);

#include <Windows.h>
bool IsStartMenuOrbLeftAligned() {
    DWORD value = 0;
    DWORD size = sizeof(value);
    HKEY hKey;
    if (RegOpenKeyExW(HKEY_CURRENT_USER,
                     LR"(Software\Microsoft\Windows\CurrentVersion\Explorer\Advanced)",
                      0, KEY_READ, &hKey) == ERROR_SUCCESS) {
        if (RegQueryValueExW(hKey, L"TaskbarAl", nullptr, nullptr,
                             reinterpret_cast<LPBYTE>(&value), &size) == ERROR_SUCCESS) {
            RegCloseKey(hKey);
            return value == 0;
        }
        RegCloseKey(hKey);
    }
    return false;
}

        std::wstring GetMonitorName(HMONITOR monitor) {
            MONITORINFOEX monitorInfo = {};
            monitorInfo.cbSize = sizeof(MONITORINFOEX);
            if (monitor && GetMonitorInfo(monitor, &monitorInfo)) {
                return std::wstring(monitorInfo.szDevice);
            }
            return L"default";
        }
        std::wstring GetMonitorName(HWND hwnd) {
            HMONITOR monitor = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);
            return GetMonitorName(monitor);
        }


STDAPI GetDpiForMonitor(HMONITOR hmonitor,
                        MONITOR_DPI_TYPE dpiType,
                        UINT* dpiX,
                        UINT* dpiY);

size_t OffsetFromAssemblyRegex(void* func,
                               size_t defValue,
                               std::regex regex,
                               int limit = 30) {
    BYTE* p = (BYTE*)func;
    for (int i = 0; i < limit; i++) {
        WH_DISASM_RESULT result;
        if (!Wh_Disasm(p, &result)) {
            break;
        }

        p += result.length;

        std::string_view s = result.text;
        if (s == "ret") {
            break;
        }

        std::match_results<std::string_view::const_iterator> match;
        if (std::regex_match(s.begin(), s.end(), match, regex)) {
            // Wh_Log(L"%S", result.text);
            return std::stoull(match[1], nullptr, 16);
        }
    }

    Wh_Log(L"Failed for %p", func);
    return defValue;
}

std::optional<bool> IsOsFeatureEnabled(UINT32 featureId) {
    enum FEATURE_ENABLED_STATE {
        FEATURE_ENABLED_STATE_DEFAULT = 0,
        FEATURE_ENABLED_STATE_DISABLED = 1,
        FEATURE_ENABLED_STATE_ENABLED = 2,
    };

#pragma pack(push, 1)
    struct RTL_FEATURE_CONFIGURATION {
        unsigned int featureId;
        unsigned __int32 group : 4;
        FEATURE_ENABLED_STATE enabledState : 2;
        unsigned __int32 enabledStateOptions : 1;
        unsigned __int32 unused1 : 1;
        unsigned __int32 variant : 6;
        unsigned __int32 variantPayloadKind : 2;
        unsigned __int32 unused2 : 16;
        unsigned int payload;
    };
#pragma pack(pop)

    using RtlQueryFeatureConfiguration_t =
        int(NTAPI*)(UINT32, int, INT64*, RTL_FEATURE_CONFIGURATION*);
    static RtlQueryFeatureConfiguration_t pRtlQueryFeatureConfiguration = []() {
        HMODULE hNtDll = GetModuleHandle(L"ntdll.dll");
        return hNtDll ? (RtlQueryFeatureConfiguration_t)GetProcAddress(
                            hNtDll, "RtlQueryFeatureConfiguration")
                      : nullptr;
    }();

    if (!pRtlQueryFeatureConfiguration) {
        Wh_Log(L"RtlQueryFeatureConfiguration not found");
        return std::nullopt;
    }

    RTL_FEATURE_CONFIGURATION feature = {0};
    INT64 changeStamp = 0;
    HRESULT hr =
        pRtlQueryFeatureConfiguration(featureId, 1, &changeStamp, &feature);
    if (SUCCEEDED(hr)) {
        Wh_Log(L"RtlQueryFeatureConfiguration result for %u: %d", featureId,
               feature.enabledState);

        switch (feature.enabledState) {
            case FEATURE_ENABLED_STATE_DISABLED:
                return false;
            case FEATURE_ENABLED_STATE_ENABLED:
                return true;
            case FEATURE_ENABLED_STATE_DEFAULT:
                return std::nullopt;
        }
    } else {
        Wh_Log(L"RtlQueryFeatureConfiguration error for %u: %08X", featureId,
               hr);
    }

    return std::nullopt;
}

FrameworkElement EnumChildElements(
    FrameworkElement element,
    std::function<bool(FrameworkElement)> enumCallback) {
    int childrenCount = Media::VisualTreeHelper::GetChildrenCount(element);

    for (int i = 0; i < childrenCount; i++) {
        auto child = Media::VisualTreeHelper::GetChild(element, i)
                         .try_as<FrameworkElement>();
        if (!child) {
            Wh_Log(L"Failed to get child %d of %d", i + 1, childrenCount);
            continue;
        }

        if (enumCallback(child)) {
            return child;
        }
    }

    return nullptr;
}

FrameworkElement FindChildByName(FrameworkElement element, PCWSTR name) {
    return EnumChildElements(element, [name](FrameworkElement child) {
        return child.Name() == name;
    });
}

FrameworkElement FindChildByClassName(FrameworkElement element,
                                      PCWSTR className) {
    return EnumChildElements(element, [className](FrameworkElement child) {
        return winrt::get_class_name(child) == className;
    });
}

bool IsVerticalTaskbar() {
    HWND hWnd = g_cachedPrimaryTaskbarWnd.load(std::memory_order_relaxed);
    if (!hWnd || !IsWindow(hWnd)) {
        HWND candidate = nullptr;
        const DWORD selfPid = GetCurrentProcessId();
        while ((candidate = FindWindowExW(nullptr, candidate, L"Shell_TrayWnd",
                                          nullptr)) != nullptr) {
            DWORD pid = 0;
            if (GetWindowThreadProcessId(candidate, &pid) && pid == selfPid) {
                hWnd = candidate;
                g_cachedPrimaryTaskbarWnd.store(hWnd,
                                                std::memory_order_relaxed);
                break;
            }
        }
    }
    if (hWnd) {
        RECT rc{};
        if (GetWindowRect(hWnd, &rc) && (rc.right - rc.left) > 0 &&
            (rc.bottom - rc.top) > 0) {
            return (rc.bottom - rc.top) > (rc.right - rc.left);
        }
    }

    APPBARDATA appBarData = {
        .cbSize = sizeof(APPBARDATA),
    };
    if (!SHAppBarMessage(ABM_GETTASKBARPOS, &appBarData)) {
        Wh_Log(L"SHAppBarMessage(ABM_GETTASKBARPOS) failed");
        return false;
    }

    return appBarData.uEdge == ABE_LEFT || appBarData.uEdge == ABE_RIGHT;
}

void OverrideResourceDirectoryLookup(
    PCSTR sourceFunctionName,
    const winrt::Windows::Foundation::IInspectable* key,
    winrt::Windows::Foundation::IInspectable* value) {
    if (g_unloading) {
        return;
    }

    const auto keyString = key->try_as<winrt::hstring>();
    if (!keyString) {
        return;
    }

    double newValueDouble;
    if (*keyString == L"MediumTaskbarButtonExtent") {
        newValueDouble = g_settings_tbiconsize.taskbarButtonWidth;
    } else if (*keyString == L"SmallTaskbarButtonExtent") {
        newValueDouble = g_settings_tbiconsize.taskbarButtonWidthSmall;
    } else {
        return;
    }

    const auto valueDouble = value->try_as<double>();
    if (!valueDouble) {
        return;
    }

    if (newValueDouble != *valueDouble) {
        Wh_Log(L"[%S] Overriding value %s: %f->%f", sourceFunctionName,
               keyString->c_str(), *valueDouble, newValueDouble);
        *value = winrt::box_value(newValueDouble);
    }
}

using ResourceDictionary_Lookup_TaskbarView_t =
    winrt::Windows::Foundation::IInspectable*(
        WINAPI*)(void* pThis,
                 void** result,
                 winrt::Windows::Foundation::IInspectable* key);
ResourceDictionary_Lookup_TaskbarView_t
    ResourceDictionary_Lookup_TaskbarView_Original;
winrt::Windows::Foundation::IInspectable* WINAPI
ResourceDictionary_Lookup_TaskbarView_Hook(
    void* pThis,
    void** result,
    winrt::Windows::Foundation::IInspectable* key) {
    // 

    auto ret =
        ResourceDictionary_Lookup_TaskbarView_Original(pThis, result, key);
    if (!*ret) {
        return ret;
    }

    OverrideResourceDirectoryLookup(__FUNCTION__, key, ret);

    return ret;
}

using ResourceDictionary_Lookup_SearchUxUi_t =
    winrt::Windows::Foundation::IInspectable*(
        WINAPI*)(void* pThis,
                 void** result,
                 winrt::Windows::Foundation::IInspectable* key);
ResourceDictionary_Lookup_SearchUxUi_t
    ResourceDictionary_Lookup_SearchUxUi_Original;
winrt::Windows::Foundation::IInspectable* WINAPI
ResourceDictionary_Lookup_SearchUxUi_Hook(
    void* pThis,
    void** result,
    winrt::Windows::Foundation::IInspectable* key) {
    // 

    auto ret =
        ResourceDictionary_Lookup_SearchUxUi_Original(pThis, result, key);
    if (!*ret) {
        return ret;
    }

    OverrideResourceDirectoryLookup(__FUNCTION__, key, ret);

    return ret;
}

using IconUtils_GetIconSize_t = void(WINAPI*)(bool isSmall,
                                              int type,
                                              SIZE* size);
IconUtils_GetIconSize_t IconUtils_GetIconSize_Original;
void WINAPI IconUtils_GetIconSize_Hook(bool isSmall, int type, SIZE* size) {
    [[maybe_unused]] static bool logged = [] {
        Wh_Log(L"> [%S] First call, hasDynamicIconScaling=%d",
               __PRETTY_FUNCTION__, g_hasDynamicIconScaling);
        return true;
    }();

    if (g_hasDynamicIconScaling) {
        IconUtils_GetIconSize_Original(isSmall, type, size);
        return;
    }

    IconUtils_GetIconSize_Original(isSmall, type, size);

    if (!g_unloading && !isSmall) {
        size->cx = MulDiv(size->cx, g_settings_tbiconsize.iconSize, 24);
        size->cy = MulDiv(size->cy, g_settings_tbiconsize.iconSize, 24);
    }
}

using IconContainer_IsStorageRecreationRequired_t = bool(WINAPI*)(void* pThis,
                                                                  void* param1,
                                                                  int flags);
IconContainer_IsStorageRecreationRequired_t
    IconContainer_IsStorageRecreationRequired_Original;
bool WINAPI IconContainer_IsStorageRecreationRequired_Hook(void* pThis,
                                                           void* param1,
                                                           int flags) {
    [[maybe_unused]] static bool logged = [] {
        Wh_Log(L"> [%S] First call, hasDynamicIconScaling=%d",
               __PRETTY_FUNCTION__, g_hasDynamicIconScaling);
        return true;
    }();

    if (g_hasDynamicIconScaling) {
        return IconContainer_IsStorageRecreationRequired_Original(pThis, param1,
                                                                  flags);
    }

    if (g_applyingSettings) {
        return true;
    }

    return IconContainer_IsStorageRecreationRequired_Original(pThis, param1,
                                                              flags);
}

using TrayUI_GetMinSize_t = void(WINAPI*)(void* pThis,
                                          HMONITOR monitor,
                                          SIZE* size);
TrayUI_GetMinSize_t TrayUI_GetMinSize_Original;
void WINAPI TrayUI_GetMinSize_Hook(void* pThis, HMONITOR monitor, SIZE* size) {
    

    TrayUI_GetMinSize_Original(pThis, monitor, size);

    // Reassign min height to fix displaced secondary taskbar when auto-hide is
    // enabled.
    if (!IsVerticalTaskbar() && g_taskbarHeight) {
        UINT dpiX = 0;
        UINT dpiY = 0;
        GetDpiForMonitor(monitor, MDT_DEFAULT, &dpiX, &dpiY);

        size->cy = MulDiv(g_taskbarHeight, dpiY, 96);
    }
}

using CIconLoadingFunctions_GetClassLongPtrW_t = ULONG_PTR(WINAPI*)(void* pThis,
                                                                    HWND hWnd,
                                                                    int nIndex);
CIconLoadingFunctions_GetClassLongPtrW_t
    CIconLoadingFunctions_GetClassLongPtrW_Original;
ULONG_PTR WINAPI CIconLoadingFunctions_GetClassLongPtrW_Hook(void* pThis,
                                                             HWND hWnd,
                                                             int nIndex) {
    Wh_Log(L"> hasDynamicIconScaling=%d, nIndex=%d", g_hasDynamicIconScaling,
           nIndex);

    if (g_hasDynamicIconScaling) {
        return CIconLoadingFunctions_GetClassLongPtrW_Original(pThis, hWnd,
                                                               nIndex);
    }

    if (!g_unloading && nIndex == GCLP_HICON && g_settings_tbiconsize.iconSize <= 16) {
        nIndex = GCLP_HICONSM;
    }

    ULONG_PTR ret =
        CIconLoadingFunctions_GetClassLongPtrW_Original(pThis, hWnd, nIndex);

    return ret;
}

using CIconLoadingFunctions_SendMessageCallbackW_t =
    BOOL(WINAPI*)(void* pThis,
                  HWND hWnd,
                  UINT Msg,
                  WPARAM wParam,
                  LPARAM lParam,
                  SENDASYNCPROC lpResultCallBack,
                  ULONG_PTR dwData);
CIconLoadingFunctions_SendMessageCallbackW_t
    CIconLoadingFunctions_SendMessageCallbackW_Original;
BOOL WINAPI
CIconLoadingFunctions_SendMessageCallbackW_Hook(void* pThis,
                                                HWND hWnd,
                                                UINT Msg,
                                                WPARAM wParam,
                                                LPARAM lParam,
                                                SENDASYNCPROC lpResultCallBack,
                                                ULONG_PTR dwData) {
    Wh_Log(L"> hasDynamicIconScaling=%d, Msg=%u, wParam=%zu, lParam=%zu",
           g_hasDynamicIconScaling, Msg, wParam, lParam);

    if (g_hasDynamicIconScaling) {
        return CIconLoadingFunctions_SendMessageCallbackW_Original(
            pThis, hWnd, Msg, wParam, lParam, lpResultCallBack, dwData);
    }

    if (!g_unloading && Msg == WM_GETICON && wParam == ICON_BIG &&
        g_settings_tbiconsize.iconSize <= 16) {
        wParam = ICON_SMALL2;
    }

    BOOL ret = CIconLoadingFunctions_SendMessageCallbackW_Original(
        pThis, hWnd, Msg, wParam, lParam, lpResultCallBack, dwData);

    return ret;
}

using ShellIconLoaderV2_LoadAsyncIcon__ResumeCoro_t =
    void(WINAPI*)(void* pThis);
ShellIconLoaderV2_LoadAsyncIcon__ResumeCoro_t
    ShellIconLoaderV2_LoadAsyncIcon__ResumeCoro_Original;
void WINAPI ShellIconLoaderV2_LoadAsyncIcon__ResumeCoro_Hook(void* pThis) {
    Wh_Log(L"> hasDynamicIconScaling=%d", g_hasDynamicIconScaling);

    if (g_hasDynamicIconScaling) {
        ShellIconLoaderV2_LoadAsyncIcon__ResumeCoro_Original(pThis);
        return;
    }

    g_shellIconLoaderV2_LoadAsyncIcon__ResumeCoro_ThreadId =
        GetCurrentThreadId();

    ShellIconLoaderV2_LoadAsyncIcon__ResumeCoro_Original(pThis);

    g_shellIconLoaderV2_LoadAsyncIcon__ResumeCoro_ThreadId = 0;
}

using TrayUI__StuckTrayChange_t = void(WINAPI*)(void* pThis);
TrayUI__StuckTrayChange_t TrayUI__StuckTrayChange_Original;

using TrayUI__HandleSettingChange_t = void(WINAPI*)(void* pThis,
                                                    void* param1,
                                                    void* param2,
                                                    void* param3,
                                                    void* param4);
TrayUI__HandleSettingChange_t TrayUI__HandleSettingChange_Original;
void WINAPI TrayUI__HandleSettingChange_Hook(void* pThis,
                                             void* param1,
                                             void* param2,
                                             void* param3,
                                             void* param4) {
    

    const ULONGLONG t0 = GetTickCount64();
    TrayUI__HandleSettingChange_Original(pThis, param1, param2, param3, param4);
    const ULONGLONG t1 = GetTickCount64();
    g_lastHandleSettingOrigMs = static_cast<int64_t>(t1 - t0);

    if (g_applyingSettings) {
        if (pThis) {
            g_trayUIInstance.store(pThis, std::memory_order_release);
            g_trayUISettingChangeHwnd.store(param1, std::memory_order_release);
        }
        const ULONGLONG t2 = GetTickCount64();
        TrayUI__StuckTrayChange_Original(pThis);
        g_lastStuckTrayChangeMs = static_cast<int64_t>(GetTickCount64() - t2);
    }
}

using TaskListItemViewModel_GetIconHeight_t = int(WINAPI*)(void* pThis,
                                                           void* param1,
                                                           double* iconHeight);
TaskListItemViewModel_GetIconHeight_t
    TaskListItemViewModel_GetIconHeight_Original;
int WINAPI TaskListItemViewModel_GetIconHeight_Hook(void* pThis,
                                                    void* param1,
                                                    double* iconHeight) {
    [[maybe_unused]] static bool logged = [] {
        Wh_Log(L"> [%S] First call, hasDynamicIconScaling=%d",
               __PRETTY_FUNCTION__, g_hasDynamicIconScaling);
        return true;
    }();

    if (g_hasDynamicIconScaling) {
        return TaskListItemViewModel_GetIconHeight_Original(pThis, param1,
                                                            iconHeight);
    }

    int ret =
        TaskListItemViewModel_GetIconHeight_Original(pThis, param1, iconHeight);

    if (!g_unloading) {
        *iconHeight = g_settings_tbiconsize.iconSize;
    }

    return ret;
}

using TaskListGroupViewModel_GetIconHeight_t = int(WINAPI*)(void* pThis,
                                                            void* param1,
                                                            double* iconHeight);
TaskListGroupViewModel_GetIconHeight_t
    TaskListGroupViewModel_GetIconHeight_Original;
int WINAPI TaskListGroupViewModel_GetIconHeight_Hook(void* pThis,
                                                     void* param1,
                                                     double* iconHeight) {
    Wh_Log(L"> hasDynamicIconScaling=%d", g_hasDynamicIconScaling);

    if (g_hasDynamicIconScaling) {
        return TaskListGroupViewModel_GetIconHeight_Original(pThis, param1,
                                                             iconHeight);
    }

    int ret = TaskListGroupViewModel_GetIconHeight_Original(pThis, param1,
                                                            iconHeight);

    if (!g_unloading) {
        *iconHeight = g_settings_tbiconsize.iconSize;
    }

    return ret;
}

using TaskbarConfiguration_GetIconHeightInViewPixels_taskbarSizeEnum_t =
    double(WINAPI*)(int enumTaskbarSize);
TaskbarConfiguration_GetIconHeightInViewPixels_taskbarSizeEnum_t
    TaskbarConfiguration_GetIconHeightInViewPixels_taskbarSizeEnum_Original;
double WINAPI
TaskbarConfiguration_GetIconHeightInViewPixels_taskbarSizeEnum_Hook(
    int enumTaskbarSize) {
    Wh_Log(L"> hasDynamicIconScaling=%d, enumTaskbarSize=%d",
           g_hasDynamicIconScaling, enumTaskbarSize);

    // Even if the feature flag is enabled, the feature may not be actually
    // enabled for some reason. Handle this here by resetting the flag.
    if (g_hasDynamicIconScaling) {
        Wh_Log(L"Setting hasDynamicIconScaling to false");
        g_hasDynamicIconScaling = false;
    }

    if (!g_unloading && (enumTaskbarSize == 1 || enumTaskbarSize == 2)) {
        return g_settings_tbiconsize.iconSize;
    }

    return TaskbarConfiguration_GetIconHeightInViewPixels_taskbarSizeEnum_Original(
        enumTaskbarSize);
}

using TaskbarConfiguration_GetIconHeightInViewPixels_double_t =
    double(WINAPI*)(double baseHeight);
TaskbarConfiguration_GetIconHeightInViewPixels_double_t
    TaskbarConfiguration_GetIconHeightInViewPixels_double_Original;
double WINAPI
TaskbarConfiguration_GetIconHeightInViewPixels_double_Hook(double baseHeight) {
    Wh_Log(L"> hasDynamicIconScaling=%d, baseHeight=%f",
           g_hasDynamicIconScaling, baseHeight);

    // Even if the feature flag is enabled, the feature may not be actually
    // enabled for some reason. Handle this here by resetting the flag.
    if (g_hasDynamicIconScaling) {
        Wh_Log(L"Setting hasDynamicIconScaling to false");
        g_hasDynamicIconScaling = false;
    }

    if (!g_unloading) {
        return g_settings_tbiconsize.iconSize;
    }

    return TaskbarConfiguration_GetIconHeightInViewPixels_double_Original(
        baseHeight);
}

// TaskbarFrame::GetMetrics uses the icon height only to pick a posture button
// extent, so it gets the stock height, which also tells the GetMetrics hook
// which extent was picked.
thread_local bool g_inTaskbarFrame_GetMetrics;
thread_local std::optional<double> g_TaskbarFrame_GetMetrics_iconHeight;

using TaskbarConfiguration_GetIconHeightInViewPixels_method_t =
    double(WINAPI*)(void* pThis);
TaskbarConfiguration_GetIconHeightInViewPixels_method_t
    TaskbarConfiguration_GetIconHeightInViewPixels_method_Original;
double WINAPI
TaskbarConfiguration_GetIconHeightInViewPixels_method_Hook(void* pThis) {
    [[maybe_unused]] static bool logged = [] {
        Wh_Log(L"> [%S] First call, hasDynamicIconScaling=%d",
               __PRETTY_FUNCTION__, g_hasDynamicIconScaling);
        return true;
    }();

    double iconSize =
        TaskbarConfiguration_GetIconHeightInViewPixels_method_Original(pThis);

    // Stock heights tell the postures apart: 16 small, 24 medium, 32 tablet.
    // The customized heights can't, they may be equal.
    g_smallIconSize = iconSize <= 16;

    if (g_inTaskbarFrame_GetMetrics) {
        g_TaskbarFrame_GetMetrics_iconHeight = iconSize;
        return iconSize;
    }

    if (!g_unloading) {
        return iconSize <= 16 ? g_settings_tbiconsize.iconSizeSmall : g_settings_tbiconsize.iconSize;
    }

    return iconSize;
}

using TaskListButton_IconHeight_t = void(WINAPI*)(void* pThis, double height);
TaskListButton_IconHeight_t TaskListButton_IconHeight_Original;

size_t GetIconHeightOffset() {
    static size_t iconHeightOffset = []() -> size_t {
        if (!TaskListButton_IconHeight_Original) {
            Wh_Log(L"Error: TaskListButton_IconHeight_Original is null");
            return 0;
        }

        size_t offset =
#if defined(_M_X64)
            OffsetFromAssemblyRegex(
                (void*)TaskListButton_IconHeight_Original, 0,
                std::regex(R"(movsd xmm\d+, qword ptr \[rcx\+0x([0-9a-f]+)\])",
                           std::regex_constants::icase),
                30);
#elif defined(_M_ARM64)
            OffsetFromAssemblyRegex(
                (void*)TaskListButton_IconHeight_Original, 0,
                std::regex(R"(ldr\s+d\d+, \[x\d+, #0x([0-9a-f]+)\])",
                           std::regex_constants::icase),
                30);
#else
#error "Unsupported architecture"
#endif
        Wh_Log(L"iconHeightOffset=0x%X", offset);
        return offset > 0xFFFF ? 0 : offset;
    }();

    return iconHeightOffset;
}

void TaskListButton_IconHeight_InitOffsets() {
    GetIconHeightOffset();
}

// A property accessor of a C++/WinRT interface is a generic "use a fixed vtable
// slot" thunk, which the linker folds with the identical accessors of unrelated
// interfaces, so a hook on one of them is called for all of them and has to
// confirm what it was called on. pThis is a C++/WinRT wrapper, so it points at
// the ABI interface pointer, and WinRT interfaces are IInspectable derived.
bool IsRuntimeClass(void* pThis, std::wstring_view className) {
    void* abi = pThis ? *(void**)pThis : nullptr;
    if (!abi) {
        return false;
    }

    // Keyed by vtable, so the class name is queried once per interface.
    static std::mutex mutex;
    static std::unordered_map<void*, winrt::hstring> cache;

    std::lock_guard<std::mutex> guard(mutex);

    auto [it, inserted] = cache.try_emplace(*(void**)abi);
    if (inserted) {
        try {
            it->second = winrt::get_class_name(
                *reinterpret_cast<winrt::Windows::Foundation::IInspectable*>(
                    pThis));
            Wh_Log(L"%s", it->second.c_str());
        } catch (const winrt::hresult_error& ex) {
            Wh_Log(L"Error %08X: %s", ex.code().value, ex.message().c_str());
        }
    }

    return it->second == className;
}

// Newer C++/WinRT versions call property setters through consume_general, which
// is passed the ABI method as a pointer to a member function, i.e. a thunk
// which loads the method from the vtable. Returns the thunk's vtable offset.
size_t GetVcallThunkVtableOffset(void* thunk) {
#if defined(_M_X64)
    // mov rax, [rcx]
    // mov rax, [rax+0x90]
    static const std::regex regex(R"(mov \w+, \[\w+\+0x([0-9a-f]+)\])",
                                  std::regex_constants::icase);
#elif defined(_M_ARM64)
    // ldr x16, [x0]
    // ldr x16, [x16, #0x90]
    static const std::regex regex(R"(ldr\s+x\d+, \[x\d+, #0x([0-9a-f]+)\])",
                                  std::regex_constants::icase);
#else
#error "Unsupported architecture"
#endif

    return OffsetFromAssemblyRegex(thunk, 0, regex, 2);
}

// IFrameworkElement vtable offsets, past the 6 IInspectable methods.
constexpr size_t kFrameworkElementPutWidthOffset = (6 + 10) * sizeof(void*);
constexpr size_t kFrameworkElementPutHeightOffset = (6 + 12) * sizeof(void*);

using FrameworkElement_SetDouble_t = void(WINAPI*)(void* pThis,
                                                   void* method,
                                                   double* value);

// enumTaskbarSize is a winrt::WindowsUdk::UI::Shell::TaskbarSize: 0 small, 1
// regular, 2 large. The mod isn't compatible with the small size, so the
// taskbar is made to see the regular size instead.
int OverrideTaskbarSettingsSize(PCSTR sourceFunctionName,
                                void* pThis,
                                int enumTaskbarSize) {
    // The getter is folded with the ones of unrelated interfaces, such as
    // TaskListGroupViewModel::ViewModelCount and Badge::Glyph.
    if (g_unloading || enumTaskbarSize != 0 ||
        !IsRuntimeClass(pThis, L"WindowsUdk.UI.Shell.TaskbarSettings")) {
        return enumTaskbarSize;
    }

    Wh_Log(L"[%S] Overriding the small taskbar size", sourceFunctionName);
    return 1;
}

using TaskbarSettings_Size_t = int(WINAPI*)(void* pThis);

TaskbarSettings_Size_t TaskbarSettings_Size_TaskbarDll_Original;
int WINAPI TaskbarSettings_Size_TaskbarDll_Hook(void* pThis) {
    return OverrideTaskbarSettingsSize(
        __FUNCTION__, pThis, TaskbarSettings_Size_TaskbarDll_Original(pThis));
}

TaskbarSettings_Size_t TaskbarSettings_Size_SystemTray_Original;
int WINAPI TaskbarSettings_Size_SystemTray_Hook(void* pThis) {
    return OverrideTaskbarSettingsSize(
        __FUNCTION__, pThis, TaskbarSettings_Size_SystemTray_Original(pThis));
}

TaskbarSettings_Size_t TaskbarSettings_Size_TaskbarView_Original;
int WINAPI TaskbarSettings_Size_TaskbarView_Hook(void* pThis) {
    return OverrideTaskbarSettingsSize(
        __FUNCTION__, pThis, TaskbarSettings_Size_TaskbarView_Original(pThis));
}

using SystemTrayController_GetFrameSize_t =
    double(WINAPI*)(void* pThis, int enumTaskbarSize);
SystemTrayController_GetFrameSize_t SystemTrayController_GetFrameSize_Original;
double WINAPI SystemTrayController_GetFrameSize_Hook(void* pThis,
                                                     int enumTaskbarSize) {
    Wh_Log(L"> %d", enumTaskbarSize);

    if (!IsVerticalTaskbar() && g_taskbarHeight &&
        (enumTaskbarSize == 1 || enumTaskbarSize == 2)) {
        return g_taskbarHeight;
    }

    return SystemTrayController_GetFrameSize_Original(pThis, enumTaskbarSize);
}

using SystemTraySecondaryController_GetFrameSize_t =
    double(WINAPI*)(void* pThis, int enumTaskbarSize);
SystemTraySecondaryController_GetFrameSize_t
    SystemTraySecondaryController_GetFrameSize_Original;
double WINAPI
SystemTraySecondaryController_GetFrameSize_Hook(void* pThis,
                                                int enumTaskbarSize) {
    Wh_Log(L"> %d", enumTaskbarSize);

    if (!IsVerticalTaskbar() && g_taskbarHeight &&
        (enumTaskbarSize == 1 || enumTaskbarSize == 2)) {
        return g_taskbarHeight;
    }

    return SystemTraySecondaryController_GetFrameSize_Original(pThis,
                                                               enumTaskbarSize);
}

using TaskbarConfiguration_GetFrameSize_t =
    double(WINAPI*)(int enumTaskbarSize);
TaskbarConfiguration_GetFrameSize_t TaskbarConfiguration_GetFrameSize_Original;
double WINAPI TaskbarConfiguration_GetFrameSize_Hook(int enumTaskbarSize) {
    Wh_Log(L"> %d", enumTaskbarSize);

    if (!g_originalTaskbarHeight &&
        (enumTaskbarSize == 1 || enumTaskbarSize == 2)) {
        g_originalTaskbarHeight =
            TaskbarConfiguration_GetFrameSize_Original(enumTaskbarSize);
    }

    if (!IsVerticalTaskbar() && g_taskbarHeight &&
        (enumTaskbarSize == 1 || enumTaskbarSize == 2)) {
        return g_taskbarHeight;
    }

    return TaskbarConfiguration_GetFrameSize_Original(enumTaskbarSize);
}

#ifdef _M_ARM64
thread_local double* g_TaskbarConfiguration_UpdateFrameSize_frameSize;

using TaskbarConfiguration_UpdateFrameSize_t = void(WINAPI*)(void* pThis);
TaskbarConfiguration_UpdateFrameSize_t
    TaskbarConfiguration_UpdateFrameSize_SymbolAddress;

LONG GetFrameSizeOffset() {
    static LONG frameSizeOffset = []() -> LONG {
        if (!TaskbarConfiguration_UpdateFrameSize_SymbolAddress) {
            Wh_Log(
                L"Error: TaskbarConfiguration_UpdateFrameSize_SymbolAddress is "
                L"null");
            return 0;
        }

        // Find the offset to the frame size.
        // str d16, [x19, #0x50]
        const DWORD* start =
            (const DWORD*)TaskbarConfiguration_UpdateFrameSize_SymbolAddress;
        const DWORD* end = start + 0x80;
        std::regex regex1(R"(str\s+d\d+, \[x\d+, #0x([0-9a-f]+)\])");
        for (const DWORD* p = start; p != end; p++) {
            WH_DISASM_RESULT result1;
            if (!Wh_Disasm((void*)p, &result1)) {
                break;
            }

            std::string_view s1 = result1.text;
            if (s1 == "ret") {
                break;
            }

            std::match_results<std::string_view::const_iterator> match1;
            if (!std::regex_match(s1.begin(), s1.end(), match1, regex1)) {
                continue;
            }

            // Wh_Log(L"%S", result1.text);
            LONG offset = std::stoull(match1[1], nullptr, 16);
            Wh_Log(L"frameSizeOffset=0x%X", offset);
            return (offset < 0 || offset > 0xFFFF) ? 0 : offset;
        }

        Wh_Log(L"frameSizeOffset not found");
        return 0;
    }();

    return frameSizeOffset;
}

void TaskbarConfiguration_UpdateFrameSize_InitOffsets() {
    GetFrameSizeOffset();
}

TaskbarConfiguration_UpdateFrameSize_t
    TaskbarConfiguration_UpdateFrameSize_Original;
void WINAPI TaskbarConfiguration_UpdateFrameSize_Hook(void* pThis) {
    

    LONG frameSizeOffset = GetFrameSizeOffset();
    if (!frameSizeOffset) {
        Wh_Log(L"Error: frameSizeOffset is invalid");
        TaskbarConfiguration_UpdateFrameSize_Original(pThis);
        return;
    }

    g_TaskbarConfiguration_UpdateFrameSize_frameSize =
        (double*)((BYTE*)pThis + frameSizeOffset);

    TaskbarConfiguration_UpdateFrameSize_Original(pThis);

    g_TaskbarConfiguration_UpdateFrameSize_frameSize = nullptr;
}

using Event_operator_call_t = void(WINAPI*)(void* pThis);
Event_operator_call_t Event_operator_call_Original;
void WINAPI Event_operator_call_Hook(void* pThis) {
    

    if (g_TaskbarConfiguration_UpdateFrameSize_frameSize) {
        if (!g_originalTaskbarHeight) {
            g_originalTaskbarHeight =
                *g_TaskbarConfiguration_UpdateFrameSize_frameSize;
        }

        if (!IsVerticalTaskbar() && g_taskbarHeight) {
            *g_TaskbarConfiguration_UpdateFrameSize_frameSize = g_taskbarHeight;
        }
    }

    Event_operator_call_Original(pThis);
}
#endif  // _M_ARM64

using SystemTrayController_UpdateFrameSize_t = void(WINAPI*)(void* pThis);
SystemTrayController_UpdateFrameSize_t
    SystemTrayController_UpdateFrameSize_SymbolAddress;

LONG GetLastHeightOffset() {
    static LONG lastHeightOffset = []() -> LONG {
        if (!SystemTrayController_UpdateFrameSize_SymbolAddress) {
            Wh_Log(
                L"Error: SystemTrayController_UpdateFrameSize_SymbolAddress is "
                L"null");
            return 0;
        }

        // Find the last height offset to reset the height value.
#if defined(_M_X64)
        // 66 0f 2e b3 b0 00 00 00 UCOMISD    uVar4,qword ptr [RBX + 0xb0]
        // 7a 4c                   JP         LAB_180075641
        // 75 4a                   JNZ        LAB_180075641
        //
        // Newer insider builds (first seen in 2126.5501.20.6000):
        // 660f2e87b0000000 ucomisd xmm0, mmword ptr [rdi+0B0h]
        // 7a02             jp      18006c931
        // 7410             je      18006c941
        //
        // Newer insider builds (first seen in 2604.8002.400.0):
        // 66 0f 2e b7 b0 00 00 00   UCOMISD    XMM6,qword ptr [RDI + 0xb0]
        // 7a 06                     JP         LAB_1800828e3
        // 0f 84 84 00 00 00         JZ         LAB_180082967
        const BYTE* start =
            (const BYTE*)SystemTrayController_UpdateFrameSize_SymbolAddress;
        const BYTE* end = start + 0x400;
        for (const BYTE* p = start; p != end; p++) {
            if (p[0] == 0x66 && p[1] == 0x0F && p[2] == 0x2E &&
                (p[3] & 0xC0) == 0x80 && p[8] == 0x7A &&
                (p[10] == 0x74 || p[10] == 0x75 ||
                 (p[10] == 0x0F && (p[11] == 0x84 || p[11] == 0x85)))) {
                LONG offset = *(LONG*)(p + 4);
                Wh_Log(L"lastHeightOffset=0x%X", offset);
                return (offset < 0 || offset > 0xFFFF) ? 0 : offset;
            }
        }
#elif defined(_M_ARM64)
        // fd405a70 ldr  d16,[x19,#0xB0]
        // 1e702000 fcmp d0,d16
        // 54000080 beq  [...]::UpdateFrameSize+0x6c
        const DWORD* start =
            (const DWORD*)SystemTrayController_UpdateFrameSize_SymbolAddress;
        const DWORD* end = start + 0x100;
        std::regex regex1(R"(ldr\s+d\d+, \[x\d+, #0x([0-9a-f]+)\])");
        std::regex regex2(R"(fcmp\s+d\d+, d\d+)");
        std::regex regex3(R"(b\.eq\s+0x[0-9a-f]+)");
        for (const DWORD* p = start; p != end; p++) {
            WH_DISASM_RESULT result1;
            if (!Wh_Disasm((void*)p, &result1)) {
                break;
            }

            std::string_view s1 = result1.text;
            if (s1 == "ret") {
                break;
            }

            std::match_results<std::string_view::const_iterator> match1;
            if (!std::regex_match(s1.begin(), s1.end(), match1, regex1)) {
                continue;
            }

            WH_DISASM_RESULT result2;
            if (!Wh_Disasm((void*)(p + 1), &result2)) {
                break;
            }
            std::string_view s2 = result2.text;
            if (!std::regex_match(s2.begin(), s2.end(), regex2)) {
                continue;
            }
            WH_DISASM_RESULT result3;
            if (!Wh_Disasm((void*)(p + 2), &result3)) {
                break;
            }
            std::string_view s3 = result3.text;
            if (!std::regex_match(s3.begin(), s3.end(), regex3)) {
                continue;
            }

            // Wh_Log(L"%S", result1.text);
            // Wh_Log(L"%S", result2.text);
            // Wh_Log(L"%S", result3.text);
            LONG offset = std::stoull(match1[1], nullptr, 16);
            Wh_Log(L"lastHeightOffset=0x%X", offset);
            return (offset < 0 || offset > 0xFFFF) ? 0 : offset;
        }
#else
#error "Unsupported architecture"
#endif

        Wh_Log(L"lastHeightOffset not found");
        return 0;
    }();

    return lastHeightOffset;
}

void SystemTrayController_UpdateFrameSize_InitOffsets() {
    GetLastHeightOffset();
}

SystemTrayController_UpdateFrameSize_t
    SystemTrayController_UpdateFrameSize_Original;
void WINAPI SystemTrayController_UpdateFrameSize_Hook(void* pThis) {
    

    if (IsVerticalTaskbar()) {
        SystemTrayController_UpdateFrameSize_Original(pThis);
        return;
    }

    LONG lastHeightOffset = GetLastHeightOffset();
    if (lastHeightOffset) {
        *(double*)((BYTE*)pThis + lastHeightOffset) = 0;
    } else {
        Wh_Log(L"Error: lastHeightOffset is invalid");
    }

    g_inSystemTrayController_UpdateFrameSize = true;

    SystemTrayController_UpdateFrameSize_Original(pThis);

    g_inSystemTrayController_UpdateFrameSize = false;
}

using TaskbarFrame_MaxHeight_double_t = void(WINAPI*)(void* pThis,
                                                      double value);
TaskbarFrame_MaxHeight_double_t TaskbarFrame_MaxHeight_double_Original;

using TaskbarFrame_Height_double_t = void(WINAPI*)(void* pThis, double value);
TaskbarFrame_Height_double_t TaskbarFrame_Height_double_Original;
void WINAPI TaskbarFrame_Height_double_Hook(void* pThis, double value) {
    

    if (IsVerticalTaskbar()) {
        TaskbarFrame_Height_double_Original(pThis, value);
        return;
    }

    if (TaskbarFrame_MaxHeight_double_Original) {
        TaskbarFrame_MaxHeight_double_Original(
            pThis, std::numeric_limits<double>::infinity());
    }

    return TaskbarFrame_Height_double_Original(pThis, value);
}

void* TaskbarController_OnGroupingModeChanged_Original;

LONG GetTaskbarFrameOffset() {
    static LONG taskbarFrameOffset = []() -> LONG {
        if (!TaskbarController_OnGroupingModeChanged_Original) {
            Wh_Log(
                L"Error: TaskbarController_OnGroupingModeChanged_Original is "
                L"null");
            return 0;
        }

#if defined(_M_X64)
        // 48:83EC 28               | sub rsp,28
        // 48:8B81 88020000         | mov rax,qword ptr ds:[rcx+288]
        // or
        // 4C:8B81 80020000         | mov r8,qword ptr ds:[rcx+280]
        const BYTE* p =
            (const BYTE*)TaskbarController_OnGroupingModeChanged_Original;
        if (p && p[0] == 0x48 && p[1] == 0x83 && p[2] == 0xEC &&
            (p[4] == 0x48 || p[4] == 0x4C) && p[5] == 0x8B &&
            (p[6] & 0xC0) == 0x80) {
            LONG offset = *(LONG*)(p + 7);
            Wh_Log(L"taskbarFrameOffset=0x%X", offset);
            return (offset < 0 || offset > 0xFFFF) ? 0 : offset;
        }
#elif defined(_M_ARM64)
        // 00000001`806b1810 a9bf7bfd stp fp,lr,[sp,#-0x10]!
        // 00000001`806b1814 910003fd mov fp,sp
        // 00000001`806b1818 aa0003e8 mov x8,x0
        // 00000001`806b181c f9414500 ldr x0,[x8,#0x288]
        const DWORD* start =
            (const DWORD*)TaskbarController_OnGroupingModeChanged_Original;
        const DWORD* end = start + 10;
        std::regex regex1(R"(ldr\s+x\d+, \[x\d+, #0x([0-9a-f]+)\])");
        for (const DWORD* p = start; p != end; p++) {
            WH_DISASM_RESULT result1;
            if (!Wh_Disasm((void*)p, &result1)) {
                break;
            }

            std::string_view s1 = result1.text;
            if (s1 == "ret") {
                break;
            }

            std::match_results<std::string_view::const_iterator> match1;
            if (!std::regex_match(s1.begin(), s1.end(), match1, regex1)) {
                continue;
            }

            // Wh_Log(L"%S", result1.text);
            LONG offset = std::stoull(match1[1], nullptr, 16);
            Wh_Log(L"taskbarFrameOffset=0x%X", offset);
            return (offset < 0 || offset > 0xFFFF) ? 0 : offset;
        }
#else
#error "Unsupported architecture"
#endif

        Wh_Log(L"taskbarFrameOffset not found");
        return 0;
    }();

    return taskbarFrameOffset;
}

void TaskbarController_OnGroupingModeChanged_InitOffsets() {
    GetTaskbarFrameOffset();
}

// With custom scaling, the DPI is the scaling percentage rounded to a whole DPI
// value, e.g. 106 for 110%. The taskbar window height is scaled by the DPI, but
// XAML scales by the exact percentage, and when the two round to a different
// pixel count, the frame leaves a gap below it or gets cut off. Returns the
// height which XAML scales to the window height.
double GetFrameHeightMatchingWindow(FrameworkElement frameElement, int height) {
    auto xamlRoot = frameElement.XamlRoot();
    if (!xamlRoot) {
        return height;
    }

    double scale = xamlRoot.RasterizationScale();
    int dpi = static_cast<int>(std::lround(scale * 96));
    int windowHeight = MulDiv(height, dpi, 96);
    if (std::floor(height * scale + 0.5) == windowHeight) {
        return height;
    }

    return windowHeight / scale;
}

bool ApplyFrameHeightMatchingWindow(FrameworkElement frameElement) {
    int taskbarHeight = g_taskbarHeight;
    if (g_unloading || !taskbarHeight ||
        frameElement.Height() != taskbarHeight) {
        return false;
    }

    double height = GetFrameHeightMatchingWindow(frameElement, taskbarHeight);
    if (height == taskbarHeight || IsVerticalTaskbar()) {
        return false;
    }

    Wh_Log(L"Adjusting frame height for the XAML scale: %d->%f", taskbarHeight,
           height);
    frameElement.Height(height);
    return true;
}

void UpdateTaskbarFrameContentGridHeight(FrameworkElement taskbarFrameElement) {
    auto contentGrid = Media::VisualTreeHelper::GetParent(taskbarFrameElement)
                           .try_as<FrameworkElement>();
    if (contentGrid) {
        double height = taskbarFrameElement.Height();
        double contentGridHeight = contentGrid.Height();
        if (contentGridHeight > 0 && contentGridHeight != height) {
            Wh_Log(L"Adjusting contentGrid.Height: %f->%f", contentGridHeight,
                   height);
            contentGrid.Height(height);
        }
    }
}

using TaskbarController_UpdateFrameHeight_t = void(WINAPI*)(void* pThis);
TaskbarController_UpdateFrameHeight_t
    TaskbarController_UpdateFrameHeight_Original;
void WINAPI TaskbarController_UpdateFrameHeight_Hook(void* pThis) {
    

    if (IsVerticalTaskbar()) {
        TaskbarController_UpdateFrameHeight_Original(pThis);
        return;
    }

    LONG taskbarFrameOffset = GetTaskbarFrameOffset();
    if (!taskbarFrameOffset) {
        Wh_Log(L"Error: taskbarFrameOffset is invalid");
        TaskbarController_UpdateFrameHeight_Original(pThis);
        return;
    }

    void* taskbarFrame = *(void**)((BYTE*)pThis + taskbarFrameOffset);
    if (!taskbarFrame) {
        Wh_Log(L"Error: taskbarFrame is null");
        TaskbarController_UpdateFrameHeight_Original(pThis);
        return;
    }

    FrameworkElement taskbarFrameElement = nullptr;
    ((IUnknown**)taskbarFrame)[1]->QueryInterface(
        winrt::guid_of<FrameworkElement>(),
        winrt::put_abi(taskbarFrameElement));
    if (!taskbarFrameElement) {
        Wh_Log(L"Error: taskbarFrameElement is null");
        TaskbarController_UpdateFrameHeight_Original(pThis);
        return;
    }

    taskbarFrameElement.MaxHeight(std::numeric_limits<double>::infinity());

    TaskbarController_UpdateFrameHeight_Original(pThis);

    UpdateTaskbarFrameContentGridHeight(taskbarFrameElement);
}

using SystemTraySecondaryController_UpdateFrameSize_t =
    void(WINAPI*)(void* pThis);
SystemTraySecondaryController_UpdateFrameSize_t
    SystemTraySecondaryController_UpdateFrameSize_Original;
void WINAPI SystemTraySecondaryController_UpdateFrameSize_Hook(void* pThis) {
    

    g_inSystemTrayController_UpdateFrameSize = true;

    SystemTraySecondaryController_UpdateFrameSize_Original(pThis);

    g_inSystemTrayController_UpdateFrameSize = false;
}

using SystemTrayFrame_Height_t = void(WINAPI*)(void* pThis, double value);
SystemTrayFrame_Height_t SystemTrayFrame_Height_Original;
void WINAPI SystemTrayFrame_Height_Hook(void* pThis, double value) {
    // 

    if (!IsVerticalTaskbar() && g_inSystemTrayController_UpdateFrameSize &&
        g_taskbarHeight) {
        
        // Set the system tray height explicitly, otherwise it may not match the
        // custom taskbar height.
        value = g_taskbarHeight;
    }

    SystemTrayFrame_Height_Original(pThis, value);
}

// The height setter in builds with newer C++/WinRT versions.
FrameworkElement_SetDouble_t SystemTrayFrame_SetDouble_Original;
void WINAPI SystemTrayFrame_SetDouble_Hook(void* pThis,
                                           void* method,
                                           double* value) {
    // 

    if (g_inSystemTrayController_UpdateFrameSize && g_taskbarHeight &&
        GetVcallThunkVtableOffset(method) == kFrameworkElementPutHeightOffset &&
        !IsVerticalTaskbar()) {
        
        double height = g_taskbarHeight;
        SystemTrayFrame_SetDouble_Original(pThis, method, &height);
        return;
    }

    SystemTrayFrame_SetDouble_Original(pThis, method, value);
}

// The omni button style and the show desktop button column width are picked by
// comparing the frame height with the stock 24 (collapsed), 32 (small) and 72
// (tablet posture), and collapsed omni buttons don't take input. The checks get
// the stock height, and only they do, as the linker folds the height getter
// with the one of unrelated elements, such as the taskbar frame, on some
// builds.
thread_local bool g_inSystemTrayFrameModeCheck;

using SystemTrayFrame_GetStyle_t = int(WINAPI*)(void* pThis, void** style);
SystemTrayFrame_GetStyle_t SystemTrayFrame_GetStyle_Original;
int WINAPI SystemTrayFrame_GetStyle_Hook(void* pThis, void** style) {
    

    g_inSystemTrayFrameModeCheck = true;

    int ret = SystemTrayFrame_GetStyle_Original(pThis, style);

    g_inSystemTrayFrameModeCheck = false;

    return ret;
}

using SystemTrayFrame_GetShowDesktopButtonColumnWidth_t =
    int(WINAPI*)(void* pThis, double* width);
SystemTrayFrame_GetShowDesktopButtonColumnWidth_t
    SystemTrayFrame_GetShowDesktopButtonColumnWidth_Original;
int WINAPI SystemTrayFrame_GetShowDesktopButtonColumnWidth_Hook(void* pThis,
                                                                double* width) {
    

    g_inSystemTrayFrameModeCheck = true;

    int ret =
        SystemTrayFrame_GetShowDesktopButtonColumnWidth_Original(pThis, width);

    g_inSystemTrayFrameModeCheck = false;

    return ret;
}

using SystemTrayFrame_Height_get_t = double(WINAPI*)(void* pThis);
SystemTrayFrame_Height_get_t SystemTrayFrame_Height_get_Original;
double WINAPI SystemTrayFrame_Height_get_Hook(void* pThis) {
    // 

    if (g_inSystemTrayFrameModeCheck && !IsVerticalTaskbar() &&
        g_originalTaskbarHeight) {
        return g_originalTaskbarHeight;
    }

    return SystemTrayFrame_Height_get_Original(pThis);
}

// The system tray takes the taskbar mode from the extent it's measured with, so
// a custom height matching a stock one (24, 32, 72) gives it that mode's tray
// icon spacing and compact clock. It gets the stock extent, while the elements
// it lays out are measured with the custom one.
thread_local winrt::Windows::Foundation::Size*
    g_systemTrayFrameMeasureOverrideSize;

using FrameworkElementOverrides_MeasureOverride_t =
    winrt::Windows::Foundation::Size*(
        WINAPI*)(void* pThis,
                 winrt::Windows::Foundation::Size* result,
                 winrt::Windows::Foundation::Size* availableSize);
FrameworkElementOverrides_MeasureOverride_t
    FrameworkElementOverrides_MeasureOverride_Original;
winrt::Windows::Foundation::Size* WINAPI
FrameworkElementOverrides_MeasureOverride_Hook(
    void* pThis,
    winrt::Windows::Foundation::Size* result,
    winrt::Windows::Foundation::Size* availableSize) {
    // 

    // The system tray frame calls this once, right away, so consume the size to
    // keep it from reaching the elements measured further down.
    if (g_systemTrayFrameMeasureOverrideSize) {
        availableSize = g_systemTrayFrameMeasureOverrideSize;
        g_systemTrayFrameMeasureOverrideSize = nullptr;
    }

    return FrameworkElementOverrides_MeasureOverride_Original(pThis, result,
                                                              availableSize);
}

using SystemTrayFrame_MeasureOverride_t =
    int(WINAPI*)(void* pThis,
                 winrt::Windows::Foundation::Size size,
                 winrt::Windows::Foundation::Size* resultSize);
SystemTrayFrame_MeasureOverride_t SystemTrayFrame_MeasureOverride_Original;
int WINAPI SystemTrayFrame_MeasureOverride_Hook(
    void* pThis,
    winrt::Windows::Foundation::Size size,
    winrt::Windows::Foundation::Size* resultSize) {
    

    FrameworkElement systemTrayFrameElement = nullptr;
    ((IUnknown*)pThis)
        ->QueryInterface(winrt::guid_of<FrameworkElement>(),
                         winrt::put_abi(systemTrayFrameElement));
    if (systemTrayFrameElement) {
        ApplyFrameHeightMatchingWindow(systemTrayFrameElement);
    }

    // The substitution needs the hook that hands the real available size back
    // to the measure, and has nothing to fix for a vertical taskbar, which
    // marks the mode with the width, not the customized height.
    if (!g_originalTaskbarHeight ||
        !FrameworkElementOverrides_MeasureOverride_Original ||
        IsVerticalTaskbar()) {
        return SystemTrayFrame_MeasureOverride_Original(pThis, size,
                                                        resultSize);
    }

    winrt::Windows::Foundation::Size availableSize = size;
    size.Height = static_cast<float>(g_originalTaskbarHeight);

    g_systemTrayFrameMeasureOverrideSize = &availableSize;

    int ret = SystemTrayFrame_MeasureOverride_Original(pThis, size, resultSize);

    g_systemTrayFrameMeasureOverrideSize = nullptr;

    return ret;
}

using TaskbarFrame_MeasureOverride_t =
    int(WINAPI*)(void* pThis,
                 winrt::Windows::Foundation::Size size,
                 winrt::Windows::Foundation::Size* resultSize);
TaskbarFrame_MeasureOverride_t TaskbarFrame_MeasureOverride_Original;
int WINAPI TaskbarFrame_MeasureOverride_Hook(
    void* pThis,
    winrt::Windows::Foundation::Size size,
    winrt::Windows::Foundation::Size* resultSize) {
    g_hookCallCounter++;

    

    // The XAML scale is only known once the frame is in the visual tree, which
    // it is when measured.
    FrameworkElement taskbarFrameElement = nullptr;
    ((IUnknown*)pThis)
        ->QueryInterface(winrt::guid_of<FrameworkElement>(),
                         winrt::put_abi(taskbarFrameElement));
    if (taskbarFrameElement &&
        ApplyFrameHeightMatchingWindow(taskbarFrameElement)) {
        UpdateTaskbarFrameContentGridHeight(taskbarFrameElement);
    }

    int ret = TaskbarFrame_MeasureOverride_Original(pThis, size, resultSize);

    g_pendingMeasureOverride = false;
    if (HANDLE ev = g_measureOverrideDoneEvent.load(std::memory_order_acquire)) {
        SetEvent(ev);
    }

    g_hookCallCounter--;

    return ret;
}

// The small frame state is picked by comparing the frame size against the stock
// 32, which a customized taskbar height matches by coincidence, so the buttons
// are laid out for a posture the taskbar isn't in, most visibly the widgets
// button, which renders its card for the small extent. The taskbar is made to
// see the regular size anyway.
using TaskbarFrame_UpdateIsSmallFrame_t = void(WINAPI*)(void* pThis,
                                                        bool isSmallFrame);
TaskbarFrame_UpdateIsSmallFrame_t TaskbarFrame_UpdateIsSmallFrame_Original;
void WINAPI TaskbarFrame_UpdateIsSmallFrame_Hook(void* pThis,
                                                 bool isSmallFrame) {
    Wh_Log(L"> isSmallFrame=%d", isSmallFrame);

    if (isSmallFrame && !g_unloading) {
        Wh_Log(L"Setting isSmallFrame to false");
        isSmallFrame = false;
    }

    TaskbarFrame_UpdateIsSmallFrame_Original(pThis, isSmallFrame);
}

// TaskbarFrame looks the button extents up in the resource dictionary once, in
// OnApplyTemplate, and keeps them. The overflow flyout looks them up again and
// fail-fasts unless the metrics extent is one of them, crashing explorer if the
// customized width changed in between, so the metrics get the current extent.
using TaskbarFrame_GetMetrics_t = void*(WINAPI*)(void* pThis, void* metrics);
TaskbarFrame_GetMetrics_t TaskbarFrame_GetMetrics_Original;
void* WINAPI TaskbarFrame_GetMetrics_Hook(void* pThis, void* metrics) {
    

    g_inTaskbarFrame_GetMetrics = true;
    g_TaskbarFrame_GetMetrics_iconHeight.reset();

    void* ret = TaskbarFrame_GetMetrics_Original(pThis, metrics);

    g_inTaskbarFrame_GetMetrics = false;
    std::optional<double> iconHeight = g_TaskbarFrame_GetMetrics_iconHeight;

    // Without dynamic icon scaling, the icon height isn't consulted and the
    // extent can't be told. 32 is the tablet posture extent, which isn't
    // customized.
    if (!iconHeight || *iconHeight == 32) {
        return ret;
    }

    double newValue;
    if (*iconHeight == 16) {
        // Either the small extent or the uncustomized small frame extent, but
        // the small button width is a value the overflow flyout accepts, so it
        // fits both.
        newValue = g_unloading ? 32 : g_settings_tbiconsize.taskbarButtonWidthSmall;
    } else {
        newValue = g_unloading ? 44 : g_settings_tbiconsize.taskbarButtonWidth;
    }

    // The button extent is the second member of TaskbarFrameMetrics.
    double* buttonExtent = (double*)((BYTE*)metrics + sizeof(double));
    if (*buttonExtent >= 1 && *buttonExtent < 10000 &&
        *buttonExtent != newValue) {
        Wh_Log(L"Updating button extent for TaskbarFrame metrics: %f->%f",
               *buttonExtent, newValue);
        *buttonExtent = newValue;
    }

    return ret;
}

using TaskListButton_UpdateButtonPadding_t = void(WINAPI*)(void* pThis);
TaskListButton_UpdateButtonPadding_t
    TaskListButton_UpdateButtonPadding_Original;
void WINAPI TaskListButton_UpdateButtonPadding_Hook(void* pThis) {
    Wh_Log(L"> hasDynamicIconScaling=%d", g_hasDynamicIconScaling);

    if (!g_hasDynamicIconScaling || g_unloading) {
        TaskListButton_UpdateButtonPadding_Original(pThis);
        return;
    }

    // Make sure to use a different value for other calculations such as
    // padding. Value 16 and 32 have special treatment.
    double* iconHeight = nullptr;
    double prevIconHeight;
    if (size_t iconHeightOffset = GetIconHeightOffset()) {
        iconHeight = (double*)((BYTE*)pThis + iconHeightOffset);
        prevIconHeight = *iconHeight;
        double newIconHeight = g_smallIconSize ? 16 : 24;
        Wh_Log(L"Setting iconHeight: %f->%f", prevIconHeight, newIconHeight);
        *iconHeight = newIconHeight;
    }

    TaskListButton_UpdateButtonPadding_Original(pThis);

    if (iconHeight) {
        *iconHeight = prevIconHeight;
    }
}

using TaskListButton_OverlayIcon_t = void(WINAPI*)(void* pThis, void* param1);
TaskListButton_OverlayIcon_t TaskListButton_OverlayIcon_Original;
void WINAPI TaskListButton_OverlayIcon_Hook(void* pThis, void* param1) {
    Wh_Log(L"> hasDynamicIconScaling=%d", g_hasDynamicIconScaling);

    if (!g_hasDynamicIconScaling || g_unloading) {
        TaskListButton_OverlayIcon_Original(pThis, param1);
        return;
    }

    // Value 16 causes badges to be shown as a small dot. There are still some
    // glitches with the badges, e.g. switching from large icons to small icons
    // doesn't update from the badge to the dot, but new badges are shown as
    // dots with small icons. Fixing it might require hooking several additional
    // functions. Maybe one day...
    //
    // This hook handles non-UWP badges (e.g. the Win7 taskbar sample).
    double* iconHeight = nullptr;
    double prevIconHeight;
    if (size_t iconHeightOffset = GetIconHeightOffset()) {
        iconHeight = (double*)((BYTE*)pThis + iconHeightOffset);
        prevIconHeight = *iconHeight;
        double newIconHeight = 24;
        Wh_Log(L"Setting iconHeight: %f->%f", prevIconHeight, newIconHeight);
        *iconHeight = newIconHeight;
    }

    TaskListButton_OverlayIcon_Original(pThis, param1);

    if (iconHeight) {
        *iconHeight = prevIconHeight;
    }
}

using TaskListButton_UpdateBadge_t = void(WINAPI*)(void* pThis);
TaskListButton_UpdateBadge_t TaskListButton_UpdateBadge_Original;
void WINAPI TaskListButton_UpdateBadge_Hook(void* pThis) {
    Wh_Log(L"> hasDynamicIconScaling=%d", g_hasDynamicIconScaling);

    if (!g_hasDynamicIconScaling || g_unloading) {
        TaskListButton_UpdateBadge_Original(pThis);
        return;
    }

    // Value 16 causes badges to be shown as a small dot. There are still some
    // glitches with the badges, e.g. switching from large icons to small icons
    // doesn't update from the badge to the dot, but new badges are shown as
    // dots with small icons. Fixing it might require hooking several additional
    // functions. Maybe one day...
    //
    // This hook handles UWP badges (e.g. Unigram).
    double* iconHeight = nullptr;
    double prevIconHeight;
    if (size_t iconHeightOffset = GetIconHeightOffset()) {
        iconHeight = (double*)((BYTE*)pThis + iconHeightOffset);
        prevIconHeight = *iconHeight;
        double newIconHeight = 24;
        Wh_Log(L"Setting iconHeight: %f->%f", prevIconHeight, newIconHeight);
        *iconHeight = newIconHeight;
    }

    TaskListButton_UpdateBadge_Original(pThis);

    if (iconHeight) {
        *iconHeight = prevIconHeight;
    }
}

using TaskListButton_UpdateMultiWindowClip_t = void(WINAPI*)(void* pThis);
TaskListButton_UpdateMultiWindowClip_t
    TaskListButton_UpdateMultiWindowClip_Original;
void WINAPI TaskListButton_UpdateMultiWindowClip_Hook(void* pThis) {
    Wh_Log(L"> hasDynamicIconScaling=%d", g_hasDynamicIconScaling);

    if (!g_hasDynamicIconScaling || g_unloading) {
        TaskListButton_UpdateMultiWindowClip_Original(pThis);
        return;
    }

    // The size which decides whether the clip has to be recreated is picked by
    // comparing the icon height against 16, which a customized icon size may
    // match by coincidence, so it gets the posture height.
    double* iconHeight = nullptr;
    double prevIconHeight;
    if (size_t iconHeightOffset = GetIconHeightOffset()) {
        iconHeight = (double*)((BYTE*)pThis + iconHeightOffset);
        prevIconHeight = *iconHeight;
        double newIconHeight = g_smallIconSize ? 16 : 24;
        Wh_Log(L"Setting iconHeight: %f->%f", prevIconHeight, newIconHeight);
        *iconHeight = newIconHeight;
    }

    TaskListButton_UpdateMultiWindowClip_Original(pThis);

    if (iconHeight) {
        *iconHeight = prevIconHeight;
    }
}

using TaskListButton_CreateMultiWindowClip_t = void(WINAPI*)(void* pThis);
TaskListButton_CreateMultiWindowClip_t
    TaskListButton_CreateMultiWindowClip_Original;
void WINAPI TaskListButton_CreateMultiWindowClip_Hook(void* pThis) {
    Wh_Log(L"> hasDynamicIconScaling=%d", g_hasDynamicIconScaling);

    if (!g_hasDynamicIconScaling || g_unloading) {
        TaskListButton_CreateMultiWindowClip_Original(pThis);
        return;
    }

    // The clip of the strip which marks a group of windows is picked the same
    // way. UpdateVisualStates calls this directly, without going through
    // UpdateMultiWindowClip.
    double* iconHeight = nullptr;
    double prevIconHeight;
    if (size_t iconHeightOffset = GetIconHeightOffset()) {
        iconHeight = (double*)((BYTE*)pThis + iconHeightOffset);
        prevIconHeight = *iconHeight;
        double newIconHeight = g_smallIconSize ? 16 : 24;
        Wh_Log(L"Setting iconHeight: %f->%f", prevIconHeight, newIconHeight);
        *iconHeight = newIconHeight;
    }

    TaskListButton_CreateMultiWindowClip_Original(pThis);

    if (iconHeight) {
        *iconHeight = prevIconHeight;
    }
}

void* TaskListButton_UpdateIconColumnDefinition_Original;

LONG GetMediumTaskbarButtonExtentOffset() {
    static LONG mediumTaskbarButtonExtentOffset = []() -> LONG {
#if defined(_M_X64)
        // Search for movsd followed by subsd. In newer builds with vertical
        // taskbar support, there may be an additional movsd without a matching
        // subsd above.
        //
        // f20f10b648030000 movsd   xmm6,mmword ptr [rsi+348h]
        // f20f5cb680030000 subsd   xmm6,mmword ptr [rsi+380h]
        // f20f5cb690030000 subsd   xmm6,mmword ptr [rsi+390h]

        const BYTE* start =
            (const BYTE*)TaskListButton_UpdateIconColumnDefinition_Original;
        const BYTE* end = start + 0x200;
        LONG offsetCandidate = 0;
        LONG offset = 0;
        for (const BYTE* p = start; p != end; p++) {
            if (p[0] == 0xF2 && p[1] == 0x0F && p[2] == 0x10 &&
                (p[3] & 0xC0) == 0x80) {
                offsetCandidate = *(LONG*)(p + 4);
            }

            if (p[0] == 0xF2 && p[1] == 0x44 && p[2] == 0x0F && p[3] == 0x10 &&
                (p[4] & 0xC0) == 0x80) {
                offsetCandidate = *(LONG*)(p + 5);
            }

            if (p[0] == 0xF2 && p[1] == 0x0F && p[2] == 0x5C &&
                (p[3] & 0xC0) == 0x80) {
                offset = offsetCandidate;
                break;
            }

            if (p[0] == 0xF2 && p[1] == 0x44 && p[2] == 0x0F && p[3] == 0x5C &&
                (p[4] & 0xC0) == 0x80) {
                offset = offsetCandidate;
                break;
            }
        }

        Wh_Log(L"mediumTaskbarButtonExtentOffset=0x%X", offset);
        return (offset < 0 || offset > 0xFFFF) ? 0 : offset;
#elif defined(_M_ARM64)
        // ...
        // fd41b670 ldr  d16,[x19,#0x368]
        // fd419e71 ldr  d17,[x19,#0x338]
        // 1e703a31 fsub d17,d17,d16
        // fd41be70 ldr  d16,[x19,#0x378]
        // 1e703a28 fsub d8,d17,d16
        const DWORD* start =
            (const DWORD*)TaskListButton_UpdateIconColumnDefinition_Original;
        const DWORD* end = start + 0x80;
        std::regex regexLdr(R"(ldr\s+(d\d+), \[(x\d+), #0x([0-9a-f]+)\])");
        std::regex regexLdrOther(R"(ldr\s+(d\d+),.*)");
        std::regex regexFsub(R"(fsub\s+d\d+, (d\d+), (d\d+))");
        struct {
            std::string reg;
            std::string regSrc;
            LONG offset;
        } ldrs[32];
        size_t ldrCount = 0;
        for (const DWORD* p = start; p != end; p++) {
            WH_DISASM_RESULT result;
            if (!Wh_Disasm((void*)p, &result)) {
                break;
            }

            std::string_view s = result.text;
            if (s == "ret") {
                break;
            }

            if (ldrCount == ARRAYSIZE(ldrs)) {
                Wh_Log(L"Too many ldr instructions");
                break;
            }

            std::match_results<std::string_view::const_iterator> matchLdr;
            if (std::regex_match(s.begin(), s.end(), matchLdr, regexLdr)) {
                // Wh_Log(L"%S", result.text);
                std::string reg = matchLdr[1];
                std::string regSrc = matchLdr[2];
                LONG offset = std::stoull(matchLdr[3], nullptr, 16);
                ldrs[ldrCount++] = {std::move(reg), std::move(regSrc), offset};
                continue;
            }

            std::match_results<std::string_view::const_iterator> matchLdrOther;
            if (std::regex_match(s.begin(), s.end(), matchLdrOther,
                                 regexLdrOther)) {
                // Wh_Log(L"%S", result.text);
                std::string reg = matchLdrOther[1];
                ldrs[ldrCount++] = {std::move(reg), std::string(), 0};
                continue;
            }

            std::match_results<std::string_view::const_iterator> matchFsub;
            if (std::regex_match(s.begin(), s.end(), matchFsub, regexFsub)) {
                // Wh_Log(L"%S", result.text);
                std::string regA = matchFsub[1];
                std::string regB = matchFsub[2];

                std::remove_reference_t<decltype(ldrs[0])>* ldrA = nullptr;
                std::remove_reference_t<decltype(ldrs[0])>* ldrB = nullptr;

                for (size_t i = 0; i < ldrCount; i++) {
                    const auto& [ldrReg, ldrRegSrc, ldrOffset] =
                        ldrs[ldrCount - 1 - i];
                    if (!ldrA && ldrReg == regA) {
                        ldrA = &ldrs[ldrCount - 1 - i];
                    }
                    if (!ldrB && ldrReg == regB) {
                        ldrB = &ldrs[ldrCount - 1 - i];
                    }
                }

                if (ldrA && ldrB && ldrA->regSrc == ldrB->regSrc) {
                    LONG offset = ldrA->offset;
                    Wh_Log(L"mediumTaskbarButtonExtentOffset=0x%X", offset);
                    return (offset < 0 || offset > 0xFFFF) ? 0 : offset;
                }
            }
        }
#else
#error "Unsupported architecture"
#endif

        Wh_Log(L"Error: mediumTaskbarButtonExtentOffset not found");
        return 0;
    }();

    return mediumTaskbarButtonExtentOffset;
}

void TaskListButton_UpdateIconColumnDefinition_InitOffsets() {
    GetMediumTaskbarButtonExtentOffset();
}

// UpdateVisualStates reads the icon height both as the posture marker and as
// the progress indicator size. It gets the posture height, and the progress
// indicator gets the customized height back.
thread_local double g_taskListButtonPostureIconHeight;
thread_local double g_taskListButtonCustomIconHeight;

using TaskListButton_UpdateVisualStates_t = void(WINAPI*)(void* pThis);
TaskListButton_UpdateVisualStates_t TaskListButton_UpdateVisualStates_Original;
void WINAPI TaskListButton_UpdateVisualStates_Hook(void* pThis) {
    

    if (TaskListButton_UpdateIconColumnDefinition_Original &&
        (g_applyingSettings || g_taskbarButtonWidthCustomized)) {
        LONG mediumTaskbarButtonExtentOffset =
            GetMediumTaskbarButtonExtentOffset();
        if (mediumTaskbarButtonExtentOffset) {
            bool updateButtonPadding = false;

            double* mediumTaskbarButtonExtent =
                (double*)((BYTE*)pThis + mediumTaskbarButtonExtentOffset);
            if (*mediumTaskbarButtonExtent >= 1 &&
                *mediumTaskbarButtonExtent < 10000) {
                double newValue =
                    g_unloading ? 44 : g_settings_tbiconsize.taskbarButtonWidth;
                if (newValue != *mediumTaskbarButtonExtent) {
                    Wh_Log(
                        L"Updating MediumTaskbarButtonExtent for "
                        L"TaskListButton: %f->%f",
                        *mediumTaskbarButtonExtent, newValue);
                    *mediumTaskbarButtonExtent = newValue;
                    updateButtonPadding = true;
                }
            }

            double* smallTaskbarButtonExtent =
                g_hasDynamicIconScaling ? mediumTaskbarButtonExtent - 1
                                        : nullptr;
            if (smallTaskbarButtonExtent && *smallTaskbarButtonExtent >= 1 &&
                *smallTaskbarButtonExtent < 10000) {
                double newValue =
                    g_unloading ? 32 : g_settings_tbiconsize.taskbarButtonWidthSmall;
                if (newValue != *smallTaskbarButtonExtent) {
                    Wh_Log(
                        L"Updating SmallTaskbarButtonExtent for "
                        L"TaskListButton: %f->%f",
                        *smallTaskbarButtonExtent, newValue);
                    *smallTaskbarButtonExtent = newValue;
                    updateButtonPadding = true;
                }
            }

            if (updateButtonPadding) {
                g_taskbarButtonWidthCustomized = true;
                TaskListButton_UpdateButtonPadding_Hook(pThis);
            }
        } else {
            Wh_Log(L"Error: mediumTaskbarButtonExtentOffset is invalid");
        }
    }

    double* iconHeight = nullptr;
    double prevIconHeight;
    if (g_hasDynamicIconScaling && !g_unloading) {
        if (size_t iconHeightOffset = GetIconHeightOffset()) {
            iconHeight = (double*)((BYTE*)pThis + iconHeightOffset);
            prevIconHeight = *iconHeight;
            double newIconHeight = g_smallIconSize ? 16 : 24;
            Wh_Log(L"Setting iconHeight: %f->%f", prevIconHeight,
                   newIconHeight);
            *iconHeight = newIconHeight;
            g_taskListButtonPostureIconHeight = newIconHeight;
            g_taskListButtonCustomIconHeight = prevIconHeight;
        }
    }

    TaskListButton_UpdateVisualStates_Original(pThis);

    if (iconHeight) {
        g_taskListButtonPostureIconHeight = 0;
        *iconHeight = prevIconHeight;
    }

    if (g_applyingSettings && !g_hasDynamicIconScaling) {
        FrameworkElement taskListButtonElement = nullptr;
        ((IUnknown*)pThis + 3)
            ->QueryInterface(winrt::guid_of<FrameworkElement>(),
                             winrt::put_abi(taskListButtonElement));
        if (taskListButtonElement) {
            if (auto iconPanelElement =
                    FindChildByName(taskListButtonElement, L"IconPanel")) {
                if (auto iconElement =
                        FindChildByName(iconPanelElement, L"Icon")) {
                    double iconSize = g_unloading ? 24 : g_settings_tbiconsize.iconSize;
                    iconElement.Width(iconSize);
                    iconElement.Height(iconSize);
                }
            }
        }
    }
  // A button was created, removed or restyled: the cluster width changed, so the dock
  // has to re-lay out. This hook fires for every button update (the taskbar.dll
  // CTaskBand hooks do not install on this build), and the request is debounced, so
  // the extra calls collapse into one re-apply.
  ApplySettingsFromTaskbarThreadIfRequired();
}

// Taskbar extensions, such as the search button, size their icons with the
// height the host keeps, so it stays customized. UpdateDefaultWidth is the only
// place which uses it as a posture marker, so only it gets the stock height.
using TaskbarComponentHost_IconHeight_t = void(WINAPI*)(void* pThis,
                                                        double height);
TaskbarComponentHost_IconHeight_t TaskbarComponentHost_IconHeight_Original;

size_t GetTaskbarComponentHostIconHeightOffset() {
    static size_t iconHeightOffset = []() -> size_t {
        if (!TaskbarComponentHost_IconHeight_Original) {
            Wh_Log(L"Error: TaskbarComponentHost_IconHeight_Original is null");
            return 0;
        }

        // The setter compares the member before assigning it, so the offset
        // is taken from that load.
        size_t offset =
#if defined(_M_X64)
            OffsetFromAssemblyRegex(
                (void*)TaskbarComponentHost_IconHeight_Original, 0,
                std::regex(R"(movsd xmm\d+, qword ptr \[rcx\+0x([0-9a-f]+)\])",
                           std::regex_constants::icase),
                30);
#elif defined(_M_ARM64)
            OffsetFromAssemblyRegex(
                (void*)TaskbarComponentHost_IconHeight_Original, 0,
                std::regex(R"(ldr\s+d\d+, \[x\d+, #0x([0-9a-f]+)\])",
                           std::regex_constants::icase),
                30);
#else
#error "Unsupported architecture"
#endif
        Wh_Log(L"taskbarComponentHostIconHeightOffset=0x%X", offset);
        return offset > 0xFFFF ? 0 : offset;
    }();

    return iconHeightOffset;
}

void TaskbarComponentHost_IconHeight_InitOffsets() {
    GetTaskbarComponentHostIconHeightOffset();
}

using TaskbarComponentHost_UpdateDefaultWidth_t = void(WINAPI*)(void* pThis);
TaskbarComponentHost_UpdateDefaultWidth_t
    TaskbarComponentHost_UpdateDefaultWidth_Original;
void WINAPI TaskbarComponentHost_UpdateDefaultWidth_Hook(void* pThis) {
    Wh_Log(L"> hasDynamicIconScaling=%d", g_hasDynamicIconScaling);

    double* iconHeight = nullptr;
    double prevIconHeight;
    if (g_hasDynamicIconScaling && !g_unloading) {
        if (size_t iconHeightOffset =
                GetTaskbarComponentHostIconHeightOffset()) {
            iconHeight = (double*)((BYTE*)pThis + iconHeightOffset);
            prevIconHeight = *iconHeight;
            double newIconHeight = g_smallIconSize ? 16 : 24;
            Wh_Log(L"Setting iconHeight: %f->%f", prevIconHeight,
                   newIconHeight);
            *iconHeight = newIconHeight;
        }
    }

    TaskbarComponentHost_UpdateDefaultWidth_Original(pThis);

    if (iconHeight) {
        *iconHeight = prevIconHeight;
    }
}

using ExperienceToggleButton_IconHeight_get_t = double(WINAPI*)(void* pThis);
ExperienceToggleButton_IconHeight_get_t
    ExperienceToggleButton_IconHeight_get_Original;

using ExperienceToggleButton_IconHeight_set_t = void(WINAPI*)(void* pThis,
                                                              double height);
ExperienceToggleButton_IconHeight_set_t
    ExperienceToggleButton_IconHeight_set_Original;

// The icon height setter calls UpdateButtonPadding, reentering the hook below,
// where the flag suppresses it: the padding is calculated with the posture
// height anyway.
thread_local bool g_inExperienceToggleButton_IconHeight;

void SetExperienceToggleButtonIconHeight(void* pThis, double height) {
    g_inExperienceToggleButton_IconHeight = true;
    ExperienceToggleButton_IconHeight_set_Original(pThis, height);
    g_inExperienceToggleButton_IconHeight = false;
}

// The widget content is laid out for the stock icon size, so its margins are
// scaled to the customized one.
void UpdateAugmentedEntryPointContent(FrameworkElement panelElement) {
    FrameworkElement augmentedEntryPointContentGrid =
        FindChildByName(panelElement, L"AugmentedEntryPointContentGrid");
    if (!augmentedEntryPointContentGrid) {
        return;
    }

    double marginValue = static_cast<double>(40 - g_settings_tbiconsize.iconSize) / 2;
    if (marginValue < 0) {
        marginValue = 0;
    }

    EnumChildElements(augmentedEntryPointContentGrid, [marginValue](
                                                          FrameworkElement
                                                              child) {
        if (winrt::get_class_name(child) != L"Windows.UI.Xaml.Controls.Grid") {
            return false;
        }

        FrameworkElement panelGrid =
            FindChildByClassName(child, L"Windows.UI.Xaml.Controls.Grid");
        if (!panelGrid) {
            return false;
        }

        FrameworkElement panel = FindChildByClassName(
            panelGrid, L"AdaptiveCards.Rendering.Uwp.WholeItemsPanel");
        if (!panel) {
            return false;
        }

        Wh_Log(L"Processing %f x %f widget", panelGrid.Width(),
               panelGrid.Height());

        double labelsTopBorderExtraMargin = 0;

        bool widePanel = panelGrid.Width() > panelGrid.Height();
        if (widePanel) {
            auto margin = Thickness{3, 3, 3, 3};

            if (!g_unloading && marginValue <= 3) {
                labelsTopBorderExtraMargin = 3 - marginValue;
                margin.Left = marginValue;
                margin.Top = marginValue;

                // Logically these should be marginValue too, but having no
                // right/bottom margin doesn't seem to matter, while having
                // values which are too tight sometimes cause the icon to
                // disappear for some reason. Relevant issue:
                // https://github.com/ramensoftware/windhawk-mods/issues/726
                margin.Right = 0;
                margin.Bottom = 0;
            }

            Wh_Log(L"Setting Margin=%f,%f,%f,%f for panel", margin.Left,
                   margin.Top, margin.Right, margin.Bottom);

            panel.Margin(margin);

            panelGrid.VerticalAlignment(g_unloading
                                            ? VerticalAlignment::Stretch
                                            : VerticalAlignment::Center);
        } else {
            auto margin = Thickness{8, 8, 8, 8};

            if (!g_unloading) {
                margin.Left = marginValue;
                margin.Top = marginValue;

                // Logically these should be marginValue too, but having no
                // right/bottom margin doesn't seem to matter, while having
                // values which are too tight sometimes cause the icon to
                // disappear for some reason. Relevant issue:
                // https://github.com/ramensoftware/windhawk-mods/issues/726
                margin.Right = 0;
                margin.Bottom = 0;

                if (g_taskbarHeight < 48) {
                    margin.Top -= static_cast<double>(48 - g_taskbarHeight) / 2;
                    if (margin.Top < 0) {
                        margin.Top = 0;
                    }
                }
            }

            Wh_Log(L"Setting Margin=%f,%f,%f,%f for panel", margin.Left,
                   margin.Top, margin.Right, margin.Bottom);

            panel.Margin(margin);
        }

        FrameworkElement tickerGrid = panel;
        if ((tickerGrid = FindChildByClassName(
                 tickerGrid, L"Windows.UI.Xaml.Controls.Border")) &&
            (tickerGrid = FindChildByClassName(
                 tickerGrid, L"AdaptiveCards.Rendering.Uwp.WholeItemsPanel")) &&
            (tickerGrid = FindChildByClassName(
                 tickerGrid, L"Windows.UI.Xaml.Controls.Grid"))) {
            // OK.
        } else {
            return false;
        }

        double badgeMaxValue = g_unloading ? 24 : 40 - marginValue * 2;

        FrameworkElement badgeSmall = tickerGrid;
        if ((badgeSmall = FindChildByName(badgeSmall, L"SmallTicker1")) &&
            (badgeSmall = FindChildByClassName(
                 badgeSmall, L"AdaptiveCards.Rendering.Uwp.WholeItemsPanel")) &&
            (badgeSmall =
                 FindChildByName(badgeSmall, L"BadgeAnchorSmallTicker"))) {
            Wh_Log(L"Setting MaxWidth=%f, MaxHeight=%f for small badge",
                   badgeMaxValue, badgeMaxValue);

            badgeSmall.MaxWidth(badgeMaxValue);
            badgeSmall.MaxHeight(badgeMaxValue);
        }

        FrameworkElement badgeLarge = tickerGrid;
        if ((badgeLarge = FindChildByName(badgeLarge, L"LargeTicker1")) &&
            (badgeLarge = FindChildByClassName(
                 badgeLarge, L"AdaptiveCards.Rendering.Uwp.WholeItemsPanel")) &&
            (badgeLarge =
                 FindChildByName(badgeLarge, L"BadgeAnchorLargeTicker"))) {
            Wh_Log(L"Setting MaxWidth=%f, MaxHeight=%f for large badge",
                   badgeMaxValue, badgeMaxValue);

            badgeLarge.MaxWidth(badgeMaxValue);
            badgeLarge.MaxHeight(badgeMaxValue);
        }

        FrameworkElement labelsBorder = tickerGrid;
        if ((labelsBorder = FindChildByName(labelsBorder, L"LargeTicker2"))) {
            auto margin = Thickness{0, labelsTopBorderExtraMargin, 0, 0};

            Wh_Log(L"Setting Margin=%f,%f,%f,%f for labels border", margin.Left,
                   margin.Top, margin.Right, margin.Bottom);

            labelsBorder.Margin(margin);
        }

        return false;
    });
}

using ExperienceToggleButton_UpdateButtonPadding_t = void(WINAPI*)(void* pThis);
ExperienceToggleButton_UpdateButtonPadding_t
    ExperienceToggleButton_UpdateButtonPadding_Original;
void WINAPI ExperienceToggleButton_UpdateButtonPadding_Hook(void* pThis) {
    

    if (g_inExperienceToggleButton_IconHeight) {
        return;
    }

    // The button extent and the padding are picked by comparing the icon height
    // against the stock 16 and 32, which a customized icon size matches by
    // coincidence, so it gets the posture height. The setter applies the height
    // to the icon element as well, hence the restore right after.
    std::optional<double> prevIconHeight;
    if (g_hasDynamicIconScaling && !g_unloading &&
        ExperienceToggleButton_IconHeight_get_Original &&
        ExperienceToggleButton_IconHeight_set_Original) {
        double postureIconHeight = g_smallIconSize ? 16 : 24;
        double iconHeight =
            ExperienceToggleButton_IconHeight_get_Original(pThis);
        if (iconHeight != postureIconHeight) {
            Wh_Log(L"Setting iconHeight: %f->%f", iconHeight,
                   postureIconHeight);
            prevIconHeight = iconHeight;
            SetExperienceToggleButtonIconHeight(pThis, postureIconHeight);
        }
    }

    ExperienceToggleButton_UpdateButtonPadding_Original(pThis);

    if (prevIconHeight) {
        SetExperienceToggleButtonIconHeight(pThis, *prevIconHeight);
    }

    FrameworkElement toggleButtonElement = nullptr;
    ((IUnknown**)pThis)[1]->QueryInterface(winrt::guid_of<FrameworkElement>(),
                                           winrt::put_abi(toggleButtonElement));
    if (!toggleButtonElement) {
        return;
    }

    auto panelElement =
        FindChildByName(toggleButtonElement, L"ExperienceToggleButtonRootPanel")
            .try_as<Controls::Grid>();
    if (!panelElement) {
        return;
    }

    auto className = winrt::get_class_name(toggleButtonElement);

    // AugmentedEntryPointButton::UpdateButtonPadding has no exit of its own,
    // it tail calls this one, so the widgets button arrives here as well.
    if (className == L"Taskbar.AugmentedEntryPointButton") {
        UpdateAugmentedEntryPointContent(panelElement);
        return;
    }

    if (g_hasDynamicIconScaling && g_unloading) {
        return;
    }

    double defaultWidthExtra = -4;

    if (className == L"Taskbar.ExperienceToggleButton") {
        auto automationId = Automation::AutomationProperties::GetAutomationId(
            toggleButtonElement);
        if (automationId == L"StartButton") {
            defaultWidthExtra = -3;
        }
    } else if (className == L"Taskbar.SearchBoxButton") {
        // Only if search icon and not a search box.
        if (panelElement.Margin() != Thickness{}) {
            return;
        }
    } else {
        return;
    }

    double buttonWidth = panelElement.Width();
    if (!(buttonWidth > 0)) {
        return;
    }

    // For the start button, the padding is different depending on the alignment
    // of the taskbar (left/center).
    auto buttonPadding = panelElement.Padding();

    double defaultWidth = g_smallIconSize ? 32 : 44;
    double overrideWidth =
        g_unloading ? defaultWidth
                    : (g_smallIconSize ? g_settings_tbiconsize.taskbarButtonWidthSmall
                                       : g_settings_tbiconsize.taskbarButtonWidth);

    double newWidth = overrideWidth + buttonPadding.Left + buttonPadding.Right +
                      defaultWidthExtra;
    if (newWidth != buttonWidth) {
        Wh_Log(L"Updating MediumTaskbarButtonExtent for %s: %f->%f",
               className.c_str(), buttonWidth, newWidth);
        panelElement.Width(newWidth);
    }
}

// The search box sizes the icon next to its text with the same property, so
// only the icon-only button gets the customized icon size. The template, which
// the button width code tells the modes apart by, isn't applied when the
// taskbar first hands the icon height over, so the class name is used here.
bool IsSearchIconButton(void* pThis) {
    FrameworkElement buttonElement = nullptr;
    ((IUnknown**)pThis)[1]->QueryInterface(winrt::guid_of<FrameworkElement>(),
                                           winrt::put_abi(buttonElement));
    if (!buttonElement) {
        return false;
    }

    return winrt::get_class_name(buttonElement) !=
           L"SearchUx.SearchUI.SearchBoxButton";
}

// The search button sizes its icon with the icon height it's bound to, which
// the taskbar hands over as the stock height of the current posture.
using SearchButtonBase_IconHeight_t = void(WINAPI*)(void* pThis, double height);
SearchButtonBase_IconHeight_t SearchButtonBase_IconHeight_Original;

// The icon height property setter ends with a virtual call to
// UpdateButtonPadding, so setting it reenters the hook below. The padding is
// calculated there with the posture height anyway, and the nested run of the
// restoring call would only put the customized height back in its place.
thread_local bool g_inSearchButtonBase_IconHeight;

void SetSearchButtonIconHeight(void* pThis, double height) {
    g_inSearchButtonBase_IconHeight = true;
    SearchButtonBase_IconHeight_Original(pThis, height);
    g_inSearchButtonBase_IconHeight = false;
}

void WINAPI SearchButtonBase_IconHeight_Hook(void* pThis, double height) {
    Wh_Log(L"> height=%f", height);

    if (!g_unloading && IsSearchIconButton(pThis)) {
        double iconSize =
            g_smallIconSize ? g_settings_tbiconsize.iconSizeSmall : g_settings_tbiconsize.iconSize;
        if (height != iconSize) {
            Wh_Log(L"Setting height: %f->%f", height, iconSize);
            height = iconSize;
        }
    }

    SearchButtonBase_IconHeight_Original(pThis, height);
}

Controls::Grid GetSearchButtonRootPanel(FrameworkElement buttonElement) {
    auto panelElement =
        FindChildByName(buttonElement, L"SearchBoxButtonRootPanel")
            .try_as<Controls::Grid>();
    if (!panelElement) {
        return nullptr;
    }

    // Only if search icon and not a search box.
    if (FindChildByName(panelElement, L"SearchBoxTextBlock")) {
        return nullptr;
    }

    return panelElement;
}

void SetSearchButtonRootPanelWidth(Controls::Grid panelElement) {
    double buttonWidth = panelElement.Width();
    if (!(buttonWidth > 0)) {
        return;
    }

    auto buttonPadding = panelElement.Padding();

    double defaultWidth = g_smallIconSize ? 32 : 44;
    double overrideWidth =
        g_unloading ? defaultWidth
                    : (g_smallIconSize ? g_settings_tbiconsize.taskbarButtonWidthSmall
                                       : g_settings_tbiconsize.taskbarButtonWidth);

    double newWidth =
        overrideWidth + buttonPadding.Left + buttonPadding.Right - 4;
    if (newWidth != buttonWidth) {
        Wh_Log(L"Updating MediumTaskbarButtonExtent: %f->%f", buttonWidth,
               newWidth);
        panelElement.Width(newWidth);
    }
}

// The search button applies the button extent to its root panel on template
// apply and on icon height changes, neither of which a settings change has to
// go through, so the width is applied again in the measure pass.
using SearchButtonBase_MeasureOverride_t =
    int(WINAPI*)(void* pThis,
                 winrt::Windows::Foundation::Size size,
                 winrt::Windows::Foundation::Size* resultSize);
SearchButtonBase_MeasureOverride_t SearchButtonBase_MeasureOverride_Original;
int WINAPI SearchButtonBase_MeasureOverride_Hook(
    void* pThis,
    winrt::Windows::Foundation::Size size,
    winrt::Windows::Foundation::Size* resultSize) {
    

    FrameworkElement buttonElement = nullptr;
    ((IUnknown*)pThis)
        ->QueryInterface(winrt::guid_of<FrameworkElement>(),
                         winrt::put_abi(buttonElement));
    if (buttonElement) {
        if (auto panelElement = GetSearchButtonRootPanel(buttonElement)) {
            SetSearchButtonRootPanelWidth(panelElement);
        }
    }

    return SearchButtonBase_MeasureOverride_Original(pThis, size, resultSize);
}

using SearchButtonBase_UpdateButtonPadding_t = void(WINAPI*)(void* pThis);
SearchButtonBase_UpdateButtonPadding_t
    SearchButtonBase_UpdateButtonPadding_Original;
void WINAPI SearchButtonBase_UpdateButtonPadding_Hook(void* pThis) {
    

    if (g_inSearchButtonBase_IconHeight) {
        return;
    }

    // The button extent and the padding are picked by comparing the icon height
    // against the stock 32, which a customized icon size matches by
    // coincidence, so the button is laid out for a posture the rest of the
    // taskbar isn't in, most visibly on a vertical taskbar, which takes the
    // extent for its height. Hand it the stock height of the current posture,
    // which the property setter also applies to the icon element, so restore it
    // right after.
    std::optional<double> prevIconHeight;
    if (!g_unloading && SearchButtonBase_IconHeight_Original &&
        IsSearchIconButton(pThis)) {
        double postureIconHeight = g_smallIconSize ? 16 : 24;
        // Every write of the property goes through the hook above, so the
        // customized icon size is the height the button has.
        double iconHeight =
            g_smallIconSize ? g_settings_tbiconsize.iconSizeSmall : g_settings_tbiconsize.iconSize;
        if (iconHeight != postureIconHeight) {
            Wh_Log(L"Setting iconHeight: %f->%f", iconHeight,
                   postureIconHeight);
            prevIconHeight = iconHeight;
            SetSearchButtonIconHeight(pThis, postureIconHeight);
        }
    }

    SearchButtonBase_UpdateButtonPadding_Original(pThis);

    if (prevIconHeight) {
        SetSearchButtonIconHeight(pThis, *prevIconHeight);
    }

    if (g_hasDynamicIconScaling && g_unloading) {
        return;
    }

    FrameworkElement toggleButtonElement = nullptr;
    ((IUnknown**)pThis)[1]->QueryInterface(winrt::guid_of<FrameworkElement>(),
                                           winrt::put_abi(toggleButtonElement));
    if (!toggleButtonElement) {
        return;
    }

    auto panelElement = GetSearchButtonRootPanel(toggleButtonElement);
    if (!panelElement) {
        return;
    }

    SetSearchButtonRootPanelWidth(panelElement);
}

// The hooked setters are folded with the ones of other element types, and other
// elements are given the posture height as well, such as the running indicator,
// whose small posture extent is 16.
bool IsProgressBarPostureWidth(void* pThis, double width) {
    return g_taskListButtonPostureIconHeight &&
           width == g_taskListButtonPostureIconHeight &&
           IsRuntimeClass(pThis, L"Microsoft.UI.Xaml.Controls.ProgressBar");
}

using ProgressBar_Width_t = void(WINAPI*)(void* pThis, double width);
ProgressBar_Width_t ProgressBar_Width_Original;
void WINAPI ProgressBar_Width_Hook(void* pThis, double width) {
    Wh_Log(L"> width=%f", width);

    if (IsProgressBarPostureWidth(pThis, width)) {
        width = g_taskListButtonCustomIconHeight;
        Wh_Log(L"Setting width: %f->%f", g_taskListButtonPostureIconHeight,
               width);
    }

    ProgressBar_Width_Original(pThis, width);
}

// The width setter in builds with newer C++/WinRT versions.
FrameworkElement_SetDouble_t ProgressBar_SetDouble_Original;
void WINAPI ProgressBar_SetDouble_Hook(void* pThis,
                                       void* method,
                                       double* value) {
    if (IsProgressBarPostureWidth(pThis, *value) &&
        GetVcallThunkVtableOffset(method) == kFrameworkElementPutWidthOffset) {
        double width = g_taskListButtonCustomIconHeight;
        Wh_Log(L"Setting width: %f->%f", *value, width);
        ProgressBar_SetDouble_Original(pThis, method, &width);
        return;
    }

    ProgressBar_SetDouble_Original(pThis, method, value);
}

using SHAppBarMessage_t = decltype(&SHAppBarMessage);
SHAppBarMessage_t SHAppBarMessage_Original;
auto WINAPI SHAppBarMessage_Hook(DWORD dwMessage, PAPPBARDATA pData) {
    auto ret = SHAppBarMessage_Original(dwMessage, pData);

    // This is used to position secondary taskbars.
    if (dwMessage == ABM_QUERYPOS && ret && !IsVerticalTaskbar() &&
        g_taskbarHeight) {
        

        HMONITOR monitor = (HMONITOR)GetProp(pData->hWnd, L"TaskbarMonitor");
        UINT dpiX = 0;
        UINT dpiY = 0;

        if (monitor) {
            GetDpiForMonitor(monitor, MDT_DEFAULT, &dpiX, &dpiY);
        }

        if (dpiY) {
            pData->rc.top =
                pData->rc.bottom - MulDiv(g_taskbarHeight, dpiY, 96);
        } else {
            Wh_Log(
                L"Error: Can't get monitor DPI: monitor=%p, window=%08X (%s)",
                monitor, (DWORD)(DWORD_PTR)pData->hWnd,
                [pData] {
                    WCHAR className[64] = L"";
                    GetClassName(pData->hWnd, className, ARRAYSIZE(className));
                    return std::wstring(className);
                }()
                    .c_str());
        }
    }

    return ret;
}

using SendMessageTimeoutW_t = decltype(&SendMessageTimeoutW);
SendMessageTimeoutW_t SendMessageTimeoutW_Original;
LRESULT WINAPI SendMessageTimeoutW_Hook(HWND hWnd,
                                        UINT Msg,
                                        WPARAM wParam,
                                        LPARAM lParam,
                                        UINT fuFlags,
                                        UINT uTimeout,
                                        PDWORD_PTR lpdwResult) {
    if (g_shellIconLoaderV2_LoadAsyncIcon__ResumeCoro_ThreadId ==
            GetCurrentThreadId() &&
        !g_unloading && Msg == WM_GETICON && wParam == ICON_BIG &&
        (g_smallIconSize ? g_settings_tbiconsize.iconSizeSmall : g_settings_tbiconsize.iconSize) <=
            16) {
        
        wParam = ICON_SMALL2;
    }

    LRESULT ret = SendMessageTimeoutW_Original(hWnd, Msg, wParam, lParam,
                                               fuFlags, uTimeout, lpdwResult);

    return ret;
}

void LoadSettingsTBIconSize() {
    g_settings_tbiconsize.taskbarHeight = Wh_GetIntSetting(L"TaskbarHeight");
    if (g_settings_tbiconsize.taskbarHeight <= 0) g_settings_tbiconsize.taskbarHeight = 78;
    g_settings_tbiconsize.taskbarHeight = abs(g_settings_tbiconsize.taskbarHeight);
    if (g_settings_tbiconsize.taskbarHeight > 200) g_settings_tbiconsize.taskbarHeight = 200;
    if (g_settings_tbiconsize.taskbarHeight < 44) g_settings_tbiconsize.taskbarHeight = 44;
    int TaskbarOffsetY = abs(Wh_GetIntSetting(L"TaskbarOffsetY"));
    int heightExpansion = ((Wh_GetIntSetting(L"FlatTaskbarBottomCorners") || Wh_GetIntSetting(L"FullWidthTaskbarBackground")) ? 0 : (abs(TaskbarOffsetY) * 2));
    g_settings_tbiconsize.taskbarHeight = g_settings_tbiconsize.taskbarHeight + heightExpansion;

    g_settings_tbiconsize.iconSize = Wh_GetIntSetting(L"TaskbarIconSize");
    if (g_settings_tbiconsize.iconSize <= 0) g_settings_tbiconsize.iconSize = 44;

    g_settings_tbiconsize.taskbarButtonWidth = Wh_GetIntSetting(L"TaskbarButtonSize");
    if (g_settings_tbiconsize.taskbarButtonWidth <= 0) g_settings_tbiconsize.taskbarButtonWidth = 74;

    g_settings_tbiconsize.iconSizeSmall = Wh_GetIntSetting(L"IconSizeSmall");
    if (g_settings_tbiconsize.iconSizeSmall <= 0) g_settings_tbiconsize.iconSizeSmall = 16;

    g_settings_tbiconsize.taskbarButtonWidthSmall =
        Wh_GetIntSetting(L"TaskbarButtonWidthSmall");
    if (g_settings_tbiconsize.taskbarButtonWidthSmall <= 0)
        g_settings_tbiconsize.taskbarButtonWidthSmall = 32;
}

HWND FindCurrentProcessTaskbarWnd() {
    HWND hTaskbarWnd = nullptr;

    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            DWORD dwProcessId;
            WCHAR className[32];
            if (GetWindowThreadProcessId(hWnd, &dwProcessId) &&
                dwProcessId == GetCurrentProcessId() &&
                GetClassName(hWnd, className, ARRAYSIZE(className)) &&
                _wcsicmp(className, L"Shell_TrayWnd") == 0) {
                *reinterpret_cast<HWND*>(lParam) = hWnd;
                return FALSE;
            }
            return TRUE;
        },
        reinterpret_cast<LPARAM>(&hTaskbarWnd));

    return hTaskbarWnd;
}

bool ProtectAndMemcpy(DWORD protect, void* dst, const void* src, size_t size) {
    DWORD oldProtect;
    if (!VirtualProtect(dst, size, protect, &oldProtect)) {
        return false;
    }

    memcpy(dst, src, size);
    VirtualProtect(dst, size, oldProtect, &oldProtect);
    return true;
}

void ApplySettingsTBIconSize(int taskbarHeight) {
    if (taskbarHeight < 2) {
        taskbarHeight = 2;
    }

    HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd();
    if (!hTaskbarWnd) {
        Wh_Log(L"No taskbar found");
        g_taskbarHeight = taskbarHeight;
        return;
    }
    g_cachedPrimaryTaskbarWnd.store(hTaskbarWnd, std::memory_order_relaxed);

    Wh_Log(L"Applying settings for taskbar %08X",
           (DWORD)(DWORD_PTR)hTaskbarWnd);

    if (!g_taskbarHeight) {
        g_taskbarHeight = g_originalTaskbarHeight;
    }

    if (!g_taskbarHeight) {
        RECT taskbarRect{};
        GetWindowRect(hTaskbarWnd, &taskbarRect);

        HMONITOR monitor = (HMONITOR)GetProp(hTaskbarWnd, L"TaskbarMonitor");
        UINT dpiX = 0;
        UINT dpiY = 0;

        if (monitor) {
            GetDpiForMonitor(monitor, MDT_DEFAULT, &dpiX, &dpiY);
        }

        if (!dpiY) {
            Wh_Log(L"Error: Can't get monitor DPI: monitor=%p, window=%08X",
                   monitor, (DWORD)(DWORD_PTR)hTaskbarWnd);
            dpiY = 96;
        }

        g_taskbarHeight =
            MulDiv(taskbarRect.bottom - taskbarRect.top, 96, dpiY);
    }

    const ULONGLONG tTbTotal0 = GetTickCount64();
    const int preHeight = g_taskbarHeight;
    int64_t preWmMs = 0;
    int64_t sendWmMs = 0;
    int64_t waitMeasureMs = 0;
    int64_t send0452Ms = 0;
    g_lastHandleSettingOrigMs = 0;
    g_lastStuckTrayChangeMs = 0;

    const bool isVertical = IsVerticalTaskbar();
    g_applyingSettings = true;

    if (!isVertical && taskbarHeight == g_taskbarHeight) {
        const ULONGLONG tPre0 = GetTickCount64();
        if (HANDLE ev = EnsureMeasureOverrideDoneEvent()) {
            ResetEvent(ev);
        }
        g_pendingMeasureOverride = true;

        // Temporarily change the height to force a UI refresh.
        g_taskbarHeight = taskbarHeight - 1;
        if (!TaskbarConfiguration_GetFrameSize_Original &&
            double_48_value_Original) {
            double tempTaskbarHeight = g_taskbarHeight;
            ProtectAndMemcpy(PAGE_READWRITE, double_48_value_Original,
                             &tempTaskbarHeight, sizeof(double));
        }

        // Trigger TrayUI::_HandleSettingChange.
        SendMessage(hTaskbarWnd, WM_SETTINGCHANGE, SPI_SETLOGICALDPIOVERRIDE,
                    0);

        // Wait for the change to apply before issuing the second step.
        WaitForPendingMeasureOverride(3000);
        preWmMs = static_cast<int64_t>(GetTickCount64() - tPre0);
    }

    g_pendingMeasureOverride = true;

    g_taskbarHeight = taskbarHeight;
    if (!TaskbarConfiguration_GetFrameSize_Original &&
        double_48_value_Original) {
        double tempTaskbarHeight = g_taskbarHeight;
        ProtectAndMemcpy(PAGE_READWRITE, double_48_value_Original,
                         &tempTaskbarHeight, sizeof(double));
    }

    // Trigger TrayUI::_HandleSettingChange.
    const ULONGLONG tWm0 = GetTickCount64();
    void* trayUI =
        g_unloading.load() ? g_trayUIInstance.load(std::memory_order_acquire)
                           : nullptr;
    if (trayUI && TrayUI__HandleSettingChange_Original &&
        TrayUI__StuckTrayChange_Original) {
        struct DirectTrayChangeParam {
            void* trayUI;
            void* hWnd;
        } param{
            .trayUI = trayUI,
            .hWnd = hTaskbarWnd,
        };
        RunFromWindowThread(
            hTaskbarWnd,
            [](void* rawParam) {
                auto* p = static_cast<DirectTrayChangeParam*>(rawParam);
                const ULONGLONG t0 = GetTickCount64();
                TrayUI__HandleSettingChange_Original(
                    p->trayUI, p->hWnd,
                    reinterpret_cast<void*>(
                        static_cast<uintptr_t>(WM_SETTINGCHANGE)),
                    reinterpret_cast<void*>(
                        static_cast<uintptr_t>(SPI_SETLOGICALDPIOVERRIDE)),
                    nullptr);
                const ULONGLONG t1 = GetTickCount64();
                g_lastHandleSettingOrigMs = static_cast<int64_t>(t1 - t0);
                TrayUI__StuckTrayChange_Original(p->trayUI);
                g_lastStuckTrayChangeMs =
                    static_cast<int64_t>(GetTickCount64() - t1);
            },
            &param);
    } else {
        SendMessage(hTaskbarWnd, WM_SETTINGCHANGE, SPI_SETLOGICALDPIOVERRIDE,
                    0);
    }
    sendWmMs = static_cast<int64_t>(GetTickCount64() - tWm0);

    g_pendingMeasureOverride = false;
    if (HANDLE ev = g_measureOverrideDoneEvent.load(std::memory_order_acquire)) {
        SetEvent(ev);
    }

    if (!g_hasDynamicIconScaling) {
        HWND hReBarWindow32 =
            FindWindowEx(hTaskbarWnd, nullptr, L"ReBarWindow32", nullptr);
        if (hReBarWindow32) {
            HWND hMSTaskSwWClass =
                FindWindowEx(hReBarWindow32, nullptr, L"MSTaskSwWClass", nullptr);
            if (hMSTaskSwWClass) {
                // Trigger CTaskBand::_HandleSyncDisplayChange.
                const ULONGLONG t0452 = GetTickCount64();
                SendMessage(hMSTaskSwWClass, 0x452, 3, 0);
                send0452Ms = static_cast<int64_t>(GetTickCount64() - t0452);
            }
        }
    }

    g_applyingSettings = false;
    {
        wchar_t line[320];
        swprintf_s(
            line,
            L"tbicon-timing: unloading=%d from=%d to=%d pre_wm=%lldms send_wm=%lldms "
            L"handle_orig=%lldms stuck_tray=%lldms wait_measure=%lldms send_0452=%lldms total=%lldms",
            g_unloading.load() ? 1 : 0, preHeight, taskbarHeight,
            static_cast<long long>(preWmMs),
            static_cast<long long>(sendWmMs),
            static_cast<long long>(g_lastHandleSettingOrigMs.load()),
            static_cast<long long>(g_lastStuckTrayChangeMs.load()),
            static_cast<long long>(waitMeasureMs),
            static_cast<long long>(send0452Ms),
            static_cast<long long>(GetTickCount64() - tTbTotal0));
        AppendTextTrace(line);
    }
}

bool HookSystemTraySymbols(HMODULE module) {
    // SystemTray.dll
    WindhawkUtils::SYMBOL_HOOK symbolHooks[] = {
        {
            {LR"(public: __cdecl winrt::impl::consume_WindowsUdk_UI_Shell_ITaskbarSettings<struct winrt::WindowsUdk::UI::Shell::ITaskbarSettings>::Size(void)const )"},
            &TaskbarSettings_Size_SystemTray_Original,
            TaskbarSettings_Size_SystemTray_Hook,
            true,  // Missing in older Windows 11 versions.
        },
        {
            {LR"(private: double __cdecl winrt::SystemTray::implementation::SystemTrayController::GetFrameSize(enum winrt::WindowsUdk::UI::Shell::TaskbarSize))"},
            &SystemTrayController_GetFrameSize_Original,
            SystemTrayController_GetFrameSize_Hook,
            true,  // From Windows 11 version 22H2, inlined sometimes.
        },
        {
            {LR"(private: double __cdecl winrt::SystemTray::implementation::SystemTraySecondaryController::GetFrameSize(enum winrt::WindowsUdk::UI::Shell::TaskbarSize))"},
            &SystemTraySecondaryController_GetFrameSize_Original,
            SystemTraySecondaryController_GetFrameSize_Hook,
            true,  // From Windows 11 version 22H2.
        },
        {
            {LR"(private: void __cdecl winrt::SystemTray::implementation::SystemTrayController::UpdateFrameSize(void))"},
            &SystemTrayController_UpdateFrameSize_SymbolAddress,
            nullptr,  // Hooked manually, we need the symbol address.
            true,     // Missing in older Windows 11 versions.
        },
        {
            {LR"(private: void __cdecl winrt::SystemTray::implementation::SystemTraySecondaryController::UpdateFrameSize(void))"},
            &SystemTraySecondaryController_UpdateFrameSize_Original,
            SystemTraySecondaryController_UpdateFrameSize_Hook,
            true,  // Missing in older Windows 11 versions.
        },
        {
            {LR"(public: __cdecl winrt::impl::consume_Windows_UI_Xaml_IFrameworkElement<struct winrt::SystemTray::SystemTrayFrame>::Height(double)const )"},
            &SystemTrayFrame_Height_Original,
            SystemTrayFrame_Height_Hook,
            true,  // From Windows 11 version 22H2.
        },
        {
            {LR"(void __cdecl winrt::impl::consume_general<struct winrt::Windows::UI::Xaml::IFrameworkElement,struct winrt::SystemTray::SystemTrayFrame,int (__cdecl winrt::impl::abi<struct winrt::Windows::UI::Xaml::IFrameworkElement,void>::type::*)(double) noexcept,double &>(struct winrt::SystemTray::SystemTrayFrame const *,int (__cdecl winrt::impl::abi<struct winrt::Windows::UI::Xaml::IFrameworkElement,void>::type::*)(double) noexcept,double &))"},
            &SystemTrayFrame_SetDouble_Original,
            SystemTrayFrame_SetDouble_Hook,
            true,  // From SystemTray.dll 2609.4001.0.6000.
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::SystemTray::implementation::SystemTrayFrame,struct winrt::SystemTray::ISystemTrayFrame>::GetStyle(void * *))"},
            &SystemTrayFrame_GetStyle_Original,
            SystemTrayFrame_GetStyle_Hook,
            true,  // Missing in older Windows 11 versions.
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::SystemTray::implementation::SystemTrayFrame,struct winrt::SystemTray::ISystemTrayFrame>::GetShowDesktopButtonColumnWidth(double *))"},
            &SystemTrayFrame_GetShowDesktopButtonColumnWidth_Original,
            SystemTrayFrame_GetShowDesktopButtonColumnWidth_Hook,
            true,  // Missing in older Windows 11 versions.
        },
        {
            {LR"(public: __cdecl winrt::impl::consume_Windows_UI_Xaml_IFrameworkElement<struct winrt::SystemTray::implementation::SystemTrayFrame>::Height(void)const )"},
            &SystemTrayFrame_Height_get_Original,
            SystemTrayFrame_Height_get_Hook,
            true,  // Missing in older Windows 11 versions.
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::SystemTray::implementation::SystemTrayFrame,struct winrt::Windows::UI::Xaml::IFrameworkElementOverrides>::MeasureOverride(struct winrt::Windows::Foundation::Size,struct winrt::Windows::Foundation::Size *))"},
            &SystemTrayFrame_MeasureOverride_Original,
            SystemTrayFrame_MeasureOverride_Hook,
            true,  // Missing in older Windows 11 versions.
        },
        {
            {LR"(public: __cdecl winrt::impl::consume_Windows_UI_Xaml_IFrameworkElementOverrides<struct winrt::Windows::UI::Xaml::IFrameworkElementOverrides>::MeasureOverride(struct winrt::Windows::Foundation::Size const &)const )"},
            &FrameworkElementOverrides_MeasureOverride_Original,
            FrameworkElementOverrides_MeasureOverride_Hook,
            true,  // Missing in older Windows 11 versions.
        },
    };

    if (!HookSymbols(module, symbolHooks, ARRAYSIZE(symbolHooks))) {
        Wh_Log(L"HookSymbols failed");
        return false;
    }

    if (SystemTrayController_UpdateFrameSize_SymbolAddress) {
        SystemTrayController_UpdateFrameSize_InitOffsets();
        WindhawkUtils::SetFunctionHook(
            SystemTrayController_UpdateFrameSize_SymbolAddress,
            SystemTrayController_UpdateFrameSize_Hook,
            &SystemTrayController_UpdateFrameSize_Original);
    }

    return true;
}

bool HookTaskbarViewDllSymbols(HMODULE module,
                               bool hookSystemTraySymbolsInline) {
    // Taskbar.View.dll, ExplorerExtensions.dll
    WindhawkUtils::SYMBOL_HOOK symbolHooks[] =  //
        {
            {
                // For Windows 11 version 21H2.
                {LR"(__real@4048000000000000)"},
                &double_48_value_Original,
                nullptr,
                true,
            },
            {
                {
                    LR"(public: __cdecl winrt::impl::consume_Windows_Foundation_Collections_IMap<struct winrt::Windows::UI::Xaml::ResourceDictionary,struct winrt::Windows::Foundation::IInspectable,struct winrt::Windows::Foundation::IInspectable>::Lookup(struct winrt::Windows::Foundation::IInspectable const &)const )",

                    // Windows 11 version 21H2.
                    LR"(public: struct winrt::Windows::Foundation::IInspectable __cdecl winrt::impl::consume_Windows_Foundation_Collections_IMap<struct winrt::Windows::UI::Xaml::ResourceDictionary,struct winrt::Windows::Foundation::IInspectable,struct winrt::Windows::Foundation::IInspectable>::Lookup(struct winrt::Windows::Foundation::IInspectable const &)const )",
                },
                &ResourceDictionary_Lookup_TaskbarView_Original,
                ResourceDictionary_Lookup_TaskbarView_Hook,
            },
            {
                // Pre-DynamicIconScaling.
                {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskListItemViewModel,struct winrt::Taskbar::ITaskListItemViewModel>::GetIconHeight(void *,double *))"},
                &TaskListItemViewModel_GetIconHeight_Original,
                TaskListItemViewModel_GetIconHeight_Hook,
                true,  // Gone in KB5040527 (Taskbar.View.dll 2124.16310.10.0).
            },
            {
                // Pre-DynamicIconScaling.
                {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskListGroupViewModel,struct winrt::Taskbar::ITaskbarAppItemViewModel>::GetIconHeight(void *,double *))"},
                &TaskListGroupViewModel_GetIconHeight_Original,
                TaskListGroupViewModel_GetIconHeight_Hook,
                true,  // Missing in older Windows 11 versions.
            },
            {
                // Pre-DynamicIconScaling.
                {LR"(public: static double __cdecl winrt::Taskbar::implementation::TaskbarConfiguration::GetIconHeightInViewPixels(enum winrt::WindowsUdk::UI::Shell::TaskbarSize))"},
                &TaskbarConfiguration_GetIconHeightInViewPixels_taskbarSizeEnum_Original,
                TaskbarConfiguration_GetIconHeightInViewPixels_taskbarSizeEnum_Hook,
            },
            {
                // Pre-DynamicIconScaling.
                {LR"(public: static double __cdecl winrt::Taskbar::implementation::TaskbarConfiguration::GetIconHeightInViewPixels(double))"},
                &TaskbarConfiguration_GetIconHeightInViewPixels_double_Original,
                TaskbarConfiguration_GetIconHeightInViewPixels_double_Hook,
                true,  // From Windows 11 version 22H2.
            },
            {
                {LR"(public: double __cdecl winrt::Taskbar::implementation::TaskbarConfiguration::GetIconHeightInViewPixels(void))"},
                &TaskbarConfiguration_GetIconHeightInViewPixels_method_Original,
                TaskbarConfiguration_GetIconHeightInViewPixels_method_Hook,
                true,  // From KB5044384 (October 2024).
            },
            {
                {LR"(public: void __cdecl winrt::Taskbar::implementation::TaskListButton::IconHeight(double))"},
                &TaskListButton_IconHeight_Original,
                nullptr,
                true,  // From KB5058499 (May 2025).
            },
            {
                {LR"(public: __cdecl winrt::impl::consume_WindowsUdk_UI_Shell_ITaskbarSettings<struct winrt::WindowsUdk::UI::Shell::ITaskbarSettings>::Size(void)const )"},
                &TaskbarSettings_Size_TaskbarView_Original,
                TaskbarSettings_Size_TaskbarView_Hook,
                true,  // Missing in older Windows 11 versions.
            },
            {
                {LR"(public: static double __cdecl winrt::Taskbar::implementation::TaskbarConfiguration::GetFrameSize(enum winrt::WindowsUdk::UI::Shell::TaskbarSize))"},
                &TaskbarConfiguration_GetFrameSize_Original,
                TaskbarConfiguration_GetFrameSize_Hook,
                true,  // From Windows 11 version 22H2.
            },
#ifdef _M_ARM64
            // In ARM64, the TaskbarConfiguration::GetFrameSize function is
            // inlined. As a workaround, hook
            // TaskbarConfiguration::UpdateFrameSize which its inlined in and do
            // some ugly assembly tinkering.
            {
                {LR"(private: void __cdecl winrt::Taskbar::implementation::TaskbarConfiguration::UpdateFrameSize(void))"},
                &TaskbarConfiguration_UpdateFrameSize_SymbolAddress,
                nullptr,  // Hooked manually, we need the symbol address.
            },
            {
                {LR"(public: void __cdecl winrt::event<struct winrt::delegate<> >::operator()<>(void))"},
                &Event_operator_call_Original,
                Event_operator_call_Hook,
            },
#endif
            {
                {LR"(public: __cdecl winrt::impl::consume_Windows_UI_Xaml_IFrameworkElement<struct winrt::Taskbar::implementation::TaskbarFrame>::MaxHeight(double)const )"},
                &TaskbarFrame_MaxHeight_double_Original,
                nullptr,
                true,  // From Windows 11 version 22H2.
            },
            {
                {
                    LR"(public: __cdecl winrt::impl::consume_Windows_UI_Xaml_IFrameworkElement<struct winrt::Taskbar::implementation::TaskbarFrame>::Height(double)const )",

                    // Windows 11 version 21H2.
                    LR"(public: void __cdecl winrt::impl::consume_Windows_UI_Xaml_IFrameworkElement<struct winrt::Taskbar::implementation::TaskbarFrame>::Height(double)const )",
                },
                &TaskbarFrame_Height_double_Original,
                TaskbarFrame_Height_double_Hook,
                true,  // Gone in Windows 11 version 24H2.
            },
            {
                {LR"(private: void __cdecl winrt::Taskbar::implementation::TaskbarController::OnGroupingModeChanged(void))"},
                &TaskbarController_OnGroupingModeChanged_Original,
                nullptr,
                true,  // Missing in older Windows 11 versions.
            },
            {
                {LR"(private: void __cdecl winrt::Taskbar::implementation::TaskbarController::UpdateFrameHeight(void))"},
                &TaskbarController_UpdateFrameHeight_Original,
                TaskbarController_UpdateFrameHeight_Hook,
                true,  // Missing in older Windows 11 versions.
            },
            {
                {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskbarFrame,struct winrt::Windows::UI::Xaml::IFrameworkElementOverrides>::MeasureOverride(struct winrt::Windows::Foundation::Size,struct winrt::Windows::Foundation::Size *))"},
                &TaskbarFrame_MeasureOverride_Original,
                TaskbarFrame_MeasureOverride_Hook,
            },
            {
                {LR"(public: void __cdecl winrt::Taskbar::implementation::TaskbarFrame::UpdateIsSmallFrame(bool))"},
                &TaskbarFrame_UpdateIsSmallFrame_Original,
                TaskbarFrame_UpdateIsSmallFrame_Hook,
                true,  // Missing in older Windows 11 versions.
            },
            {
                {LR"(public: struct winrt::Taskbar::implementation::TaskbarFrameMetrics __cdecl winrt::Taskbar::implementation::TaskbarFrame::GetMetrics(void)const )"},
                &TaskbarFrame_GetMetrics_Original,
                TaskbarFrame_GetMetrics_Hook,
                true,  // Missing in older Windows 11 versions.
            },
            {
                {LR"(private: void __cdecl winrt::Taskbar::implementation::TaskListButton::UpdateButtonPadding(void))"},
                &TaskListButton_UpdateButtonPadding_Original,
                TaskListButton_UpdateButtonPadding_Hook,
            },
            {
                {LR"(public: void __cdecl winrt::Taskbar::implementation::TaskListButton::OverlayIcon(struct winrt::Windows::Storage::Streams::IRandomAccessStream const &))"},
                &TaskListButton_OverlayIcon_Original,
                TaskListButton_OverlayIcon_Hook,
            },
            {
                {LR"(private: void __cdecl winrt::Taskbar::implementation::TaskListButton::UpdateBadge(void))"},
                &TaskListButton_UpdateBadge_Original,
                TaskListButton_UpdateBadge_Hook,
            },
            {
                {LR"(private: void __cdecl winrt::Taskbar::implementation::TaskListButton::UpdateMultiWindowClip(void))"},
                &TaskListButton_UpdateMultiWindowClip_Original,
                TaskListButton_UpdateMultiWindowClip_Hook,
                true,  // Missing in older Windows 11 versions.
            },
            {
                {LR"(private: void __cdecl winrt::Taskbar::implementation::TaskListButton::CreateMultiWindowClip(void))"},
                &TaskListButton_CreateMultiWindowClip_Original,
                TaskListButton_CreateMultiWindowClip_Hook,
                true,  // Missing in older Windows 11 versions.
            },
            {
                {LR"(private: void __cdecl winrt::Taskbar::implementation::TaskListButton::UpdateIconColumnDefinition(void))"},
                &TaskListButton_UpdateIconColumnDefinition_Original,
                nullptr,
                true,  // Missing in older Windows 11 versions.
            },
            {
                {LR"(private: void __cdecl winrt::Taskbar::implementation::TaskListButton::UpdateVisualStates(void))"},
                &TaskListButton_UpdateVisualStates_Original,
                TaskListButton_UpdateVisualStates_Hook,
            },
            {
                {LR"(public: void __cdecl winrt::Microsoft::Windows::Taskbar::implementation::TaskbarComponentHost::IconHeight(double))"},
                &TaskbarComponentHost_IconHeight_Original,
                nullptr,
                true,  // Missing in older Windows 11 versions.
            },
            {
                {LR"(private: void __cdecl winrt::Microsoft::Windows::Taskbar::implementation::TaskbarComponentHost::UpdateDefaultWidth(void))"},
                &TaskbarComponentHost_UpdateDefaultWidth_Original,
                TaskbarComponentHost_UpdateDefaultWidth_Hook,
                true,  // Missing in older Windows 11 versions.
            },
            {
                {LR"(public: double __cdecl winrt::Taskbar::implementation::ExperienceToggleButton::IconHeight(void)const )"},
                &ExperienceToggleButton_IconHeight_get_Original,
                nullptr,
                true,  // Missing in older Windows 11 versions.
            },
            {
                {LR"(public: void __cdecl winrt::Taskbar::implementation::ExperienceToggleButton::IconHeight(double))"},
                &ExperienceToggleButton_IconHeight_set_Original,
                nullptr,
                true,  // Missing in older Windows 11 versions.
            },
            {
                {LR"(protected: virtual void __cdecl winrt::Taskbar::implementation::ExperienceToggleButton::UpdateButtonPadding(void))"},
                &g_experienceToggleButton_UpdateButtonPadding_Addr,
                nullptr,
            },
            {
                // Sizes the progress indicator of a taskbar button.
                {LR"(public: __cdecl winrt::impl::consume_Windows_UI_Xaml_IFrameworkElement<struct winrt::Microsoft::UI::Xaml::Controls::ProgressBar>::Width(double)const )"},
                &ProgressBar_Width_Original,
                ProgressBar_Width_Hook,
                true,  // From Windows 11 version 22H2.
            },
            {
                {LR"(void __cdecl winrt::impl::consume_general<struct winrt::Windows::UI::Xaml::IFrameworkElement,struct winrt::Microsoft::UI::Xaml::Controls::ProgressBar,int (__cdecl winrt::impl::abi<struct winrt::Windows::UI::Xaml::IFrameworkElement,void>::type::*)(double) noexcept,double &>(struct winrt::Microsoft::UI::Xaml::Controls::ProgressBar const *,int (__cdecl winrt::impl::abi<struct winrt::Windows::UI::Xaml::IFrameworkElement,void>::type::*)(double) noexcept,double &))"},
                &ProgressBar_SetDouble_Original,
                ProgressBar_SetDouble_Hook,
                true,  // From Taskbar.View.dll 2609.10000.100.6000.
            },
    };

    // On older Taskbar.View.dll versions (before the SystemTray types moved out
    // into SystemTray.dll), these SystemTray symbols live in Taskbar.View.dll
    // itself, so include them in the same hook batch when
    // hookSystemTraySymbolsInline is set.

    // Taskbar.View.dll, ExplorerExtensions.dll
    WindhawkUtils::SYMBOL_HOOK symbolHooksSystemTray[] = {
        {
            {LR"(private: double __cdecl winrt::SystemTray::implementation::SystemTrayController::GetFrameSize(enum winrt::WindowsUdk::UI::Shell::TaskbarSize))"},
            &SystemTrayController_GetFrameSize_Original,
            SystemTrayController_GetFrameSize_Hook,
            true,  // From Windows 11 version 22H2, inlined sometimes.
        },
        {
            {LR"(private: double __cdecl winrt::SystemTray::implementation::SystemTraySecondaryController::GetFrameSize(enum winrt::WindowsUdk::UI::Shell::TaskbarSize))"},
            &SystemTraySecondaryController_GetFrameSize_Original,
            SystemTraySecondaryController_GetFrameSize_Hook,
            true,  // From Windows 11 version 22H2.
        },
        {
            {LR"(private: void __cdecl winrt::SystemTray::implementation::SystemTrayController::UpdateFrameSize(void))"},
            &SystemTrayController_UpdateFrameSize_SymbolAddress,
            nullptr,  // Hooked manually, we need the symbol address.
            true,     // Missing in older Windows 11 versions.
        },
        {
            {LR"(private: void __cdecl winrt::SystemTray::implementation::SystemTraySecondaryController::UpdateFrameSize(void))"},
            &SystemTraySecondaryController_UpdateFrameSize_Original,
            SystemTraySecondaryController_UpdateFrameSize_Hook,
            true,  // Missing in older Windows 11 versions.
        },
        {
            {LR"(public: __cdecl winrt::impl::consume_Windows_UI_Xaml_IFrameworkElement<struct winrt::SystemTray::SystemTrayFrame>::Height(double)const )"},
            &SystemTrayFrame_Height_Original,
            SystemTrayFrame_Height_Hook,
            true,  // From Windows 11 version 22H2.
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::SystemTray::implementation::SystemTrayFrame,struct winrt::SystemTray::ISystemTrayFrame>::GetStyle(void * *))"},
            &SystemTrayFrame_GetStyle_Original,
            SystemTrayFrame_GetStyle_Hook,
            true,  // Missing in older Windows 11 versions.
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::SystemTray::implementation::SystemTrayFrame,struct winrt::SystemTray::ISystemTrayFrame>::GetShowDesktopButtonColumnWidth(double *))"},
            &SystemTrayFrame_GetShowDesktopButtonColumnWidth_Original,
            SystemTrayFrame_GetShowDesktopButtonColumnWidth_Hook,
            true,  // Missing in older Windows 11 versions.
        },
        {
            {LR"(public: __cdecl winrt::impl::consume_Windows_UI_Xaml_IFrameworkElement<struct winrt::SystemTray::implementation::SystemTrayFrame>::Height(void)const )"},
            &SystemTrayFrame_Height_get_Original,
            SystemTrayFrame_Height_get_Hook,
            true,  // Missing in older Windows 11 versions.
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::SystemTray::implementation::SystemTrayFrame,struct winrt::Windows::UI::Xaml::IFrameworkElementOverrides>::MeasureOverride(struct winrt::Windows::Foundation::Size,struct winrt::Windows::Foundation::Size *))"},
            &SystemTrayFrame_MeasureOverride_Original,
            SystemTrayFrame_MeasureOverride_Hook,
            true,  // Missing in older Windows 11 versions.
        },
        {
            {LR"(public: __cdecl winrt::impl::consume_Windows_UI_Xaml_IFrameworkElementOverrides<struct winrt::Windows::UI::Xaml::IFrameworkElementOverrides>::MeasureOverride(struct winrt::Windows::Foundation::Size const &)const )"},
            &FrameworkElementOverrides_MeasureOverride_Original,
            FrameworkElementOverrides_MeasureOverride_Hook,
            true,  // Missing in older Windows 11 versions.
        },
    };

    // Alias for the extract_mod_symbols.py script.
    using COMBINED_SH = WindhawkUtils::SYMBOL_HOOK;
    std::vector<COMBINED_SH> allHooks;
    allHooks.reserve(ARRAYSIZE(symbolHooks) + ARRAYSIZE(symbolHooksSystemTray) +
                     12);

    for (auto& hook : symbolHooks) {
        allHooks.push_back(std::move(hook));
    }

    if (hookSystemTraySymbolsInline) {
        for (auto& hook : symbolHooksSystemTray) {
            allHooks.push_back(std::move(hook));
        }
    }

    AppendTaskbarViewDllHooksStartButtonPosition(allHooks);

    if (!HookSymbols(module, allHooks.data(), allHooks.size())) {
        Wh_Log(L"HookSymbols failed");
        return false;
    }

    if (g_experienceToggleButton_UpdateButtonPadding_Addr) {
        WindhawkUtils::SetFunctionHook(
            (ExperienceToggleButton_UpdateButtonPadding_t)
                g_experienceToggleButton_UpdateButtonPadding_Addr,
            ExperienceToggleButton_UpdateButtonPadding_Hook,
            &ExperienceToggleButton_UpdateButtonPadding_Original);
    }

    PostHookTaskbarViewDllSymbolsStartButtonPosition();
    g_taskbarViewDllLoadedStartButtonPosition = true;

    if (TaskListButton_IconHeight_Original) {
        TaskListButton_IconHeight_InitOffsets();
    }
    if (TaskbarComponentHost_IconHeight_Original) {
        TaskbarComponentHost_IconHeight_InitOffsets();
    }

#ifdef _M_ARM64
    if (TaskbarConfiguration_UpdateFrameSize_SymbolAddress) {
        TaskbarConfiguration_UpdateFrameSize_InitOffsets();
        WindhawkUtils::SetFunctionHook(
            TaskbarConfiguration_UpdateFrameSize_SymbolAddress,
            TaskbarConfiguration_UpdateFrameSize_Hook,
            &TaskbarConfiguration_UpdateFrameSize_Original);
    }
#endif

    if (hookSystemTraySymbolsInline &&
        SystemTrayController_UpdateFrameSize_SymbolAddress) {
        SystemTrayController_UpdateFrameSize_InitOffsets();
        WindhawkUtils::SetFunctionHook(
            SystemTrayController_UpdateFrameSize_SymbolAddress,
            SystemTrayController_UpdateFrameSize_Hook,
            &SystemTrayController_UpdateFrameSize_Original);
    }

    if (TaskbarController_OnGroupingModeChanged_Original) {
        TaskbarController_OnGroupingModeChanged_InitOffsets();
    }

    if (TaskListButton_UpdateIconColumnDefinition_Original) {
        TaskListButton_UpdateIconColumnDefinition_InitOffsets();
    }

    constexpr UINT kDynamicIconScaling = 29785184;
    if (TaskbarConfiguration_GetIconHeightInViewPixels_method_Original &&
        IsOsFeatureEnabled(kDynamicIconScaling).value_or(true)) {
        g_hasDynamicIconScaling = true;
        Wh_Log(L"Dynamic icon scaling is enabled");
    }

    return true;
}

bool HookSearchUxUiDllSymbols(HMODULE module) {
    // SearchUx.UI.dll
    WindhawkUtils::SYMBOL_HOOK symbolHooks[] = {
        {
            {LR"(public: __cdecl winrt::impl::consume_Windows_Foundation_Collections_IMap<struct winrt::Windows::UI::Xaml::ResourceDictionary,struct winrt::Windows::Foundation::IInspectable,struct winrt::Windows::Foundation::IInspectable>::Lookup(struct winrt::Windows::Foundation::IInspectable const &)const )"},
            &ResourceDictionary_Lookup_SearchUxUi_Original,
            ResourceDictionary_Lookup_SearchUxUi_Hook,
        },
        {
            {LR"(public: void __cdecl winrt::SearchUx::SearchUI::implementation::SearchButtonBase::IconHeight(double))"},
            &SearchButtonBase_IconHeight_Original,
            SearchButtonBase_IconHeight_Hook,
            true,  // Missing in older Windows 11 versions.
        },
        {
            {LR"(protected: virtual void __cdecl winrt::SearchUx::SearchUI::implementation::SearchButtonBase::UpdateButtonPadding(void))"},
            &SearchButtonBase_UpdateButtonPadding_Original,
            SearchButtonBase_UpdateButtonPadding_Hook,
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::SearchUx::SearchUI::implementation::SearchButtonBase,struct winrt::Windows::UI::Xaml::IFrameworkElementOverrides>::MeasureOverride(struct winrt::Windows::Foundation::Size,struct winrt::Windows::Foundation::Size *))"},
            &SearchButtonBase_MeasureOverride_Original,
            SearchButtonBase_MeasureOverride_Hook,
            true,  // Missing in older Windows 11 versions.
        },
    };

    if (!HookSymbols(module, symbolHooks, ARRAYSIZE(symbolHooks))) {
        Wh_Log(L"HookSymbols failed");
        return false;
    }

    return true;
}

bool HookTaskbarDllSymbolsTBIconSize() {
    HMODULE module =
        LoadLibraryEx(L"taskbar.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!module) {
        Wh_Log(L"Failed to load taskbar.dll");
        return false;
    }

    WindhawkUtils::SYMBOL_HOOK taskbarDllHooks[] = {
        {
            // Pre-DynamicIconScaling.
            {LR"(void __cdecl IconUtils::GetIconSize(bool,enum IconUtils::IconType,struct tagSIZE *))"},
            &IconUtils_GetIconSize_Original,
            IconUtils_GetIconSize_Hook,
        },
        {
            // Pre-DynamicIconScaling.
            {LR"(public: virtual bool __cdecl IconContainer::IsStorageRecreationRequired(class CCoSimpleArray<unsigned int,4294967294,class CSimpleArrayStandardCompareHelper<unsigned int> > const &,enum IconContainerFlags))"},
            &IconContainer_IsStorageRecreationRequired_Original,
            IconContainer_IsStorageRecreationRequired_Hook,
        },
        {
            {LR"(public: virtual void __cdecl TrayUI::GetMinSize(struct HMONITOR__ *,struct tagSIZE *))"},
            &TrayUI_GetMinSize_Original,
            TrayUI_GetMinSize_Hook,
            true,
        },
        {
            {LR"(public: __cdecl winrt::impl::consume_WindowsUdk_UI_Shell_ITaskbarSettings<struct winrt::WindowsUdk::UI::Shell::ITaskbarSettings>::Size(void)const )"},
            &TaskbarSettings_Size_TaskbarDll_Original,
            TaskbarSettings_Size_TaskbarDll_Hook,
            true,  // Missing in older Windows 11 versions.
        },
        {
            // Pre-DynamicIconScaling.
            {LR"(public: virtual unsigned __int64 __cdecl CIconLoadingFunctions::GetClassLongPtrW(struct HWND__ *,int))"},
            &CIconLoadingFunctions_GetClassLongPtrW_Original,
            CIconLoadingFunctions_GetClassLongPtrW_Hook,
        },
        {
            // Pre-DynamicIconScaling.
            {LR"(public: virtual int __cdecl CIconLoadingFunctions::SendMessageCallbackW(struct HWND__ *,unsigned int,unsigned __int64,__int64,void (__cdecl*)(struct HWND__ *,unsigned int,unsigned __int64,__int64),unsigned __int64))"},
            &CIconLoadingFunctions_SendMessageCallbackW_Original,
            CIconLoadingFunctions_SendMessageCallbackW_Hook,
        },
        {
            // Pre-DynamicIconScaling.
            {LR"(static  ShellIconLoaderV2::LoadAsyncIcon$_ResumeCoro$1())"},
            &ShellIconLoaderV2_LoadAsyncIcon__ResumeCoro_Original,
            ShellIconLoaderV2_LoadAsyncIcon__ResumeCoro_Hook,
            true,
        },
        {
            {LR"(public: void __cdecl TrayUI::_StuckTrayChange(void))"},
            &TrayUI__StuckTrayChange_Original,
        },
        {
            {LR"(public: void __cdecl TrayUI::_HandleSettingChange(struct HWND__ *,unsigned int,unsigned __int64,__int64))"},
            &TrayUI__HandleSettingChange_Original,
            TrayUI__HandleSettingChange_Hook,
        },
    };

    std::vector<WindhawkUtils::SYMBOL_HOOK> allHooks;
    allHooks.reserve(ARRAYSIZE(taskbarDllHooks) + 8);
    for (auto& hook : taskbarDllHooks) {
        allHooks.push_back(std::move(hook));
    }
    AppendTaskbarDllHooksStartButtonPosition(allHooks);

    if (!HookSymbols(module, allHooks.data(), allHooks.size())) {
        Wh_Log(L"HookSymbols failed");
        return false;
    }

    g_unifiedTaskbarDllHooked = true;
    return true;
}

VS_FIXEDFILEINFO* GetModuleVersionInfo(HMODULE hModule, UINT* puPtrLen) {
    void* pFixedFileInfo = nullptr;
    UINT uPtrLen = 0;

    HRSRC hResource =
        FindResource(hModule, MAKEINTRESOURCE(VS_VERSION_INFO), RT_VERSION);
    if (hResource) {
        HGLOBAL hGlobal = LoadResource(hModule, hResource);
        if (hGlobal) {
            void* pData = LockResource(hGlobal);
            if (pData) {
                if (!VerQueryValue(pData, L"\\", &pFixedFileInfo, &uPtrLen) ||
                    uPtrLen == 0) {
                    pFixedFileInfo = nullptr;
                    uPtrLen = 0;
                }
            }
        }
    }

    if (puPtrLen) {
        *puPtrLen = uPtrLen;
    }

    return (VS_FIXEDFILEINFO*)pFixedFileInfo;
}

HMODULE GetTaskbarViewModuleHandle() {
    HMODULE module = GetModuleHandle(L"Taskbar.View.dll");
    if (!module) {
        module = GetModuleHandle(L"ExplorerExtensions.dll");
    }

    return module;
}

HMODULE GetSystemTrayModuleHandle() {
    HMODULE module = GetModuleHandle(L"SystemTray.dll");
    if (!module) {
        module = GetModuleHandle(L"Taskbar.View.dll");
        if (module) {
            // Starting with Taskbar.View.dll 2604.8002.200.6000, the SystemTray
            // types moved out of Taskbar.View.dll into SystemTray.dll, so don't
            // treat Taskbar.View.dll as the host at this version and above.
            VS_FIXEDFILEINFO* fixedFileInfo =
                GetModuleVersionInfo(module, nullptr);
            WORD moduleMajor =
                fixedFileInfo ? HIWORD(fixedFileInfo->dwFileVersionMS) : 0;
            if (!moduleMajor || moduleMajor >= 2604) {
                Wh_Log(L"Skipping Taskbar.View.dll version %d", moduleMajor);
                module = nullptr;
            }
        }
    }
    if (!module) {
        module = GetModuleHandle(L"ExplorerExtensions.dll");
    }

    return module;
}

HMODULE GetSearchUxUiModuleHandle() {
    return GetModuleHandle(L"SearchUx.UI.dll");
}

using LoadLibraryExW_t = decltype(&LoadLibraryExW);
LoadLibraryExW_t LoadLibraryExW_Original;
HMODULE WINAPI LoadLibraryExW_Hook(LPCWSTR lpLibFileName,
                                   HANDLE hFile,
                                   DWORD dwFlags) {
    HMODULE module = LoadLibraryExW_Original(lpLibFileName, hFile, dwFlags);
    if (!module) {
        return module;
    }

    // SystemTray.dll - skipped here when the resolved module is actually an
    // older Taskbar.View.dll (the block below hooks both in a single batch).
    if (!g_systemTrayModuleHooked && GetSystemTrayModuleHandle() == module &&
        module != GetTaskbarViewModuleHandle() &&
        !g_systemTrayModuleHooked.exchange(true)) {
        Wh_Log(L"Loaded %s", lpLibFileName);

        if (HookSystemTraySymbols(module)) {
            Wh_ApplyHookOperations();
        }
    }

    if (!g_taskbarViewDllLoadedTBIconSize && GetTaskbarViewModuleHandle() == module &&
        !g_taskbarViewDllLoadedTBIconSize.exchange(true)) {
        Wh_Log(L"Loaded %s", lpLibFileName);

        // If SystemTray.dll wasn't loaded above and this Taskbar.View.dll is an
        // older version that hosts SystemTray symbols inline, hook them in the
        // same batch.
        bool hookSystemTraySymbolsInline =
            !g_systemTrayModuleHooked &&
            GetSystemTrayModuleHandle() == module &&
            !g_systemTrayModuleHooked.exchange(true);

        if (HookTaskbarViewDllSymbols(module, hookSystemTraySymbolsInline)) {
            Wh_ApplyHookOperations();
        }
    }

    if (!g_searchUxUiDllLoaded && GetSearchUxUiModuleHandle() == module &&
        !g_searchUxUiDllLoaded.exchange(true)) {
        Wh_Log(L"Loaded %s", lpLibFileName);

        if (HookSearchUxUiDllSymbols(module)) {
            Wh_ApplyHookOperations();
        }
    }

    return module;
}

BOOL Wh_ModInitTBIconSize() {
    

    LoadSettingsTBIconSize();

    if (!HookTaskbarDllSymbolsTBIconSize()) {
        return FALSE;
    }

    bool delayLoadingNeeded = false;

    if (HMODULE systemTrayModule = GetSystemTrayModuleHandle()) {
        // For older Taskbar.View.dll builds the resolved module is the same
        // Taskbar.View.dll handle - in that case, defer hooking SystemTray
        // symbols until HookTaskbarViewDllSymbols runs below so it can do them
        // in a single HookSymbols batch.
        if (systemTrayModule != GetTaskbarViewModuleHandle()) {
            g_systemTrayModuleHooked = true;
            if (!HookSystemTraySymbols(systemTrayModule)) {
                return FALSE;
            }
        }
    }

    if (HMODULE taskbarViewModule = GetTaskbarViewModuleHandle()) {
        g_taskbarViewDllLoadedTBIconSize = true;
        bool hookSystemTraySymbolsInline =
            !g_systemTrayModuleHooked &&
            GetSystemTrayModuleHandle() == taskbarViewModule;
        if (hookSystemTraySymbolsInline) {
            g_systemTrayModuleHooked = true;
        }
        if (!HookTaskbarViewDllSymbols(taskbarViewModule,
                                       hookSystemTraySymbolsInline)) {
            return FALSE;
        }
    } else {
        Wh_Log(L"Taskbar view module not loaded yet");
        delayLoadingNeeded = true;
    }

    // SystemTray.dll may load after Taskbar.View.dll on newer Windows 11
    // builds, so make sure the LoadLibraryExW hook is installed to catch it.
    if (!g_systemTrayModuleHooked) {
        delayLoadingNeeded = true;
    }

    if (HMODULE searchUxUiModule = GetSearchUxUiModuleHandle()) {
        g_searchUxUiDllLoaded = true;
        if (!HookSearchUxUiDllSymbols(searchUxUiModule)) {
            return FALSE;
        }
    } else {
        Wh_Log(L"Search UX UI module not loaded yet");
        delayLoadingNeeded = true;
    }

    if (delayLoadingNeeded) {
        HMODULE kernelBaseModule = GetModuleHandle(L"kernelbase.dll");
        auto pKernelBaseLoadLibraryExW =
            (decltype(&LoadLibraryExW))GetProcAddress(kernelBaseModule,
                                                      "LoadLibraryExW");
        WindhawkUtils::SetFunctionHook(pKernelBaseLoadLibraryExW,
                                       LoadLibraryExW_Hook,
                                       &LoadLibraryExW_Original);
    }

    WindhawkUtils::SetFunctionHook(SHAppBarMessage, SHAppBarMessage_Hook,
                                   &SHAppBarMessage_Original);

    WindhawkUtils::SetFunctionHook(SendMessageTimeoutW,
                                   SendMessageTimeoutW_Hook,
                                   &SendMessageTimeoutW_Original);

    return TRUE;
}

void Wh_ModAfterInitTBIconSize() {
    

    if (!g_systemTrayModuleHooked) {
        if (HMODULE systemTrayModule = GetSystemTrayModuleHandle()) {
            if (systemTrayModule != GetTaskbarViewModuleHandle() &&
                !g_systemTrayModuleHooked.exchange(true)) {
                Wh_Log(L"Got system tray module");

                if (HookSystemTraySymbols(systemTrayModule)) {
                    Wh_ApplyHookOperations();
                }
            }
        }
    }

    if (!g_taskbarViewDllLoadedTBIconSize) {
        if (HMODULE taskbarViewModule = GetTaskbarViewModuleHandle()) {
            if (!g_taskbarViewDllLoadedTBIconSize.exchange(true)) {
                Wh_Log(L"Got Taskbar.View.dll");

                bool hookSystemTraySymbolsInline =
                    !g_systemTrayModuleHooked &&
                    GetSystemTrayModuleHandle() == taskbarViewModule &&
                    !g_systemTrayModuleHooked.exchange(true);

                if (HookTaskbarViewDllSymbols(taskbarViewModule,
                                              hookSystemTraySymbolsInline)) {
                    Wh_ApplyHookOperations();
                }
            }
        }
    }

    if (!g_searchUxUiDllLoaded) {
        if (HMODULE searchUxUiModule = GetSearchUxUiModuleHandle()) {
            if (!g_searchUxUiDllLoaded.exchange(true)) {
                Wh_Log(L"Got SearchUx.UI.dll");

                if (HookSearchUxUiDllSymbols(searchUxUiModule)) {
                    Wh_ApplyHookOperations();
                }
            }
        }
    }

    ApplySettingsTBIconSize(g_settings_tbiconsize.taskbarHeight);
}

void Wh_ModBeforeUninitTBIconSize() {
    

    g_unloading = true;

    ApplySettingsTBIconSize(g_originalTaskbarHeight ? g_originalTaskbarHeight : 48);
}

void Wh_ModUninitTBIconSize() {
    

    for (int spin = 0; g_hookCallCounter > 0; ++spin) {
        if (spin < 16) {
            YieldProcessor();
        } else {
            Sleep(1);
        }
    }
    if (HANDLE ev = g_measureOverrideDoneEvent.exchange(
            nullptr, std::memory_order_acq_rel)) {
        CloseHandle(ev);
    }
    g_trayUIInstance.store(nullptr, std::memory_order_release);
    g_trayUISettingChangeHwnd.store(nullptr, std::memory_order_release);
    g_cachedPrimaryTaskbarWnd.store(nullptr, std::memory_order_relaxed);
}

void Wh_ModSettingsChangedTBIconSize() {
    

    LoadSettingsTBIconSize();

    ApplySettingsTBIconSize(g_settings_tbiconsize.taskbarHeight);
}
//------- end: dependencies/modified-dependencies/a_taskbar-icon-size.wh.cpp -------
//------- source: dependencies/modified-dependencies/b_taskbar-start-button-position.wh.cpp | upstream: yes (upstream source + dependencies/patches/b_taskbar-start-button-position.wh.cpp.patch) -------
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////       _______..___________.     ___      .______      .___________..______    __    __  .___________..___________.  ______   .__   __. .______     ______        _______. __  .___________. __    ______   .__   __.   ////
////      /       ||           |    /   \     |   _  \     |           ||   _  \  |  |  |  | |           ||           | /  __  \  |  \ |  | |   _  \   /  __  \      /       ||  | |           ||  |  /  __  \  |  \ |  |   ////
////     |   (----``---|  |----`   /  ^  \    |  |_)  |    `---|  |----`|  |_)  | |  |  |  | `---|  |----``---|  |----`|  |  |  | |   \|  | |  |_)  | |  |  |  |    |   (----`|  | `---|  |----`|  | |  |  |  | |   \|  |   ////
////      \   \        |  |       /  /_\  \   |      /         |  |     |   _  <  |  |  |  |     |  |         |  |     |  |  |  | |  . `  | |   ___/  |  |  |  |     \   \    |  |     |  |     |  | |  |  |  | |  . `  |   ////
////  .----)   |       |  |      /  _____  \  |  |\  \----.    |  |     |  |_)  | |  `--'  |     |  |         |  |     |  `--'  | |  |\   | |  |      |  `--'  | .----)   |   |  |     |  |     |  | |  `--'  | |  |\   |   ////
////  |_______/        |__|     /__/     \__\ | _| `._____|    |__|     |______/   \______/      |__|         |__|      \______/  |__| \__| | _|       \______/  |_______/    |__|     |__|     |__|  \______/  |__| \__|   ////
////                                                                                                                                                                                                                        ////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
bool ApplyStyle(FrameworkElement const& element, std::wstring monitorName, bool fast = false);
bool SyncNotificationCenterWindowPosition(bool restoreOriginal);
bool SyncControlCenterWindowPosition(bool restoreOriginal);
void Wh_ModAfterInitStartButtonPosition();
bool InitializeDebounce();
DispatcherTimer debounceTimer{nullptr};
#include <windhawk_utils.h>

#include <algorithm>
#include <atomic>
#include <cstdlib>
#include <functional>
#include <limits>
#include <optional>
#include <string>
#include <vector>

#include <dwmapi.h>
#include <roapi.h>
#include <winstring.h>

#undef GetCurrentTime

#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.UI.Core.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Shapes.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/base.h>

// The taskbar items live in a WinUI 2 (MUX) ItemsRepeater built on top of
// system XAML. Pull in its projection to enumerate only the realized items
// (ItemsSourceView / TryGetElement), excluding virtualized cache items.
#define WH_WINRT_WINUI2
#include <winrt/Microsoft.UI.Xaml.Controls.h>

using namespace winrt::Windows::UI::Xaml;

struct {
    bool otherSystemButtonsOnTheLeft;
    bool startMenuOnTheLeft;
    bool searchMenuPositionInAllCases;
    bool MoveFlyoutNotificationCenter = true;
} g_settings_startbuttonposition;

enum class Target {
    Explorer,
    StartMenuExperienceHost,
};

Target g_target;

std::atomic<bool> g_taskbarViewDllLoadedStartButtonPosition;
std::atomic<bool> g_taskbarViewRetryStop{false};
std::atomic<HANDLE> g_taskbarViewRetryStopEvent{nullptr};
std::atomic<bool> g_anyStartBtnCallbackScheduled{false};
std::thread g_taskbarViewRetryThread;

void SignalTaskbarViewRetryStop() {
    g_taskbarViewRetryStop = true;
    if (HANDLE ev = g_taskbarViewRetryStopEvent.load(std::memory_order_acquire)) {
        SetEvent(ev);
    }
}

void JoinTaskbarViewRetryThread() {
    SignalTaskbarViewRetryStop();
    if (g_taskbarViewRetryThread.joinable()) {
        g_taskbarViewRetryThread.join();
    }
    if (HANDLE ev = g_taskbarViewRetryStopEvent.exchange(
            nullptr, std::memory_order_acq_rel)) {
        CloseHandle(ev);
    }
}
thread_local bool g_TaskbarCollapsibleLayoutXamlTraits_ArrangeOverride;
thread_local bool g_inShowStartButtonContextMenu;

// The search menu window moved by the mod, or null.
HWND g_searchMenuWnd;
// The search menu's x before it was moved, or y with a vertical taskbar.
int g_searchMenuOriginalPos;
bool g_searchMenuVertical;
HMONITOR g_searchMenuMonitor;

// Enumerates the realized children of an ItemsRepeater by index. Unlike walking
// the visual tree (EnumChildElements), this excludes virtualized cache items,
// which aren't part of the live layout. Returns the first child for which the
// callback returns true, or nullptr.
FrameworkElement EnumRepeaterChildElements(
    FrameworkElement repeaterElement,
    std::function<bool(FrameworkElement)> enumCallback) {
    auto repeater =
        repeaterElement
            .try_as<winrt::Microsoft::UI::Xaml::Controls::ItemsRepeater>();
    if (!repeater) {
        Wh_Log(L"Not an ItemsRepeater");
        return nullptr;
    }

    auto itemsSourceView = repeater.ItemsSourceView();
    int count = itemsSourceView ? itemsSourceView.Count() : 0;

    for (int index = 0; index < count; index++) {
        auto element = repeater.TryGetElement(index);
        if (!element) {
            // Not realized (virtualized away).
            continue;
        }

        auto child = element.try_as<FrameworkElement>();
        if (!child) {
            continue;
        }

        if (enumCallback(child)) {
            return child;
        }
    }

    return nullptr;
}

// Taskbar items are laid out left to right, or top to bottom on a vertical
// taskbar, where "left" means the top. The helpers below work along that axis:
// an item's extent is its size along it, and its leading and trailing margins
// are the ones before and after it.

// The taskbar frame's root grid has a visual state for the side the taskbar is
// docked to. Builds without the vertical taskbar may not set a current state.
bool IsVerticalTaskbar(FrameworkElement taskbarFrameRepeater) {
    auto rootGrid = Media::VisualTreeHelper::GetParent(taskbarFrameRepeater)
                        .try_as<FrameworkElement>();
    if (!rootGrid) {
        return false;
    }

    for (const auto& group :
         VisualStateManager::GetVisualStateGroups(rootGrid)) {
        if (group.Name() == L"DockingStates") {
            auto currentState = group.CurrentState();
            if (!currentState) {
                return false;
            }

            auto name = currentState.Name();
            return name == L"DockedLeft" || name == L"DockedRight";
        }
    }

    return false;
}

double& LeadingMargin(Thickness& margin, bool vertical) {
    return vertical ? margin.Top : margin.Left;
}

double& TrailingMargin(Thickness& margin, bool vertical) {
    return vertical ? margin.Bottom : margin.Right;
}

// The taskbar system buttons that the mod can pin to the left.
enum class SystemButton {
    None,
    Start,
    Widgets,
    Search,
    TaskView,
};

// Number of SystemButton values, for sizing arrays indexed by SystemButton.
constexpr size_t kSystemButtonCount =
    static_cast<size_t>(SystemButton::TaskView) + 1;

// The left-to-right order of the pinned cluster: start, search, task view,
// widgets. Returns -1 for items that aren't part of the cluster.
int SystemButtonClusterRank(SystemButton button) {
    switch (button) {
        case SystemButton::None:
            return -1;
        case SystemButton::Start:
            return 0;
        case SystemButton::Search:
            return 1;
        case SystemButton::TaskView:
            return 2;
        case SystemButton::Widgets:
            return 3;
    }
}

SystemButton IdentifySystemButton(FrameworkElement element) {
    auto className = winrt::get_class_name(element);

    if (className == L"Taskbar.ExperienceToggleButton") {
        auto automationId =
            Automation::AutomationProperties::GetAutomationId(element);
        if (automationId == L"StartButton") {
            return SystemButton::Start;
        }
        if (automationId == L"TaskViewButton") {
            return SystemButton::TaskView;
        }
    } else if (className == L"Taskbar.AugmentedEntryPointButton") {
        if (element.Name() == L"AugmentedEntryPointButton") {
            return SystemButton::Widgets;
        }
    } else if (className == L"Taskbar.TaskbarExtensionElement") {
        // On newer builds, the system tray is an extension element too.
        auto contentControl = element.try_as<Controls::ContentControl>();
        auto content = contentControl ? contentControl.Content() : nullptr;
        if (!content) {
            return SystemButton::None;
        }

        // The second is the search button of the WinUI 3 search app.
        auto contentClassName = winrt::get_class_name(content);
        if (contentClassName == L"SearchUx.SearchUI.SearchButtonControl" ||
            contentClassName == L"ComposerTaskbarUX.SystemComposerEntryButton") {
            return SystemButton::Search;
        }
    }

    return SystemButton::None;
}

// Whether the given button belongs to the left-pinned cluster: the start button
// always, plus the search and task view buttons when the option is on. The
// widgets button is pinned separately and isn't part of this set.
bool IsPinnedClusterButton(SystemButton button) {
    if (button == SystemButton::Start) {
        return true;
    }

    return g_settings_startbuttonposition.otherSystemButtonsOnTheLeft &&
           (button == SystemButton::Search || button == SystemButton::TaskView);
}

// The extent a cluster button takes up when it's not collapsed. The actual size
// can't be used: it includes the collapse margin (-extent), so it never drops
// below it and grows on every layout pass. The content child's DesiredSize
// doesn't depend on the button's own margin.
double GetClusterButtonExtent(FrameworkElement element, bool vertical) {
    if (Media::VisualTreeHelper::GetChildrenCount(element) > 0) {
        auto child = Media::VisualTreeHelper::GetChild(element, 0)
                         .try_as<FrameworkElement>();
        if (child) {
            auto size = child.DesiredSize();
            return vertical ? size.Height : size.Width;
        }
    }

    return vertical ? element.ActualHeight() : element.ActualWidth();
}

// The offset at which a pinned cluster button goes: the summed extents of the
// pinned buttons before it in cluster order (start at 0, then search, task
// view, widgets), so it's independent of the order the layout arranges its
// children in.
double ComputePinnedSystemButtonOffset(FrameworkElement taskbarFrameRepeater,
                                       SystemButton target,
                                       bool vertical) {
    int targetRank = SystemButtonClusterRank(target);
    if (targetRank <= 0) {
        return 0;
    }

    double offset = 0;
    EnumRepeaterChildElements(
        taskbarFrameRepeater,
        [&offset, targetRank, vertical](FrameworkElement child) {
            SystemButton button = IdentifySystemButton(child);
            int childRank = SystemButtonClusterRank(button);
            if (childRank >= 0 && childRank < targetRank &&
                IsPinnedClusterButton(button)) {
                offset += GetClusterButtonExtent(child, vertical);
            }
            return false;
        });

    return offset;
}

// Whether the widgets button is where Windows pins it when the taskbar items
// are centered: at the leading edge, so that its offset is just its margin.
bool IsWidgetsButtonPinned(FrameworkElement element) {
    auto margin = element.Margin();
    auto offset = element.ActualOffset();
    return offset.x == margin.Left && offset.y == margin.Top;
}

// Last GetTickCount64() at which each pinned button was collapsed, to throttle
// collapses (see UpdatePinnedSystemButtonMargin). Indexed by SystemButton.
ULONGLONG g_lastButtonCollapseTick[kSystemButtonCount];

// Keeps the pinned cluster (start, plus search and task view when the option is
// on) from overlapping the centered group: a button collapses out of the layout
// when there's room and expands to reserve its extent when crowded. Expansions
// are throttled (see below) to avoid oscillation. Runs on the taskbar thread.
// Published by ApplyStyle; the arrange hook applies it to the pinned buttons.
extern double g_taskbarClusterDeltaX;
extern bool g_taskbarClusterDeltaValid;

void UpdatePinnedSystemButtonMargin(FrameworkElement element) {
    SystemButton self = IdentifySystemButton(element);
    // The dock is sized from the measured cluster in both WidgetLeftmost=1 and
    // WidgetLeftmost=0 modes, never pinning Start at x=0. Collapsing a pinned
    // button feeds back into the measurement and causes an oscillation loop.
    if (!g_unloading) {
        return;
    }
    if (g_unloading || !IsPinnedClusterButton(self)) {
        // Unloading, or the option was turned off after this was scheduled;
        // ApplyStyle restores the margins.
        return;
    }

    auto taskbarFrameRepeater =
        Media::VisualTreeHelper::GetParent(element).try_as<FrameworkElement>();
    if (!taskbarFrameRepeater) {
        return;
    }

    bool vertical = IsVerticalTaskbar(taskbarFrameRepeater);

    // Measure the pinned set's total extent and the nearest centered item.
    double pinnedExtent = 0;
    double centeredStart = std::numeric_limits<double>::infinity();
    EnumRepeaterChildElements(
        taskbarFrameRepeater, [&](FrameworkElement child) {
            SystemButton button = IdentifySystemButton(child);
            if (IsPinnedClusterButton(button)) {
                pinnedExtent += GetClusterButtonExtent(child, vertical);
            } else if (button != SystemButton::Widgets) {
                auto offset = child.ActualOffset();
                float start = vertical ? offset.y : offset.x;
                if (start >= 0 && start < centeredStart) {
                    centeredStart = start;
                }
            }
            return false;
        });

    Thickness margin = element.Margin();
    double& trailingMargin = TrailingMargin(margin, vertical);
    double extent = GetClusterButtonExtent(element, vertical);

    double newTrailingMargin;
    if (centeredStart < pinnedExtent) {
        newTrailingMargin = 0;  // expand: reserve this button's extent
    } else if (trailingMargin != 0 || centeredStart > pinnedExtent + extent) {
        // collapse out of the group, once there's room for this button's
        // extent to spare
        newTrailingMargin = -extent;
    } else {
        return;  // already collapsed and not crowded
    }

    if (trailingMargin == newTrailingMargin) {
        return;
    }

    if (newTrailingMargin < trailingMargin) {
        // Collapsing gives up this button's reserved extent and shifts the
        // centered group back, which can immediately make expanding look right
        // again. Throttle collapses to at most once a second per button so it
        // settles in the expanded (non-overlapping) state instead of
        // oscillating.
        ULONGLONG now = GetTickCount64();
        ULONGLONG* lastCollapse =
            &g_lastButtonCollapseTick[static_cast<int>(self)];
        if (now - *lastCollapse < 1000) {
            return;
        }
        *lastCollapse = now;
    }

    trailingMargin = newTrailingMargin;
    element.Margin(margin);
}

// Collapses a pinned cluster button (the start button always, plus the search
// and task view buttons when the option is on) out of the centered group;
// IUIElement_Arrange_Hook positions it. Buttons that aren't pinned, and
// everything while unloading, are restored to the centered group. Runs on the
// taskbar thread.
void ApplyClusterButtonCollapse(FrameworkElement element) {
    SystemButton systemButton = IdentifySystemButton(element);
    if (systemButton != SystemButton::Start &&
        systemButton != SystemButton::Search &&
        systemButton != SystemButton::TaskView) {
        return;
    }

    auto taskbarFrameRepeater =
        Media::VisualTreeHelper::GetParent(element).try_as<FrameworkElement>();
    if (!taskbarFrameRepeater) {
        return;
    }

    bool vertical = IsVerticalTaskbar(taskbarFrameRepeater);

    Thickness margin = element.Margin();
    Thickness newMargin = margin;

    // Restore only the collapse applied by the mod. Check both axes, since
    // the taskbar orientation can change.
    newMargin.Right = std::max(newMargin.Right, 0.0);
    newMargin.Bottom = std::max(newMargin.Bottom, 0.0);

    if (IsPinnedClusterButton(systemButton) && !g_unloading) {
        TrailingMargin(newMargin, vertical) =
            -GetClusterButtonExtent(element, vertical);
    }

    if (newMargin == margin) {
        return;
    }

    Wh_Log(
        L"Collapsing system button %d: margin.Right=%.1f, margin.Bottom=%.1f",
        (int)systemButton, newMargin.Right, newMargin.Bottom);
    element.Margin(newMargin);
}

// Pins the widgets button after the start button (or the whole cluster, when
// the option is on) via its leading margin, or restores it while unloading.
// Windows pins it at the leading edge where the start button goes, so it always
// needs nudging. Runs on the taskbar thread.
void ApplyWidgetMargin(FrameworkElement element) {
    auto taskbarFrameRepeater =
        Media::VisualTreeHelper::GetParent(element).try_as<FrameworkElement>();
    if (!taskbarFrameRepeater) {
        return;
    }

    bool vertical = IsVerticalTaskbar(taskbarFrameRepeater);

    double leadingMargin = g_unloading ? 0
                                       : ComputePinnedSystemButtonOffset(
                                             taskbarFrameRepeater,
                                             SystemButton::Widgets, vertical);

    Thickness margin = element.Margin();
    Thickness newMargin = margin;
    // Clear the margin applied for the other taskbar orientation.
    LeadingMargin(newMargin, !vertical) = 0;
    LeadingMargin(newMargin, vertical) = leadingMargin;

    if (newMargin != margin) {
        element.Margin(newMargin);
    }
}

// Runs one of the margin updaters on the taskbar thread, deferred off the
// current layout pass (changing margins during arrange would re-enter layout).
void ScheduleOnTaskbarThread(FrameworkElement element,
                             void (*func)(FrameworkElement)) {
    g_anyStartBtnCallbackScheduled = true;
    element.Dispatcher().TryRunAsync(
        winrt::Windows::UI::Core::CoreDispatcherPriority::High,
        [element, func]() { func(element); });
}

bool ApplyStyle(XamlRoot xamlRoot) {
    FrameworkElement xamlRootContent =
        xamlRoot.Content().try_as<FrameworkElement>();

    FrameworkElement taskbarFrameRepeater = nullptr;

    // On newer builds, the XAML root content is the taskbar frame itself.
    FrameworkElement child = xamlRootContent;
    if (child && winrt::get_class_name(child) != L"Taskbar.TaskbarFrame") {
        child = FindChildByClassName(child, L"Taskbar.TaskbarFrame");
    }

    if (child && (child = FindChildByName(child, L"RootGrid")) &&
        (child = FindChildByName(child, L"TaskbarFrameRepeater"))) {
        taskbarFrameRepeater = child;
    }

    if (!taskbarFrameRepeater) {
        return false;
    }

    auto widgetElement = EnumRepeaterChildElements(
        taskbarFrameRepeater, [](FrameworkElement child) {
            return IdentifySystemButton(child) == SystemButton::Widgets &&
                   IsWidgetsButtonPinned(child);
        });
    if (widgetElement) {
        ApplyWidgetMargin(widgetElement);
    }

    // The fork pins the cluster buttons itself (see the arrange hook), so the
    // upstream crowding collapse is not applied here: it kept re-collapsing the
    // buttons that the arrange hook had just restored, which is what made the
    // Start button invisible.

    return true;
}


int g_searchMenuOriginalX;
HWND g_controlCenterWnd;
int g_controlCenterOriginalX = -1;
bool g_controlCenterRestorePending = false;
HWND g_notificationCenterWnd;
int g_notificationCenterOriginalX = -1;
bool g_notificationCenterRestorePending = false;
STDAPI GetDpiForMonitor(HMONITOR hmonitor,
                        MONITOR_DPI_TYPE dpiType,
                        UINT* dpiX,
                        UINT* dpiY);
void* CTaskBand_ITaskListWndSite_vftable;

void* CSecondaryTaskBand_ITaskListWndSite_vftable;

using CTaskBand_GetTaskbarHost_t = void*(WINAPI*)(void* pThis, void** result);
CTaskBand_GetTaskbarHost_t CTaskBand_GetTaskbarHost_Original;

void* TaskbarHost_FrameHeight_Original;

using CSecondaryTaskBand_GetTaskbarHost_t = void*(WINAPI*)(void* pThis,
                                                           void** result);
CSecondaryTaskBand_GetTaskbarHost_t CSecondaryTaskBand_GetTaskbarHost_Original;

using std__Ref_count_base__Decref_t = void(WINAPI*)(void* pThis);
std__Ref_count_base__Decref_t std__Ref_count_base__Decref_Original;

XamlRoot XamlRootFromTaskbarHostSharedPtr(void* taskbarHostSharedPtr[2]) {
    if (!taskbarHostSharedPtr) {
        return nullptr;
    }
    if (!taskbarHostSharedPtr[0]) {
        if (taskbarHostSharedPtr[1]) {
            std__Ref_count_base__Decref_Original(taskbarHostSharedPtr[1]);
        }
        return nullptr;
    }

    size_t taskbarElementIUnknownOffset = 0x10;

#if defined(_M_X64)
    {
        // 48:83EC 28 | sub rsp,28
        // 48:83C1 48 | add rcx,48
        const BYTE* b = (const BYTE*)TaskbarHost_FrameHeight_Original;
        if (b[0] == 0x48 && b[1] == 0x83 && b[2] == 0xEC && b[4] == 0x48 &&
            b[5] == 0x83 && b[6] == 0xC1 && b[7] <= 0x7F) {
            taskbarElementIUnknownOffset = b[7];
        } else {
            Wh_Log(L"Unsupported TaskbarHost::FrameHeight");
        }
    }
#elif defined(_M_ARM64)
    {
        // 7f2303d5 pacibsp
        // fd7bbfa9 stp     fp, lr, [sp, #-0x10]!
        // fd030091 mov     fp, sp
        // 080c41f8 ldr     x8, [x0, #0x10]!
        const DWORD* p = (const DWORD*)TaskbarHost_FrameHeight_Original;
        if (p[0] == 0xD503237F && (p[1] & 0xFFC07FFF) == 0xA9807BFD &&
            p[2] == 0x910003FD && (p[3] & 0xFFF00FE0) == 0xF8400C00) {
            taskbarElementIUnknownOffset = (p[3] >> 12) & 0xFF;
        } else {
            Wh_Log(L"Unsupported TaskbarHost::FrameHeight");
        }
    }
#else
#error "Unsupported architecture"
#endif

    auto* taskbarElementIUnknown =
        *(IUnknown**)((BYTE*)taskbarHostSharedPtr[0] +
                      taskbarElementIUnknownOffset);
    if (!taskbarElementIUnknown) {
        if (taskbarHostSharedPtr[1]) {
            std__Ref_count_base__Decref_Original(taskbarHostSharedPtr[1]);
        }
        return nullptr;
    }

    FrameworkElement taskbarElement = nullptr;
    taskbarElementIUnknown->QueryInterface(winrt::guid_of<FrameworkElement>(),
                                           winrt::put_abi(taskbarElement));

    auto result = taskbarElement ? taskbarElement.XamlRoot() : nullptr;

    if (taskbarHostSharedPtr[1]) {
        std__Ref_count_base__Decref_Original(taskbarHostSharedPtr[1]);
    }

    return result;
}

XamlRoot GetTaskbarXamlRoot(HWND hTaskbarWnd) {
    if (!hTaskbarWnd) {
        return nullptr;
    }
    HWND hTaskSwWnd = (HWND)GetProp(hTaskbarWnd, L"TaskbandHWND");
    if (!hTaskSwWnd) {
        return nullptr;
    }

    void* taskBand = (void*)GetWindowLongPtr(hTaskSwWnd, 0);
    if (!taskBand || !CTaskBand_ITaskListWndSite_vftable) {
        return nullptr;
    }
    void* taskBandForTaskListWndSite = taskBand;
    for (int i = 0; *(void**)taskBandForTaskListWndSite !=
                    CTaskBand_ITaskListWndSite_vftable;
         i++) {
        if (i == 20) {
            return nullptr;
        }

        taskBandForTaskListWndSite = (void**)taskBandForTaskListWndSite + 1;
    }

    void* taskbarHostSharedPtr[2]{};
    CTaskBand_GetTaskbarHost_Original(taskBandForTaskListWndSite,
                                      taskbarHostSharedPtr);

    return XamlRootFromTaskbarHostSharedPtr(taskbarHostSharedPtr);
}

XamlRoot GetSecondaryTaskbarXamlRoot(HWND hSecondaryTaskbarWnd) {
    if (!hSecondaryTaskbarWnd) {
        return nullptr;
    }
    HWND hTaskSwWnd =
        (HWND)FindWindowEx(hSecondaryTaskbarWnd, nullptr, L"WorkerW", nullptr);
    if (!hTaskSwWnd) {
        return nullptr;
    }

    void* taskBand = (void*)GetWindowLongPtr(hTaskSwWnd, 0);
    if (!taskBand || !CSecondaryTaskBand_ITaskListWndSite_vftable) {
        return nullptr;
    }
    void* taskBandForTaskListWndSite = taskBand;
    for (int i = 0; *(void**)taskBandForTaskListWndSite !=
                    CSecondaryTaskBand_ITaskListWndSite_vftable;
         i++) {
        if (i == 20) {
            return nullptr;
        }

        taskBandForTaskListWndSite = (void**)taskBandForTaskListWndSite + 1;
    }

    void* taskbarHostSharedPtr[2]{};
    CSecondaryTaskBand_GetTaskbarHost_Original(taskBandForTaskListWndSite,
                                               taskbarHostSharedPtr);

    return XamlRootFromTaskbarHostSharedPtr(taskbarHostSharedPtr);
}

using RunFromWindowThreadProc_t = void(WINAPI*)(void* parameter);

bool RunFromWindowThread(HWND hWnd,
                         RunFromWindowThreadProc_t proc,
                         void* procParam) {
    static const UINT runFromWindowThreadRegisteredMsg =
        RegisterWindowMessage(L"Windhawk_RunFromWindowThread_" WH_MOD_ID);

    struct RUN_FROM_WINDOW_THREAD_PARAM {
        RunFromWindowThreadProc_t proc;
        void* procParam;
    };

    DWORD dwThreadId = GetWindowThreadProcessId(hWnd, nullptr);
    if (dwThreadId == 0) {
        return false;
    }

    if (dwThreadId == GetCurrentThreadId()) {
        proc(procParam);
        return true;
    }

    HHOOK hook = SetWindowsHookEx(
        WH_CALLWNDPROC,
        [](int nCode, WPARAM wParam, LPARAM lParam) -> LRESULT {
            if (nCode == HC_ACTION) {
                const CWPSTRUCT* cwp = (const CWPSTRUCT*)lParam;
                if (cwp->message == runFromWindowThreadRegisteredMsg) {
                    RUN_FROM_WINDOW_THREAD_PARAM* param =
                        (RUN_FROM_WINDOW_THREAD_PARAM*)cwp->lParam;
                    param->proc(param->procParam);
                }
            }

            return CallNextHookEx(nullptr, nCode, wParam, lParam);
        },
        nullptr, dwThreadId);
    if (!hook) {
        return false;
    }

    RUN_FROM_WINDOW_THREAD_PARAM param;
    param.proc = proc;
    param.procParam = procParam;
    SendMessage(hWnd, runFromWindowThreadRegisteredMsg, 0, (LPARAM)&param);

    UnhookWindowsHookEx(hook);

    return true;
}

void ApplySettingsFromTaskbarThread() {
    if (g_unloading) {
        return;
    }
    Wh_Log(L"Applying settings");

    EnumThreadWindows(
        GetCurrentThreadId(),
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            WCHAR szClassName[32];
            if (GetClassName(hWnd, szClassName, ARRAYSIZE(szClassName)) == 0) {
                return TRUE;
            }

            XamlRoot xamlRoot = nullptr;
            if (_wcsicmp(szClassName, L"Shell_TrayWnd") == 0) {
                xamlRoot = GetTaskbarXamlRoot(hWnd);
            } else if (_wcsicmp(szClassName, L"Shell_SecondaryTrayWnd") == 0) {
                xamlRoot = GetSecondaryTaskbarXamlRoot(hWnd);
            } else {
                return TRUE;
            }

            if (!xamlRoot) {
  g_already_requested_debounce_initializing=false;
                Wh_Log(L"Getting XamlRoot failed");
                return TRUE;
            }
const auto xamlRootContent = xamlRoot.Content().try_as<FrameworkElement>();
if (!xamlRootContent) {
g_already_requested_debounce_initializing=false;
return TRUE;
}
if (xamlRootContent && xamlRootContent.Dispatcher()) {
std::wstring monitorName = GetMonitorName(hWnd);
  xamlRootContent.Dispatcher().TryRunAsync(winrt::Windows::UI::Core::CoreDispatcherPriority::High, [xamlRootContent,monitorName]() {
    if (g_unloading) {
      return;
    }
    if (!debounceTimer) {
      InitializeDebounce();
    }
    if (!ApplyStyle(xamlRootContent,monitorName)) {
      Wh_Log(L"ApplyStyles failed");
    }
  });
  return TRUE;
}
            return TRUE;
        },
        0);
}

void ApplySettingsStartButtonPosition(HWND hTaskbarWnd) {
    struct ApplySettingsParam {
        HWND hTaskbarWnd;
        winrt::Windows::UI::Core::CoreDispatcher dispatcher{nullptr};
    };

    ApplySettingsParam param{
        .hTaskbarWnd = hTaskbarWnd,
    };

    RunFromWindowThread(
        hTaskbarWnd,
        [](void* pParam) {
            ApplySettingsParam& param = *(ApplySettingsParam*)pParam;

            if (g_unloading) {
                if (auto xamlRoot = GetTaskbarXamlRoot(param.hTaskbarWnd)) {
                    if (auto content = xamlRoot.Content()) {
                        param.dispatcher = content.Dispatcher();
                    }
                }
            }

            ApplySettingsFromTaskbarThread();
        },
        &param);

    // The callbacks queued by ScheduleOnTaskbarThread run mod code, and none
    // are queued while unloading. They run at High priority, so all of them
    // have run once a Low priority callback runs.
    if (param.dispatcher) {
        try {
            param.dispatcher
                .TryRunAsync(
                    winrt::Windows::UI::Core::CoreDispatcherPriority::Low,
                    [] {})
                .get();
        } catch (...) {
            HRESULT hr = winrt::to_hresult();
            Wh_Log(L"Error %08X", hr);
        }
    }
}

// Defined in win-dock-mod.cpp further down the same translation unit.
extern double g_taskbarClusterDeltaX;
extern std::atomic<int> g_arrangeHookCalls;
extern bool g_taskbarClusterDeltaValid;

using IUIElement_Arrange_t =
    HRESULT(WINAPI*)(void* pThis, winrt::Windows::Foundation::Rect rect);
IUIElement_Arrange_t IUIElement_Arrange_Original;
HRESULT WINAPI IUIElement_Arrange_Hook_StartButtonPosition(void* pThis,
                                       winrt::Windows::Foundation::Rect rect) {
  ++g_arrangeHookCalls;
    

    auto original = [=] { return IUIElement_Arrange_Original(pThis, rect); };

    if (!g_TaskbarCollapsibleLayoutXamlTraits_ArrangeOverride || g_unloading) {
        return original();
    }

    FrameworkElement element = nullptr;
    ((IUnknown*)pThis)
        ->QueryInterface(winrt::guid_of<FrameworkElement>(),
                         winrt::put_abi(element));
    if (!element) {
        return original();
    }

    SystemButton systemButton = IdentifySystemButton(element);

    // The widgets button needs repositioning whether or not the option is on,
    // so handle it before the pinned-cluster check below.
    if (systemButton == SystemButton::Widgets) {
        return original();
    }

    // The pinned cluster (the start button, plus search and task view when the
    // option is on) is moved to the left below. Everything else (the app
    // buttons) is left alone.
    if (!IsPinnedClusterButton(systemButton)) {
        return original();
    }

    // With WidgetLeftmost on, ApplyStyle already shifts the whole repeater right
    // by the widget width and draws the widget at the leading edge, so the shell's
    // own layout puts the cluster right after the widget. Pinning as well added
    // that width a second time and pushed the start button outside the dock.
    if (g_settings.userDefinedWidgetLeftmost) {
        // Only one mechanism may move the cluster. ApplyStyle already slides the
        // repeater through its composition offset and re-applies it whenever the shell
        // resets it (the settled trace caught the shell writing 0 over it), so adding
        // the same delta here shifted the cluster twice.
        return original();
    }

    auto taskbarFrameRepeater =
        Media::VisualTreeHelper::GetParent(element).try_as<FrameworkElement>();
    if (!taskbarFrameRepeater) {
        return original();
    }

    bool vertical = IsVerticalTaskbar(taskbarFrameRepeater);

    // A collapse along the other axis is left over from before the taskbar
    // orientation changed.
    Thickness margin = element.Margin();
    if (TrailingMargin(margin, !vertical) < 0) {
        ScheduleOnTaskbarThread(element, ApplyClusterButtonCollapse);
    }

    // Find the widgets button at its left-pinned position. When present, it
    // sits right of the start button (or cluster) and anchors it against the
    // centered group.
    // Without that anchor, upstream would adjust the margin so the start button
    // (or cluster) doesn't overlap the centered group - and collapse pinned buttons
    // with a negative trailing margin when there is room. The fork pins the buttons
    // itself, so that collapse leaves the start button invisible. The margin is
    // restored below instead of scheduling the upstream adjustment.

    // A negative trailing margin means the button was collapsed by the upstream
    // crowding logic; restore it, otherwise the pinned button stays invisible.
    Thickness pinnedMargin = element.Margin();
    if (TrailingMargin(pinnedMargin, vertical) != 0) {
        TrailingMargin(pinnedMargin, vertical) = 0;
        element.Margin(pinnedMargin);
        Wh_Log(L"Restored collapsed margin of system button %d",
               (int)systemButton);
    }

    // Do not pin the cluster. The dock slides the whole repeater - and with it every cluster
    // button, the start button included - into the pill, and re-applies that offset whenever the
    // shell resets it. Pinning on top of that arranged the start button at taskbar x=0, outside the
    // pill: it disappeared from the dock, and the detached button was then measured as the
    // cluster's left edge, which put the whole dock model off by its width. The margin restore
    // above still runs, so a button the shell's crowding logic collapsed comes back.
    (void)taskbarFrameRepeater;
    return original();
}

// The layout of MSVC's std::vector, which the mod's own STL may not match.
struct MsvcRectVector {
    winrt::Windows::Foundation::Rect* first;
    winrt::Windows::Foundation::Rect* last;
    winrt::Windows::Foundation::Rect* end;
};

// The per-item bounds recorded by the taskbar layout, which the taskbar reports
// to the shell, e.g. to anchor the search flyout to the search box. Depending
// on the Windows version, they're the layout slots rather than where the items
// were arranged, so the pinned buttons get their arranged bounds.
using TaskbarFrame_ChildItemBounds_t = MsvcRectVector*(WINAPI*)(void* pThis);
TaskbarFrame_ChildItemBounds_t TaskbarFrame_ChildItemBounds_Original;
MsvcRectVector* WINAPI TaskbarFrame_ChildItemBounds_Hook(void* pThis) {
    MsvcRectVector* bounds = TaskbarFrame_ChildItemBounds_Original(pThis);
    if (g_unloading) {
        return bounds;
    }

    FrameworkElement taskbarFrame = nullptr;
    ((IUnknown**)pThis)[1]->QueryInterface(winrt::guid_of<FrameworkElement>(),
                                           winrt::put_abi(taskbarFrame));
    if (!taskbarFrame) {
        return bounds;
    }

    FrameworkElement child = taskbarFrame;
    if (!(child = FindChildByName(child, L"RootGrid")) ||
        !(child = FindChildByName(child, L"TaskbarFrameRepeater"))) {
        return bounds;
    }

    auto repeater =
        child.try_as<winrt::Microsoft::UI::Xaml::Controls::ItemsRepeater>();
    if (!repeater) {
        return bounds;
    }

    // The bounds are indexed by item index.
    int count = static_cast<int>(bounds->last - bounds->first);
    for (int index = 0; index < count; index++) {
        auto element = repeater.TryGetElement(index).try_as<FrameworkElement>();
        if (!element || !IsPinnedClusterButton(IdentifySystemButton(element))) {
            continue;
        }

        auto offset = element.ActualOffset();
        auto size = element.ActualSize();
        bounds->first[index] = {offset.x, offset.y, size.x, size.y};
    }

    return bounds;
}

using TaskbarCollapsibleLayoutXamlTraits_ArrangeOverride_t =
    HRESULT(WINAPI*)(void* pThis,
                     void* context,
                     winrt::Windows::Foundation::Size size,
                     winrt::Windows::Foundation::Size* resultSize);
TaskbarCollapsibleLayoutXamlTraits_ArrangeOverride_t
    TaskbarCollapsibleLayoutXamlTraits_ArrangeOverride_Original;
HRESULT WINAPI TaskbarCollapsibleLayoutXamlTraits_ArrangeOverride_Hook(
    void* pThis,
    void* context,
    winrt::Windows::Foundation::Size size,
    winrt::Windows::Foundation::Size* resultSize) {
    

    [[maybe_unused]] static bool hooked = [] {
        Shapes::Rectangle rectangle;
        IUIElement element = rectangle;

        void** vtable = *(void***)winrt::get_abi(element);
        auto arrange = (IUIElement_Arrange_t)vtable[92];
        WindhawkUtils::SetFunctionHook(arrange, IUIElement_Arrange_Hook_StartButtonPosition,
                                       &IUIElement_Arrange_Original);
        Wh_ApplyHookOperations();
        return true;
    }();

    // Arrange can be nested.
    bool prev = g_TaskbarCollapsibleLayoutXamlTraits_ArrangeOverride;
    g_TaskbarCollapsibleLayoutXamlTraits_ArrangeOverride = true;
    HRESULT ret = TaskbarCollapsibleLayoutXamlTraits_ArrangeOverride_Original(
        pThis, context, size, resultSize);
    g_TaskbarCollapsibleLayoutXamlTraits_ArrangeOverride = prev;

    return ret;
}

using ExperienceToggleButton_UpdateButtonPadding_t = void(WINAPI*)(void* pThis);
ExperienceToggleButton_UpdateButtonPadding_t
    ExperienceToggleButton_UpdateButtonPadding_Original_StartButtonPosition;
void WINAPI ExperienceToggleButton_UpdateButtonPadding_Hook_StartButtonPosition(void* pThis) {
    ExperienceToggleButton_UpdateButtonPadding_Original(pThis);

    if (g_unloading) {
        return;
    }

    FrameworkElement toggleButtonElement = nullptr;
    ((IUnknown**)pThis)[1]->QueryInterface(winrt::guid_of<FrameworkElement>(),
                                           winrt::put_abi(toggleButtonElement));
    if (!toggleButtonElement) {
        return;
    }

    auto panelElement =
        FindChildByName(toggleButtonElement, L"ExperienceToggleButtonRootPanel")
            .try_as<Controls::Grid>();
    if (!panelElement) {
        return;
    }

    auto className = winrt::get_class_name(toggleButtonElement);
    if (className == L"Taskbar.ExperienceToggleButton") {
        auto automationId = Automation::AutomationProperties::GetAutomationId(
            toggleButtonElement);
        if (automationId == L"StartButton") {
            // Start button properties differ depending on whether Explorer is
            // started with centered icons or left-aligned icons. This seems to
            // be a bug in Explorer. Compare the start button in these two
            // cases:
            // 1. Left-align in settings, restart Explorer.
            // 2. Center-align in settings, restart Explorer, left-align.
            //
            // You can see that in the second case, the start button lacks the
            // padding on the left.
            //
            // This workaround adds this padding.
            if (panelElement.Width() == 45) {
                panelElement.Width(55);
            }

            if (panelElement.Padding() == Thickness{2, 4, 2, 4}) {
                panelElement.Padding(Thickness{12, 4, 2, 4});
            }
        }
    }
}

// The start button context menu is centered over the start button or aligned to
// its leading edge depending on the taskbar alignment (TaskbarFrame's
// Alignment, where Left=0 and Center=1). Both the placement mode and the anchor
// position are derived from it. With the start button forced to the left, the
// menu should align to the button's leading edge, so report left alignment
// while the menu is being shown, letting the taskbar's own left-alignment code
// position the menu.
using TaskbarFrame_get_Alignment_t = HRESULT(WINAPI*)(void* pThis,
                                                      int* alignment);
TaskbarFrame_get_Alignment_t TaskbarFrame_get_Alignment_Original;
HRESULT WINAPI TaskbarFrame_get_Alignment_Hook(void* pThis, int* alignment) {
    HRESULT hr = TaskbarFrame_get_Alignment_Original(pThis, alignment);
    // Start button always lives inside the centered dock pill in both
    // WidgetLeftmost=1 and WidgetLeftmost=0 modes, so the shell's own alignment
    // places the Start context menu over the button.
    return hr;
}
using AugmentedEntryPointButton_UpdateButtonPadding_t =
    void(WINAPI*)(void* pThis);
AugmentedEntryPointButton_UpdateButtonPadding_t
    AugmentedEntryPointButton_UpdateButtonPadding_Original;
void WINAPI AugmentedEntryPointButton_UpdateButtonPadding_Hook_StartButtonPosition(void* pThis) {
    // Upstream taskbar-start-button-position adds margin.Left = 44 to make room
    // for a Start button pinned at taskbar x=0. Our dock never pins Start outside
    // the pill, and writing margin.Left = 44 leaves the weather widget offset
    // from the left edge after unload.
    AugmentedEntryPointButton_UpdateButtonPadding_Original(pThis);
}

// The alignment above is read while the context menu coroutine resumes (after
// the menu items are fetched asynchronously), not during the initial call, so
// bracket the override around the whole resume.
using ShowStartButtonContextMenuResumeCoro_t = void(WINAPI*)(void* coroFrame);
ShowStartButtonContextMenuResumeCoro_t
    ShowStartButtonContextMenuResumeCoro_Original;
void WINAPI ShowStartButtonContextMenuResumeCoro_Hook(void* coroFrame) {
    

    bool prev = g_inShowStartButtonContextMenu;
    g_inShowStartButtonContextMenu = true;
    ShowStartButtonContextMenuResumeCoro_Original(coroFrame);
    g_inShowStartButtonContextMenu = prev;
}

inline bool ShouldIgnoreTaskbarWndProcMsg(unsigned int msg) {
  switch (msg) {
    case WM_MOUSEMOVE:
    case WM_NCHITTEST:
    case WM_SETCURSOR:
    case WM_NCMOUSEMOVE:
    case WM_MOUSEHOVER:
    case WM_MOUSELEAVE:
    case WM_NCMOUSEHOVER:
    case WM_NCMOUSELEAVE:
    case WM_PAINT:
    case WM_ERASEBKGND:
    case WM_TIMER:
      return true;
    default:
      return false;
  }
}

using TrayUI__Hide_t = void(WINAPI*)(void* pThis);
TrayUI__Hide_t TrayUI__Hide_Original;
void WINAPI TrayUI__Hide_Hook(void* pThis) {
  TrayUI__Hide_Original(pThis);
  ApplySettingsFromTaskbarThreadIfRequired();
}
using CSecondaryTray__AutoHide_t = void(WINAPI*)(void* pThis, bool param1);
CSecondaryTray__AutoHide_t CSecondaryTray__AutoHide_Original;
void WINAPI CSecondaryTray__AutoHide_Hook(void* pThis, bool param1) {
  CSecondaryTray__AutoHide_Original(pThis, param1);
  ApplySettingsFromTaskbarThreadIfRequired();
}
using TrayUI_WndProc_t = LRESULT(WINAPI*)(void* pThis, HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam, bool* flag);
TrayUI_WndProc_t TrayUI_WndProc_Original;
LRESULT WINAPI TrayUI_WndProc_Hook(void* pThis, HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam, bool* flag) {
  if (!ShouldIgnoreTaskbarWndProcMsg(Msg)) ApplySettingsFromTaskbarThreadIfRequired();
  return TrayUI_WndProc_Original(pThis, hWnd, Msg, wParam, lParam, flag);
}
using CSecondaryTray_v_WndProc_t = LRESULT(WINAPI*)(void* pThis, HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam);
CSecondaryTray_v_WndProc_t CSecondaryTray_v_WndProc_Original;
LRESULT WINAPI CSecondaryTray_v_WndProc_Hook(void* pThis, HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam) {
  if (!ShouldIgnoreTaskbarWndProcMsg(Msg)) ApplySettingsFromTaskbarThreadIfRequired();
  return CSecondaryTray_v_WndProc_Original(pThis, hWnd, Msg, wParam, lParam);
}
using CTaskBand__ProcessWindowDestroyed_t = void(WINAPI*)(void* pThis, void* pHwnd);
CTaskBand__ProcessWindowDestroyed_t CTaskBand__ProcessWindowDestroyed_Original;
void WINAPI CTaskBand__ProcessWindowDestroyed_Hook(void* pThis, void* pHwnd) {
  CTaskBand__ProcessWindowDestroyed_Original(pThis, pHwnd);
  ApplySettingsFromTaskbarThreadIfRequired();
}
using CTaskBand__InsertItem_t = long(WINAPI*)(void* pThis, void* pHwnd, void** ppTaskItem, void* pHwnd1, void* pHwnd2);
CTaskBand__InsertItem_t CTaskBand__InsertItem_Original;
long WINAPI CTaskBand__InsertItem_Hook(void* pThis, void* pHwnd, void** ppTaskItem, void* pHwnd1, void* pHwnd2) {
  auto original_call = CTaskBand__InsertItem_Original(pThis, pHwnd, ppTaskItem, pHwnd1, pHwnd2);
  ApplySettingsFromTaskbarThreadIfRequired();
  return original_call;
}
using CTaskBand__UpdateAllIcons_t = void(WINAPI*)(void* pThis);
CTaskBand__UpdateAllIcons_t CTaskBand__UpdateAllIcons_Original;
void WINAPI CTaskBand__UpdateAllIcons_Hook(void* pThis) {
  CTaskBand__UpdateAllIcons_Original(pThis);
  ApplySettingsFromTaskbarThreadIfRequired();
}
using CTaskBand__TaskOrderChanged_t = void(WINAPI*)(void* pThis, void* pTaskGroup, int param);
CTaskBand__TaskOrderChanged_t CTaskBand__TaskOrderChanged_Original;
void WINAPI CTaskBand__TaskOrderChanged_Hook(void* pThis, void* pTaskGroup, int param) {
  CTaskBand__TaskOrderChanged_Original(pThis, pTaskGroup, param);
  ApplySettingsFromTaskbarThreadIfRequired();
}
using CImpWndProc__WndProc_t = __int64(WINAPI*)(void* pThis, void* pHwnd, unsigned int msg, unsigned __int64 wParam, __int64 lParam);
CImpWndProc__WndProc_t CImpWndProc__WndProc_Original;
__int64 WINAPI CImpWndProc__WndProc_Hook(void* pThis, void* pHwnd, unsigned int msg, unsigned __int64 wParam, __int64 lParam) {
  if (!ShouldIgnoreTaskbarWndProcMsg(msg)) ApplySettingsFromTaskbarThreadIfRequired();
  return CImpWndProc__WndProc_Original(pThis, pHwnd, msg, wParam, lParam);
}
using CTaskBand__WndProc_t = __int64(WINAPI*)(void* pThis, void* pHwnd, unsigned int msg, unsigned __int64 wParam, __int64 lParam);
CTaskBand__WndProc_t CTaskBand__WndProc_Original;
__int64 WINAPI CTaskBand__WndProc_Hook(void* pThis, void* pHwnd, unsigned int msg, unsigned __int64 wParam, __int64 lParam) {
  if (!ShouldIgnoreTaskbarWndProcMsg(msg)) ApplySettingsFromTaskbarThreadIfRequired();
  return CTaskBand__WndProc_Original(pThis, pHwnd, msg, wParam, lParam);
}
using CTaskListWnd__WndProc_t = __int64(WINAPI*)(void* pThis, void* pHwnd, unsigned int msg, unsigned __int64 wParam, __int64 lParam);
CTaskListWnd__WndProc_t CTaskListWnd__WndProc_Original;
__int64 WINAPI CTaskListWnd__WndProc_Hook(void* pThis, void* pHwnd, unsigned int msg, unsigned __int64 wParam, __int64 lParam) {
  if (!ShouldIgnoreTaskbarWndProcMsg(msg)) ApplySettingsFromTaskbarThreadIfRequired();
  return CTaskListWnd__WndProc_Original(pThis, pHwnd, msg, wParam, lParam);
}
using CSecondaryTaskBand__WndProc_t = __int64(WINAPI*)(void* pThis, void* pHwnd, unsigned int msg, unsigned __int64 wParam, __int64 lParam);
CSecondaryTaskBand__WndProc_t CSecondaryTaskBand__WndProc_Original;
__int64 WINAPI CSecondaryTaskBand__WndProc_Hook(void* pThis, void* pHwnd, unsigned int msg, unsigned __int64 wParam, __int64 lParam) {
  if (!ShouldIgnoreTaskbarWndProcMsg(msg)) ApplySettingsFromTaskbarThreadIfRequired();
  return CSecondaryTaskBand__WndProc_Original(pThis, pHwnd, msg, wParam, lParam);
}
using CTraySearchControl__WndProc_t = __int64(WINAPI*)(void* pThis, void* pHwnd, unsigned int msg, unsigned __int64 wParam, __int64 lParam);
CTraySearchControl__WndProc_t CTraySearchControl__WndProc_Original;
__int64 WINAPI CTraySearchControl__WndProc_Hook(void* pThis, void* pHwnd, unsigned int msg, unsigned __int64 wParam, __int64 lParam) {
  if (!ShouldIgnoreTaskbarWndProcMsg(msg)) ApplySettingsFromTaskbarThreadIfRequired();
  return CTraySearchControl__WndProc_Original(pThis, pHwnd, msg, wParam, lParam);
}
interface ITaskGroup;
interface ITaskItem;
using CTaskBand__UpdateItemIcon_WithArgs_t = void(WINAPI*)(void* pThis, ITaskGroup* param1, ITaskItem* param2);
CTaskBand__UpdateItemIcon_WithArgs_t CTaskBand__UpdateItemIcon_WithArgs_Original;
void WINAPI CTaskBand__UpdateItemIcon_WithArgs_Hook(void* pThis, ITaskGroup* param1, ITaskItem* param2) {
  CTaskBand__UpdateItemIcon_WithArgs_Original(pThis, param1, param2);
  ApplySettingsFromTaskbarThreadIfRequired();
}
using CTaskBand_RemoveIcon_WithArgs_t = void(WINAPI*)(void* pThis, ITaskItem* param1);
CTaskBand_RemoveIcon_WithArgs_t CTaskBand_RemoveIcon_WithArgs_Original;
void WINAPI CTaskBand_RemoveIcon_WithArgs_Hook(void* pThis, ITaskItem* param1) {
  CTaskBand_RemoveIcon_WithArgs_Original(pThis, param1);
  ApplySettingsFromTaskbarThreadIfRequired();
}

using ITaskbarSettings_get_Alignment_t = HRESULT(WINAPI*)(void* pThis, int* alignment);
ITaskbarSettings_get_Alignment_t ITaskbarSettings_get_Alignment_Original;
HRESULT WINAPI ITaskbarSettings_get_Alignment_Hook(void* pThis, int* alignment) {
  HRESULT ret = ITaskbarSettings_get_Alignment_Original(pThis, alignment);
  if (SUCCEEDED(ret) && !g_unloading && alignment) {
    *alignment = 1;
  }
  return ret;
}
#include <windowsx.h>
using CTaskListWnd_ComputeJumpViewPosition_t = HRESULT(WINAPI*)(void* pThis, void* taskBtnGroup, int param2, winrt::Windows::Foundation::Point* point, HorizontalAlignment* horizontalAlignment, VerticalAlignment* verticalAlignment);
CTaskListWnd_ComputeJumpViewPosition_t CTaskListWnd_ComputeJumpViewPosition_Original;
HRESULT WINAPI CTaskListWnd_ComputeJumpViewPosition_Hook(void* pThis, void* taskBtnGroup, int param2, winrt::Windows::Foundation::Point* point, HorizontalAlignment* horizontalAlignment, VerticalAlignment* verticalAlignment) {
  HRESULT ret = CTaskListWnd_ComputeJumpViewPosition_Original(pThis, taskBtnGroup, param2, point, horizontalAlignment, verticalAlignment);
  if (!g_unloading && point) {
    const DWORD messagePos = GetMessagePos();
    point->X = static_cast<float>(GET_X_LPARAM(messagePos));
  }
  return ret;
}

using TrayUI__OnDPIChanged_WithoutArgs_t = void(WINAPI*)(void* pThis);
TrayUI__OnDPIChanged_WithoutArgs_t TrayUI__OnDPIChanged_WithoutArgs_Original;
void WINAPI TrayUI__OnDPIChanged_WithoutArgs_Hook(void* pThis) {
  TrayUI__OnDPIChanged_WithoutArgs_Original(pThis);
  g_invalidateDimensions = true;
}

void AppendTaskbarDllHooksStartButtonPosition(
    std::vector<WindhawkUtils::SYMBOL_HOOK>& hooks) {
    WindhawkUtils::SYMBOL_HOOK taskbarDllCoreHooks[] = {
        {
            {LR"(const CTaskBand::`vftable'{for `ITaskListWndSite'})"},
            &CTaskBand_ITaskListWndSite_vftable,
        },
        {
            {LR"(const CSecondaryTaskBand::`vftable'{for `ITaskListWndSite'})"},
            &CSecondaryTaskBand_ITaskListWndSite_vftable,
        },
        {
            {LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CTaskBand::GetTaskbarHost(void)const )"},
            &CTaskBand_GetTaskbarHost_Original,
        },
        {
            {LR"(public: int __cdecl TaskbarHost::FrameHeight(void)const )"},
            &TaskbarHost_FrameHeight_Original,
        },
        {
            {LR"(public: virtual class std::shared_ptr<class TaskbarHost> __cdecl CSecondaryTaskBand::GetTaskbarHost(void)const )"},
            &CSecondaryTaskBand_GetTaskbarHost_Original,
        },
        {
            {LR"(public: void __cdecl std::_Ref_count_base::_Decref(void))"},
            &std__Ref_count_base__Decref_Original,
        },
    };
    for (auto& hook : taskbarDllCoreHooks) {
        hooks.push_back(std::move(hook));
    }
}

bool HookTaskbarDllSymbolsStartButtonPosition() {
    if (g_unifiedTaskbarDllHooked.load()) {
        return true;
    }

    HMODULE module =
        LoadLibraryEx(L"taskbar.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!module) {
        Wh_Log(L"Failed to load taskbar.dll");
        return false;
    }

    std::vector<WindhawkUtils::SYMBOL_HOOK> taskbarDllCoreHooks;
    AppendTaskbarDllHooksStartButtonPosition(taskbarDllCoreHooks);

    if (!HookSymbols(module, taskbarDllCoreHooks.data(),
                     taskbarDllCoreHooks.size())) {
        Wh_Log(L"taskbar.dll core hooks failed");
        return false;
    }

    return true;
}

using TaskbarTelemetry_StartItemEntranceAnimation_t = void(WINAPI*)(const bool&);
static TaskbarTelemetry_StartItemEntranceAnimation_t orig_StartItemEntranceAnimation = nullptr;

using TaskbarTelemetry_StartItemPlateEntranceAnimation_t = void(WINAPI*)(const bool&);
static TaskbarTelemetry_StartItemPlateEntranceAnimation_t orig_StartItemPlateEntranceAnimation = nullptr;

void WINAPI Hook_StartItemEntranceAnimation_call(const bool& b) {
  Wh_Log(L"[Hook] TaskbarTelemetry::StartItemEntranceAnimation(%d)", b);
  orig_StartItemEntranceAnimation(b);
  ApplySettingsDebounced(50);
}

void WINAPI Hook_StartItemPlateEntranceAnimation_call(const bool& b) {
  Wh_Log(L"[Hook] TaskbarTelemetry::StartItemPlateEntranceAnimation(%d)", b);
  orig_StartItemPlateEntranceAnimation(b);
  ApplySettingsDebounced(50);
}

using TaskbarTelemetry_StartEntranceAnimationCompleted_WithoutArgs_t = void(WINAPI*)(void* pThis);
TaskbarTelemetry_StartEntranceAnimationCompleted_WithoutArgs_t TaskbarTelemetry_StartEntranceAnimationCompleted_WithoutArgs_Original;
static void WINAPI TaskbarTelemetry_StartEntranceAnimationCompleted_WithoutArgs_Hook(void* pThis) {
  Wh_Log(L"Method called: TaskbarTelemetry_StartEntranceAnimationCompleted");
  TaskbarTelemetry_StartEntranceAnimationCompleted_WithoutArgs_Original(pThis);
  ApplySettingsDebounced(300);
  return;
}

using TaskbarTelemetry_StartHideAnimationCompleted_WithoutArgs_t = void(WINAPI*)(void* pThis);
TaskbarTelemetry_StartHideAnimationCompleted_WithoutArgs_t TaskbarTelemetry_StartHideAnimationCompleted_WithoutArgs_Original;
static void WINAPI TaskbarTelemetry_StartHideAnimationCompleted_WithoutArgs_Hook(void* pThis) {
  TaskbarTelemetry_StartHideAnimationCompleted_WithoutArgs_Original(pThis);
  Wh_Log(L"Method called: TaskbarTelemetry_StartHideAnimationCompleted");
  ApplySettingsDebounced(300);
  return;
}
void AppendTaskbarViewDllHooksStartButtonPosition(
    std::vector<WindhawkUtils::SYMBOL_HOOK>& hooks) {
    WindhawkUtils::SYMBOL_HOOK symbolHooks[] = {
        {{LR"(public: static void __cdecl TaskbarTelemetry::StartItemEntranceAnimation<bool const &>(bool const &))"},
         &orig_StartItemEntranceAnimation, Hook_StartItemEntranceAnimation_call,
         true},
        {{LR"(public: static void __cdecl TaskbarTelemetry::StartItemPlateEntranceAnimation<bool const &>(bool const &))"},
         &orig_StartItemPlateEntranceAnimation,
         Hook_StartItemPlateEntranceAnimation_call, true},
        {{LR"(public: static void __cdecl TaskbarTelemetry::StartHideAnimationCompleted(void))"},
         &TaskbarTelemetry_StartHideAnimationCompleted_WithoutArgs_Original,
         TaskbarTelemetry_StartHideAnimationCompleted_WithoutArgs_Hook, true},
        {{LR"(public: static void __cdecl TaskbarTelemetry::StartEntranceAnimationCompleted(void))"},
         &TaskbarTelemetry_StartEntranceAnimationCompleted_WithoutArgs_Original,
         TaskbarTelemetry_StartEntranceAnimationCompleted_WithoutArgs_Hook,
         true},
        {
            {LR"(protected: virtual void __cdecl winrt::Taskbar::implementation::AugmentedEntryPointButton::UpdateButtonPadding(void))"},
            &AugmentedEntryPointButton_UpdateButtonPadding_Original,
            AugmentedEntryPointButton_UpdateButtonPadding_Hook_StartButtonPosition,
            true,
        },
    };

    WindhawkUtils::SYMBOL_HOOK symbolHooksCore[] = {
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskbarCollapsibleLayout,struct winrt::Microsoft::UI::Xaml::Controls::IVirtualizingLayoutOverrides>::ArrangeOverride(void *,struct winrt::Windows::Foundation::Size,struct winrt::Windows::Foundation::Size *))"},
            &TaskbarCollapsibleLayoutXamlTraits_ArrangeOverride_Original,
            TaskbarCollapsibleLayoutXamlTraits_ArrangeOverride_Hook,
        },
        {
            {LR"(public: virtual int __cdecl winrt::impl::produce<struct winrt::Taskbar::implementation::TaskbarFrame,struct winrt::Taskbar::ITaskbarFrame>::get_Alignment(int *))"},
            &TaskbarFrame_get_Alignment_Original,
            TaskbarFrame_get_Alignment_Hook,
        },
        {
            {LR"(static  winrt::Taskbar::implementation::ContextMenus::ShowStartButtonContextMenuAsync$_ResumeCoro$1())"},
            &ShowStartButtonContextMenuResumeCoro_Original,
            ShowStartButtonContextMenuResumeCoro_Hook,
        },
        {
            {LR"(public: class std::vector<struct winrt::Windows::Foundation::Rect,class std::allocator<struct winrt::Windows::Foundation::Rect> > const & __cdecl winrt::Taskbar::implementation::TaskbarFrame::ChildItemBounds(void)const )"},
            &TaskbarFrame_ChildItemBounds_Original,
            TaskbarFrame_ChildItemBounds_Hook,
            true,
        },
    };

    for (auto& hook : symbolHooksCore) {
        hooks.push_back(std::move(hook));
    }
    for (auto& hook : symbolHooks) {
        hooks.push_back(std::move(hook));
    }
}

void PostHookTaskbarViewDllSymbolsStartButtonPosition() {
    if (g_experienceToggleButton_UpdateButtonPadding_Addr) {
        WindhawkUtils::SetFunctionHook(
            (ExperienceToggleButton_UpdateButtonPadding_t)
                g_experienceToggleButton_UpdateButtonPadding_Addr,
            ExperienceToggleButton_UpdateButtonPadding_Hook_StartButtonPosition,
            &ExperienceToggleButton_UpdateButtonPadding_Original_StartButtonPosition);
    }
}

bool HookTaskbarViewDllSymbolsStartButtonPosition(HMODULE module) {
    // Taskbar.View.dll standalone fallback (normally hooked in a single
    // unified batch by HookTaskbarViewDllSymbols).
    std::vector<WindhawkUtils::SYMBOL_HOOK> hooks;
    hooks.reserve(10);
    AppendTaskbarViewDllHooksStartButtonPosition(hooks);
    hooks.push_back({
        {LR"(protected: virtual void __cdecl winrt::Taskbar::implementation::ExperienceToggleButton::UpdateButtonPadding(void))"},
        &ExperienceToggleButton_UpdateButtonPadding_Original_StartButtonPosition,
        ExperienceToggleButton_UpdateButtonPadding_Hook_StartButtonPosition,
    });

    if (!HookSymbols(module, hooks.data(), hooks.size())) {
        Wh_Log(L"Taskbar.View core hooks failed");
        return false;
    }

    return true;
}

void HandleLoadedModuleIfTaskbarView(HMODULE module, LPCWSTR lpLibFileName) {
    if (!g_taskbarViewDllLoadedStartButtonPosition && GetTaskbarViewModuleHandle() == module &&
        !g_taskbarViewDllLoadedStartButtonPosition.exchange(true)) {
        Wh_Log(L"Loaded %s", lpLibFileName);

        if (HookTaskbarViewDllSymbolsStartButtonPosition(module)) {
            Wh_ApplyHookOperations();
        }
    }
}

using LoadLibraryExW_t = decltype(&LoadLibraryExW);
HMODULE WINAPI LoadLibraryExW_Hook_StartButtonPosition(LPCWSTR lpLibFileName,
                                   HANDLE hFile,
                                   DWORD dwFlags) {
    HMODULE module = LoadLibraryExW_Original(lpLibFileName, hFile, dwFlags);
    if (module) {
        HandleLoadedModuleIfTaskbarView(module, lpLibFileName);
    }

    return module;
}

std::wstring GetProcessFileName(DWORD dwProcessId) {
    HANDLE hProcess =
        OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, dwProcessId);
    if (!hProcess) {
        return std::wstring{};
    }

    WCHAR processPath[MAX_PATH];

    DWORD dwSize = ARRAYSIZE(processPath);
    if (!QueryFullProcessImageName(hProcess, 0, processPath, &dwSize)) {
        CloseHandle(hProcess);
        return std::wstring{};
    }

    CloseHandle(hProcess);

    PCWSTR processFileName = wcsrchr(processPath, L'\\');
    if (!processFileName) {
        return std::wstring{};
    }

    processFileName++;
    return processFileName;
}

bool IsStartMenuOpen() {
    bool open = false;
    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            WCHAR szClassName[32];
            if (GetClassName(hWnd, szClassName, ARRAYSIZE(szClassName)) == 0 ||
                _wcsicmp(szClassName, L"Windows.UI.Core.CoreWindow") != 0) {
                return TRUE;
            }

            DWORD dwProcessId = 0;
            if (!GetWindowThreadProcessId(hWnd, &dwProcessId)) {
                return TRUE;
            }

            std::wstring processFileName = GetProcessFileName(dwProcessId);
            if (_wcsicmp(processFileName.c_str(),
                         L"StartMenuExperienceHost.exe") != 0) {
                return TRUE;
            }

            // The start menu window stays cloaked while hidden and is uncloaked
            // while shown.
            BOOL cloaked = FALSE;
            if (SUCCEEDED(DwmGetWindowAttribute(hWnd, DWMWA_CLOAKED, &cloaked,
                                                sizeof(cloaked))) &&
                !cloaked) {
                *(bool*)lParam = true;
            }

            return FALSE;
        },
        (LPARAM)&open);

    return open;
}

HWND GetTaskbarForMonitor(HMONITOR monitor) {
    HWND hTaskbarWnd = FindWindow(L"Shell_TrayWnd", nullptr);
    if (!hTaskbarWnd) {
        return nullptr;
    }

    HMONITOR taskbarMonitor = (HMONITOR)GetProp(hTaskbarWnd, L"TaskbarMonitor");
    if (taskbarMonitor == monitor) {
        return hTaskbarWnd;
    }

    DWORD taskbarThreadId = GetWindowThreadProcessId(hTaskbarWnd, nullptr);
    if (!taskbarThreadId) {
        return nullptr;
    }

    struct EnumData {
        HMONITOR monitor;
        HWND result;
    } enumData = {monitor, nullptr};

    EnumThreadWindows(
        taskbarThreadId,
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            auto& data = *reinterpret_cast<EnumData*>(lParam);

            WCHAR szClassName[32];
            if (GetClassName(hWnd, szClassName, ARRAYSIZE(szClassName)) == 0) {
                return TRUE;
            }

            if (_wcsicmp(szClassName, L"Shell_SecondaryTrayWnd") != 0) {
                return TRUE;
            }

            HMONITOR taskbarMonitor =
                (HMONITOR)GetProp(hWnd, L"TaskbarMonitor");
            if (taskbarMonitor != data.monitor) {
                return TRUE;
            }

            data.result = hWnd;
            return FALSE;
        },
        reinterpret_cast<LPARAM>(&enumData));

    return enumData.result;
}

// A vertical taskbar window is taller than it's wide, also while auto-hidden.
bool IsVerticalTaskbarOnMonitor(HMONITOR monitor) {
    HWND hTaskbarWnd = GetTaskbarForMonitor(monitor);
    RECT rect;
    if (!hTaskbarWnd || !GetWindowRect(hTaskbarWnd, &rect)) {
        return false;
    }

    return rect.bottom - rect.top > rect.right - rect.left;
}
bool IsNotificationCenterWindowCandidate(HWND hWnd,
                                         const std::wstring& processFileName,
                                         const std::wstring& windowClassName,
                                         int left,
                                         int width);
BOOL WINAPI SetWindowPos_Hook(HWND hWnd, HWND hWndInsertAfter, int X, int Y, int cx, int cy, UINT uFlags);
using DwmSetWindowAttribute_t = decltype(&DwmSetWindowAttribute);
DwmSetWindowAttribute_t DwmSetWindowAttribute_Original;
HRESULT WINAPI DwmSetWindowAttribute_Hook(HWND hwnd,
                                          DWORD dwAttribute,
                                          LPCVOID pvAttribute,
                                          DWORD cbAttribute) {
    auto original = [=]() {
        return DwmSetWindowAttribute_Original(hwnd, dwAttribute, pvAttribute,
                                              cbAttribute);
    };

    if (dwAttribute != DWMWA_CLOAK || cbAttribute != sizeof(BOOL)) {
        return original();
    }

    BOOL cloak = *(BOOL*)pvAttribute;

    // This hook runs for every window in the process on every cloak change - menus, tooltips, the
    // IME window, every popup - so it must not resolve a process name or write a log line per call.
    // The class check is local and cheap, and only the two XAML surfaces this hook targets get
    // past it. The unconditional logging that used to be here cost an OpenProcess plus two log
    // lines per call, which is enough to make popups feel like they never appear.
    DWORD processId = 0;
    if (!hwnd || !GetWindowThreadProcessId(hwnd, &processId)) {
        return original();
    }
    TCHAR className[256] = {};
    GetClassName(hwnd, className, ARRAYSIZE(className));
    if (_wcsicmp(className, L"Windows.UI.Core.CoreWindow") != 0) {
        return original();
    }
    std::wstring windowClassName(className);
    std::wstring processFileName = GetProcessFileName(processId);

    enum class DwmTarget {
        SearchHost,ShellExperienceHost,
    };
    DwmTarget target;

    if (_wcsicmp(processFileName.c_str(), L"SearchHost.exe") == 0) {
        target = DwmTarget::SearchHost;
    } else if (_wcsicmp(processFileName.c_str(), L"ShellExperienceHost.exe") == 0) { 
        target = DwmTarget::ShellExperienceHost;
    } else {
        return original();
    }

    HMONITOR monitor = MonitorFromWindow(hwnd, MONITOR_DEFAULTTONEAREST);

    MONITORINFO monitorInfo{
        .cbSize = sizeof(MONITORINFO),
    };
    GetMonitorInfo(monitor, &monitorInfo);

    UINT monitorDpiX = 96;
    UINT monitorDpiY = 96;
    GetDpiForMonitor(monitor, MDT_DEFAULT, &monitorDpiX, &monitorDpiY);
    auto monitorName = GetMonitorName(monitor);
    auto iterationTbStates = g_taskbarStates.find(monitorName);
    TaskbarState* taskbarState = iterationTbStates != g_taskbarStates.end() ? &iterationTbStates->second : nullptr;
    RECT targetRect;
    if (!GetWindowRect(hwnd, &targetRect)) {
        return original();
    }

    int x = targetRect.left;
    int y = targetRect.top;
    int cx = targetRect.right - targetRect.left;
    int cy = targetRect.bottom - targetRect.top;
    const bool isNotificationCenter =
      IsNotificationCenterWindowCandidate(hwnd, processFileName,
                        windowClassName, x, cx);
    if (target == DwmTarget::SearchHost) {
        // Only change the position along the taskbar: x, or y with a vertical
        // taskbar.
        bool vertical;
        int newPos;

        if (g_settings_startbuttonposition.startMenuOnTheLeft && !cloak &&
            (g_settings_startbuttonposition.searchMenuPositionInAllCases || IsStartMenuOpen())) {
            vertical = IsVerticalTaskbarOnMonitor(monitor);
            int pos = vertical ? y : x;
            int workAreaStart =
                vertical ? monitorInfo.rcWork.top : monitorInfo.rcWork.left;

            // Only a window centered on the monitor is moved (within a pixel,
            // to allow for rounding). One positioned by the search box or
            // button, or already moved, stays.
            int monitorStart = vertical ? monitorInfo.rcMonitor.top
                                        : monitorInfo.rcMonitor.left;
            int monitorEnd = vertical ? monitorInfo.rcMonitor.bottom
                                      : monitorInfo.rcMonitor.right;
            int size = vertical ? cy : cx;
            int centeredPos =
                monitorStart + (monitorEnd - monitorStart - size) / 2;
            if (std::abs(pos - centeredPos) > 1) {
                return original();
            }

            newPos = workAreaStart;
            g_searchMenuWnd = hwnd;
            g_searchMenuOriginalPos = pos;
            g_searchMenuVertical = vertical;
            g_searchMenuMonitor = monitor;
        } else {
            if (hwnd != g_searchMenuWnd) {
                return original();
            }

            vertical = g_searchMenuVertical;
            newPos = g_searchMenuOriginalPos;
            bool monitorMatches = monitor == g_searchMenuMonitor;

            g_searchMenuWnd = nullptr;
            g_searchMenuMonitor = nullptr;

            if (!monitorMatches) {
                return original();
            }
        }

        int& pos = vertical ? y : x;
        if (newPos == pos) {
            return original();
        }

        Wh_Log(L"Adjusting search menu %s: %d -> %d", vertical ? L"y" : L"x",
               pos, newPos);

        pos = newPos;
    }
    else if (target == DwmTarget::ShellExperienceHost) {
      const bool moveNotificationCenter =
          Wh_GetIntSetting(L"MoveFlyoutNotificationCenter") != 0;
      if (!isNotificationCenter || !moveNotificationCenter ||
        g_unloading) {
        return original();
      }
        int lastRecordedTrayRightMostEdgeForMonitor = taskbarState ? taskbarState->lastRightMostEdgeTray : Wh_GetIntValue((L"lastRightMostEdgeTray_" + monitorName).c_str(), -1);
        float lastLeftMostEdgeTray = taskbarState ? taskbarState->lastLeftMostEdgeTray : static_cast<float>(Wh_GetIntValue((L"lastLeftMostEdgeTray_" + monitorName).c_str(), -1));
        float dpiScale = monitorDpiX / 96.0f;
        float absRootWidth = taskbarState && taskbarState->lastRootWidth > 0.0f
                                 ? taskbarState->lastRootWidth * dpiScale
                                 : static_cast<float>(monitorInfo.rcMonitor.right - monitorInfo.rcMonitor.left);
        if (lastRecordedTrayRightMostEdgeForMonitor < 1 ||
            (lastLeftMostEdgeTray > 0.0f && (x + (cx / 2.0f)) < (lastLeftMostEdgeTray * dpiScale))) {
          return original();
        }
        g_notificationCenterWnd = hwnd;
        if (g_notificationCenterOriginalX < 0) {
          g_notificationCenterOriginalX = x;
        }
        const bool alignFlyoutInner = Wh_GetIntSetting(L"AlignFlyoutInner") != 0;
        x = static_cast<int>(lastRecordedTrayRightMostEdgeForMonitor * dpiScale -
                             (alignFlyoutInner ? (cx - (12 * dpiScale))
                                               : (cx / 2.0f)));
        x = std::max(0, std::min(x, static_cast<int>(absRootWidth - cx)));
        SetWindowPos(hwnd, nullptr, x, y, cx, cy,
                     SWP_NOZORDER | SWP_NOACTIVATE);
        return original();
    }

    // Move a window that's being shown before uncloaking it, and one that's
    // being hidden after cloaking it, so that the move isn't visible.
    if (!cloak) {
        SetWindowPos(hwnd, nullptr, x, y, cx, cy,
                     SWP_NOZORDER | SWP_NOACTIVATE);
        return original();
    }

    HRESULT hr = original();
    SetWindowPos(hwnd, nullptr, x, y, cx, cy, SWP_NOZORDER | SWP_NOACTIVATE);
    return hr;
}

using SearchBoxOnTaskbarSearchAppPositioner_GetAppRectForSearchBoxOnTaskbar_t =
    RECT*(WINAPI*)(void* pThis,
                   RECT* result,
                   const void* monitorInfo,
                   bool rtl,
                   int width,
                   int height,
                   bool fullWidth);
SearchBoxOnTaskbarSearchAppPositioner_GetAppRectForSearchBoxOnTaskbar_t
    SearchBoxOnTaskbarSearchAppPositioner_GetAppRectForSearchBoxOnTaskbar;

using Mirror_IsThreadRTL_t = int(WINAPI*)();
Mirror_IsThreadRTL_t Mirror_IsThreadRTL;

// Depending on how the search app is activated, the search window positioner
// places the window by the search button and then, for a center-aligned
// taskbar, centers it on the monitor, instead of using its usual position, such
// as by the search box. With the search button pinned to the left, the usual
// position is used, which is also where the search app expects the search box
// to be. A vertical taskbar has no search box, and the window stays centered.
// When opened from the Start menu, the window is left as is, to be positioned
// along with the Start menu.
using SearchBoxOnTaskbarSearchAppPositioner_AdjustAppRectForCenterAlignedTaskbar_t =
    void(WINAPI*)(void* pThis,
                  RECT* appRect,
                  const void* monitorInfo,
                  int width);
SearchBoxOnTaskbarSearchAppPositioner_AdjustAppRectForCenterAlignedTaskbar_t
    SearchBoxOnTaskbarSearchAppPositioner_AdjustAppRectForCenterAlignedTaskbar_Original;
void WINAPI
SearchBoxOnTaskbarSearchAppPositioner_AdjustAppRectForCenterAlignedTaskbar_Hook(
    void* pThis,
    RECT* appRect,
    const void* monitorInfo,
    int width) {
    RECT originalRect = *appRect;

    SearchBoxOnTaskbarSearchAppPositioner_AdjustAppRectForCenterAlignedTaskbar_Original(
        pThis, appRect, monitorInfo, width);

    if (!g_settings_startbuttonposition.otherSystemButtonsOnTheLeft || g_unloading) {
        return;
    }

    // Not centered horizontally, e.g. with a vertical taskbar.
    if (appRect->left == originalRect.left || IsStartMenuOpen()) {
        return;
    }

    RECT rect;
    SearchBoxOnTaskbarSearchAppPositioner_GetAppRectForSearchBoxOnTaskbar(
        pThis, &rect, monitorInfo, Mirror_IsThreadRTL() != 0, width, 0, false);

    // The usual positioning centers the window if it doesn't fit by the search
    // box. The monitor info starts with the monitor rect.
    const RECT* monitorRect = (const RECT*)monitorInfo;
    if (rect.left < monitorRect->left || rect.right > monitorRect->right) {
        return;
    }

    appRect->left = rect.left;
}

bool HookTwinuiPcshellSymbols() {
    HMODULE module = LoadLibraryEx(L"twinui.pcshell.dll", nullptr,
                                   LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (!module) {
        Wh_Log(L"Failed to load twinui.pcshell.dll");
        return false;
    }

    // twinui.pcshell.dll
    WindhawkUtils::SYMBOL_HOOK twinuiPcshellHooks[] = {
        {
            {LR"(private: struct tagRECT __cdecl SearchBoxOnTaskbarSearchAppPositioner::GetAppRectForSearchBoxOnTaskbar(struct MonitorInfo const &,bool,int,int,bool))"},
            &SearchBoxOnTaskbarSearchAppPositioner_GetAppRectForSearchBoxOnTaskbar,
        },
        {
            {LR"(int __cdecl Mirror_IsThreadRTL(void))"},
            &Mirror_IsThreadRTL,
        },
        {
            {LR"(private: void __cdecl SearchBoxOnTaskbarSearchAppPositioner::AdjustAppRectForCenterAlignedTaskbar(struct tagRECT *,struct MonitorInfo,int))"},
            &SearchBoxOnTaskbarSearchAppPositioner_AdjustAppRectForCenterAlignedTaskbar_Original,
            SearchBoxOnTaskbarSearchAppPositioner_AdjustAppRectForCenterAlignedTaskbar_Hook,
        },
    };

    return HookSymbols(module, twinuiPcshellHooks,
                       ARRAYSIZE(twinuiPcshellHooks));
}

namespace StartMenuUI {

// Overrides a property's local value, keeping the latest local value set by
// Windows to restore it, or to clear the property if there's none.
template <typename T>
class PropertyOverride {
   public:
    using PropertyGetter = DependencyProperty (*)();

    explicit PropertyOverride(PropertyGetter property) : m_property(property) {}

    void Set(DependencyObject element, T value) {
        auto property = m_property();
        auto localValue = element.ReadLocalValue(property).try_as<T>();
        if (m_element.get() != element || localValue != m_value) {
            m_element = element;
            m_windowsValue = localValue;
        }

        m_value = value;
        element.SetValue(property, winrt::box_value(value));
    }

    void Restore() {
        auto element = m_element.get();
        m_element = nullptr;
        if (!element) {
            return;
        }

        auto property = m_property();
        if (element.ReadLocalValue(property).try_as<T>() != m_value) {
            return;
        }

        if (m_windowsValue) {
            element.SetValue(property, winrt::box_value(*m_windowsValue));
        } else {
            element.ClearValue(property);
        }
    }

    // Stops overriding, leaving the current value.
    void Release() { m_element = nullptr; }

   private:
    PropertyGetter m_property;
    winrt::weak_ref<DependencyObject> m_element;
    std::optional<T> m_windowsValue;
    T m_value{};
};

// The Start menu is moved to the left, or to the top with a vertical taskbar,
// which has the Start menu next to it. Its position along the other axis is
// left to Windows, which sets it for the side the taskbar is docked to, also
// when the taskbar orientation changes.
bool g_inApplyStyle;
PropertyOverride<double> g_canvasTopOverride{&Controls::Canvas::TopProperty};
PropertyOverride<double> g_canvasLeftOverride{&Controls::Canvas::LeftProperty};
PropertyOverride<VerticalAlignment> g_verticalAlignmentOverride{
    &FrameworkElement::VerticalAlignmentProperty};
PropertyOverride<HorizontalAlignment> g_horizontalAlignmentOverride{
    &FrameworkElement::HorizontalAlignmentProperty};
PropertyOverride<Thickness> g_marginOverride{&FrameworkElement::MarginProperty};
winrt::weak_ref<DependencyObject> g_startSizingFrameWeakRef;
int64_t g_canvasTopPropertyChangedToken;
int64_t g_canvasLeftPropertyChangedToken;
winrt::weak_ref<DependencyObject> g_frameRootWeakRef;
int64_t g_verticalAlignmentPropertyChangedToken;
int64_t g_horizontalAlignmentPropertyChangedToken;
winrt::event_token g_visibilityChangedToken;

HWND GetCoreWnd() {
    struct ENUM_WINDOWS_PARAM {
        HWND* hWnd;
    };

    HWND hWnd = nullptr;
    ENUM_WINDOWS_PARAM param = {&hWnd};
    EnumWindows(
        [](HWND hWnd, LPARAM lParam) -> BOOL {
            ENUM_WINDOWS_PARAM& param = *(ENUM_WINDOWS_PARAM*)lParam;

            DWORD dwProcessId = 0;
            if (!GetWindowThreadProcessId(hWnd, &dwProcessId) ||
                dwProcessId != GetCurrentProcessId()) {
                return TRUE;
            }

            WCHAR szClassName[32];
            if (GetClassName(hWnd, szClassName, ARRAYSIZE(szClassName)) == 0) {
                return TRUE;
            }

            if (_wcsicmp(szClassName, L"Windows.UI.Core.CoreWindow") == 0) {
                *param.hWnd = hWnd;
                return FALSE;
            }

            return TRUE;
        },
        (LPARAM)&param);

    return hWnd;
}

void ApplyStyle();

void ApplyStyleClassicStartMenu(FrameworkElement content,
                                bool verticalTaskbar) {
    FrameworkElement startSizingFrame =
        FindChildByClassName(content, L"StartDocked.StartSizingFrame");
    if (!startSizingFrame) {
        Wh_Log(L"Failed to find StartDocked.StartSizingFrame");
        return;
    }

    if (g_unloading) {
        g_canvasLeftOverride.Restore();
        g_canvasTopOverride.Restore();
        return;
    }

    constexpr int kStartMenuMargin = 12;

    if (verticalTaskbar) {
        g_canvasLeftOverride.Release();
        Wh_Log(L"Setting Canvas.Top to %d", kStartMenuMargin);
        g_canvasTopOverride.Set(startSizingFrame, kStartMenuMargin);
    } else {
        g_canvasTopOverride.Release();
        Wh_Log(L"Setting Canvas.Left to %d", kStartMenuMargin);
        g_canvasLeftOverride.Set(startSizingFrame, kStartMenuMargin);
    }

    // Subscribe to Canvas.Top and Canvas.Left property changes to apply custom
    // styles right when that happens. Without it, the start menu may end up
    // truncated. A simple reproduction is to open the start menu on different
    // monitors, each with a different resolution/DPI/taskbar side.
    if (!g_startSizingFrameWeakRef.get()) {
        auto startSizingFrameDo = startSizingFrame.as<DependencyObject>();

        g_startSizingFrameWeakRef = startSizingFrameDo;

        g_canvasTopPropertyChangedToken =
            startSizingFrameDo.RegisterPropertyChangedCallback(
                Controls::Canvas::TopProperty(),
                [](DependencyObject sender, DependencyProperty property) {
                    double top =
                        Controls::Canvas::GetTop(sender.as<FrameworkElement>());
                    Wh_Log(L"Canvas.Top changed to %f", top);
                    if (!g_inApplyStyle) {
                        ApplyStyle();
                    }
                });

        g_canvasLeftPropertyChangedToken =
            startSizingFrameDo.RegisterPropertyChangedCallback(
                Controls::Canvas::LeftProperty(),
                [](DependencyObject sender, DependencyProperty property) {
                    double left = Controls::Canvas::GetLeft(
                        sender.as<FrameworkElement>());
                    Wh_Log(L"Canvas.Left changed to %f", left);
                    if (!g_inApplyStyle) {
                        ApplyStyle();
                    }
                });
    }
}

void ApplyStyleRedesignedStartMenu(FrameworkElement content,
                                   bool verticalTaskbar) {
    FrameworkElement frameRoot = FindChildByName(content, L"FrameRoot");
    if (!frameRoot) {
        Wh_Log(L"Failed to find Start menu frame root");
        return;
    }

    if (g_unloading) {
        g_horizontalAlignmentOverride.Restore();
        g_verticalAlignmentOverride.Restore();
        g_marginOverride.Restore();
        return;
    }

    g_marginOverride.Restore();

    if (verticalTaskbar) {
        g_horizontalAlignmentOverride.Release();

        // Keep the vertical margin set by Windows, moved to the bottom so that
        // it doesn't offset the menu from the top.
        auto margin = frameRoot.Margin();
        margin.Bottom += margin.Top;
        margin.Top = 0;
        g_marginOverride.Set(frameRoot, margin);

        g_verticalAlignmentOverride.Set(frameRoot, VerticalAlignment::Top);
    } else {
        g_verticalAlignmentOverride.Release();
        g_horizontalAlignmentOverride.Set(frameRoot, HorizontalAlignment::Left);
    }

    if (!g_frameRootWeakRef.get()) {
        auto frameRootDo = frameRoot.as<DependencyObject>();

        g_frameRootWeakRef = frameRootDo;

        g_verticalAlignmentPropertyChangedToken =
            frameRootDo.RegisterPropertyChangedCallback(
                FrameworkElement::VerticalAlignmentProperty(),
                [](DependencyObject sender, DependencyProperty property) {
                    auto alignment =
                        sender.as<FrameworkElement>().VerticalAlignment();
                    Wh_Log(L"FrameRoot VerticalAlignment changed to %d",
                           static_cast<int>(alignment));
                    if (!g_inApplyStyle) {
                        ApplyStyle();
                    }
                });

        g_horizontalAlignmentPropertyChangedToken =
            frameRootDo.RegisterPropertyChangedCallback(
                FrameworkElement::HorizontalAlignmentProperty(),
                [](DependencyObject sender, DependencyProperty property) {
                    auto alignment =
                        sender.as<FrameworkElement>().HorizontalAlignment();
                    Wh_Log(L"FrameRoot HorizontalAlignment changed to %d",
                           static_cast<int>(alignment));
                    if (!g_inApplyStyle) {
                        ApplyStyle();
                    }
                });
    }
}

void ApplyStyle() {
    g_inApplyStyle = true;

    HWND coreWnd = GetCoreWnd();
    HMONITOR monitor = MonitorFromWindow(coreWnd, MONITOR_DEFAULTTONEAREST);
    bool verticalTaskbar = IsVerticalTaskbarOnMonitor(monitor);

    Wh_Log(L"Applying Start menu style for monitor %p, vertical taskbar: %d",
           monitor, verticalTaskbar);

    auto window = Window::Current();
    FrameworkElement content = window.Content().as<FrameworkElement>();

    winrt::hstring contentClassName = winrt::get_class_name(content);
    Wh_Log(L"Start menu content class name: %s", contentClassName.c_str());

    if (contentClassName == L"Windows.UI.Xaml.Controls.Canvas") {
        ApplyStyleClassicStartMenu(content, verticalTaskbar);
    } else if (contentClassName == L"StartMenu.StartBlendedFlexFrame") {
        ApplyStyleRedesignedStartMenu(content, verticalTaskbar);
    } else {
        Wh_Log(L"Error: Unsupported Start menu content class name");
    }

    g_inApplyStyle = false;
}

void Init() {
    if (g_visibilityChangedToken) {
        return;
    }

    auto window = Window::Current();
    if (!window) {
        return;
    }

    g_visibilityChangedToken = window.VisibilityChanged(
        [](winrt::Windows::Foundation::IInspectable const& sender,
           winrt::Windows::UI::Core::VisibilityChangedEventArgs const& args) {
            Wh_Log(L"Window visibility changed: %d", args.Visible());
            if (args.Visible()) {
                ApplyStyle();
            }
        });

    ApplyStyle();
}

void Uninit() {
    if (!g_visibilityChangedToken) {
        return;
    }

    auto window = Window::Current();
    if (!window) {
        return;
    }

    window.VisibilityChanged(g_visibilityChangedToken);
    g_visibilityChangedToken = {};

    auto startSizingFrameDo = g_startSizingFrameWeakRef.get();
    if (startSizingFrameDo) {
        if (g_canvasTopPropertyChangedToken) {
            startSizingFrameDo.UnregisterPropertyChangedCallback(
                Controls::Canvas::TopProperty(),
                g_canvasTopPropertyChangedToken);
            g_canvasTopPropertyChangedToken = 0;
        }

        if (g_canvasLeftPropertyChangedToken) {
            startSizingFrameDo.UnregisterPropertyChangedCallback(
                Controls::Canvas::LeftProperty(),
                g_canvasLeftPropertyChangedToken);
            g_canvasLeftPropertyChangedToken = 0;
        }
    }

    g_startSizingFrameWeakRef = nullptr;

    auto frameRootDo = g_frameRootWeakRef.get();
    if (frameRootDo) {
        if (g_verticalAlignmentPropertyChangedToken) {
            frameRootDo.UnregisterPropertyChangedCallback(
                FrameworkElement::VerticalAlignmentProperty(),
                g_verticalAlignmentPropertyChangedToken);
            g_verticalAlignmentPropertyChangedToken = 0;
        }

        if (g_horizontalAlignmentPropertyChangedToken) {
            frameRootDo.UnregisterPropertyChangedCallback(
                FrameworkElement::HorizontalAlignmentProperty(),
                g_horizontalAlignmentPropertyChangedToken);
            g_horizontalAlignmentPropertyChangedToken = 0;
        }
    }

    g_frameRootWeakRef = nullptr;

    ApplyStyle();
}

void SettingsChanged() {
    ApplyStyle();
}

using RoGetActivationFactory_t = decltype(&RoGetActivationFactory);
RoGetActivationFactory_t RoGetActivationFactory_Original;
HRESULT WINAPI RoGetActivationFactory_Hook(HSTRING activatableClassId,
                                           REFIID iid,
                                           void** factory) {
    thread_local static bool isInHook;

    if (isInHook) {
        return RoGetActivationFactory_Original(activatableClassId, iid,
                                               factory);
    }

    isInHook = true;

    if (wcscmp(WindowsGetStringRawBuffer(activatableClassId, nullptr),
               L"Windows.UI.Xaml.Hosting.XamlIsland") == 0) {
        try {
            Init();
        } catch (...) {
            HRESULT hr = winrt::to_hresult();
            Wh_Log(L"Error %08X", hr);
        }
    }

    HRESULT ret =
        RoGetActivationFactory_Original(activatableClassId, iid, factory);

    isInHook = false;

    return ret;
}

}  // namespace StartMenuUI

void RestoreMenuPositions() {
    if (g_searchMenuWnd) {
        HMONITOR monitor =
            MonitorFromWindow(g_searchMenuWnd, MONITOR_DEFAULTTONEAREST);

        RECT rect;
        // The saved position is an absolute coordinate, valid only on the
        // monitor where it was recorded.
        if (monitor == g_searchMenuMonitor &&
            GetWindowRect(g_searchMenuWnd, &rect)) {
            int x = rect.left;
            int y = rect.top;
            int cx = rect.right - rect.left;
            int cy = rect.bottom - rect.top;

            int& pos = g_searchMenuVertical ? y : x;
            if (g_searchMenuOriginalPos != pos) {
                pos = g_searchMenuOriginalPos;
                SetWindowPos(g_searchMenuWnd, nullptr, x, y, cx, cy,
                             SWP_NOZORDER | SWP_NOACTIVATE);
            }
        }

        g_searchMenuWnd = nullptr;
        g_searchMenuMonitor = nullptr;
    }
}

void LoadSettingsStartButtonPosition() {
    g_settings_startbuttonposition.otherSystemButtonsOnTheLeft =
        Wh_GetIntSetting(L"otherSystemButtonsOnTheLeft");
    g_settings_startbuttonposition.startMenuOnTheLeft =
        Wh_GetIntSetting(L"MoveFlyoutStartMenu");
    g_settings_startbuttonposition.searchMenuPositionInAllCases =
        Wh_GetIntSetting(L"searchMenuPositionInAllCases");
    g_settings_startbuttonposition.MoveFlyoutNotificationCenter =
        Wh_GetIntSetting(L"MoveFlyoutNotificationCenter");
}

BOOL Wh_ModInitStartButtonPosition() {
    

    LoadSettingsStartButtonPosition();

    g_target = Target::Explorer;

    WCHAR moduleFilePath[MAX_PATH];
    switch (
        GetModuleFileName(nullptr, moduleFilePath, ARRAYSIZE(moduleFilePath))) {
        case 0:
        case ARRAYSIZE(moduleFilePath):
            Wh_Log(L"GetModuleFileName failed");
            return FALSE;

        default:
            if (PCWSTR moduleFileName = wcsrchr(moduleFilePath, L'\\')) {
                moduleFileName++;
                if (_wcsicmp(moduleFileName, L"StartMenuExperienceHost.exe") ==
                    0) {
                    g_target = Target::StartMenuExperienceHost;
                }
            } else {
                Wh_Log(L"GetModuleFileName returned an unsupported path");
                return FALSE;
            }
            break;
    }

    if (g_target == Target::StartMenuExperienceHost) {
        if (!g_settings_startbuttonposition.startMenuOnTheLeft) {
            return FALSE;
        }

        HMODULE winrtModule =
            GetModuleHandle(L"api-ms-win-core-winrt-l1-1-0.dll");
        auto pRoGetActivationFactory =
            (decltype(&RoGetActivationFactory))GetProcAddress(
                winrtModule, "RoGetActivationFactory");
        WindhawkUtils::SetFunctionHook(
            pRoGetActivationFactory, StartMenuUI::RoGetActivationFactory_Hook,
            &StartMenuUI::RoGetActivationFactory_Original);

        return TRUE;
    }

    if (!HookTaskbarDllSymbolsStartButtonPosition()) {
        return FALSE;
    }

    if (!HookTwinuiPcshellSymbols()) {
        // The mod can continue without these hooks.
        Wh_Log(L"HookTwinuiPcshellSymbols failed");
    }

    if (!g_taskbarViewDllLoadedStartButtonPosition) {
        if (HMODULE taskbarViewModule = GetTaskbarViewModuleHandle()) {
            g_taskbarViewDllLoadedStartButtonPosition = true;
            if (!HookTaskbarViewDllSymbolsStartButtonPosition(
                    taskbarViewModule)) {
                return FALSE;
            }
        } else {
            Wh_Log(L"Taskbar view module not loaded yet");

            HMODULE kernelBaseModule = GetModuleHandle(L"kernelbase.dll");
            auto pKernelBaseLoadLibraryExW =
                (decltype(&LoadLibraryExW))GetProcAddress(kernelBaseModule,
                                                          "LoadLibraryExW");
            WindhawkUtils::SetFunctionHook(
                pKernelBaseLoadLibraryExW,
                LoadLibraryExW_Hook_StartButtonPosition,
                &LoadLibraryExW_Original);
        }
    }

    HMODULE dwmapiModule =
        LoadLibraryEx(L"dwmapi.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
    if (dwmapiModule) {
        auto pDwmSetWindowAttribute =
            (decltype(&DwmSetWindowAttribute))GetProcAddress(
                dwmapiModule, "DwmSetWindowAttribute");
        if (pDwmSetWindowAttribute) {
            WindhawkUtils::SetFunctionHook(pDwmSetWindowAttribute,
                                           DwmSetWindowAttribute_Hook,
                                           &DwmSetWindowAttribute_Original);
        }
    }

    return TRUE;
}

void Wh_ModAfterInitStartButtonPosition() {
    

    if (g_target == Target::Explorer) {
        if (!g_taskbarViewDllLoadedStartButtonPosition) {
            if (HMODULE taskbarViewModule = GetTaskbarViewModuleHandle()) {
                if (!g_taskbarViewDllLoadedStartButtonPosition.exchange(true)) {
                    Wh_Log(L"Got Taskbar.View.dll");

                    if (HookTaskbarViewDllSymbolsStartButtonPosition(taskbarViewModule)) {
                        Wh_ApplyHookOperations();
                    }
                }
            } else {
                // Explorer was just started: Taskbar.View.dll loads after this point.
                // The LoadLibraryExW hook is not reliable here - another mod hooks the
                // same function - so poll for the module as well.
                JoinTaskbarViewRetryThread();
                g_taskbarViewRetryStop = false;
                HANDLE stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
                g_taskbarViewRetryStopEvent.store(stopEvent,
                                                  std::memory_order_release);
                g_taskbarViewRetryThread = std::thread([stopEvent] {
                    for (int attempt = 0; attempt < 60; ++attempt) {
                        if (g_taskbarViewDllLoadedStartButtonPosition.load() ||
                            g_unloading.load() || g_taskbarViewRetryStop.load()) {
                            return;
                        }
                        if (stopEvent) {
                            WaitForSingleObject(stopEvent, 250);
                        } else {
                            std::this_thread::sleep_for(
                                std::chrono::milliseconds(50));
                        }
                        if (g_taskbarViewRetryStop.load() || g_unloading.load()) return;
                        HMODULE module = GetTaskbarViewModuleHandle();
                        if (!module) continue;
                        if (g_taskbarViewRetryStop.load() || g_unloading.load() ||
                            g_taskbarViewDllLoadedStartButtonPosition.load()) {
                            return;
                        }
                        if (!g_taskbarViewDllLoadedTBIconSize.exchange(true)) {
                            Wh_Log(L"Got Taskbar.View.dll (retry unified)");
                            bool hookSystemTraySymbolsInline =
                                !g_systemTrayModuleHooked &&
                                GetSystemTrayModuleHandle() == module &&
                                !g_systemTrayModuleHooked.exchange(true);
                            if (HookTaskbarViewDllSymbols(
                                    module, hookSystemTraySymbolsInline) &&
                                !g_taskbarViewRetryStop.load() &&
                                !g_unloading.load()) {
                                Wh_ApplyHookOperations();
                            }
                            return;
                        }
                        if (g_taskbarViewDllLoadedStartButtonPosition.exchange(true)) return;
                        if (g_taskbarViewRetryStop.load() || g_unloading.load()) return;
                        Wh_Log(L"Got Taskbar.View.dll (retry)");
                        if (g_taskbarViewRetryStop.load() || g_unloading.load()) return;
                        if (HookTaskbarViewDllSymbolsStartButtonPosition(module) &&
                            !g_taskbarViewRetryStop.load() && !g_unloading.load()) {
                            Wh_ApplyHookOperations();
                        }
                        return;
                    }
                });
            }
        }

        HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd();
        if (hTaskbarWnd) {
            ApplySettingsStartButtonPosition(hTaskbarWnd);
        }
    } else if (g_target == Target::StartMenuExperienceHost) {
        HWND hCoreWnd = StartMenuUI::GetCoreWnd();
        if (hCoreWnd) {
            Wh_Log(L"Initializing - Found core window");
            RunFromWindowThread(
                hCoreWnd, [](PVOID) { StartMenuUI::Init(); }, nullptr);
        }
    }
}

void Wh_ModBeforeUninitStartButtonPosition() {
    

    g_unloading = true;
    JoinTaskbarViewRetryThread();

    if (g_target == Target::Explorer) {
        if (g_anyStartBtnCallbackScheduled.load()) {
            HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd();
            if (hTaskbarWnd) {
                ApplySettingsStartButtonPosition(hTaskbarWnd);
            }
        }
    } else if (g_target == Target::StartMenuExperienceHost) {
        HWND hCoreWnd = StartMenuUI::GetCoreWnd();
        if (hCoreWnd) {
            Wh_Log(L"Uninitializing - Found core window");
            RunFromWindowThread(
                hCoreWnd, [](PVOID) { StartMenuUI::Uninit(); }, nullptr);
        }
    }
}

void Wh_ModUninitStartButtonPosition() {
    JoinTaskbarViewRetryThread();
    if (g_target == Target::Explorer) {
        RestoreMenuPositions();
    }
}
BOOL Wh_ModSettingsChangedStartButtonPosition() {
    if (g_target == Target::Explorer) {
        RestoreMenuPositions();
    }

    LoadSettingsStartButtonPosition();

    if (g_target == Target::Explorer) {
        HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd();
        if (hTaskbarWnd) {
            ApplySettingsStartButtonPosition(hTaskbarWnd);
        }
    } else if (g_target == Target::StartMenuExperienceHost) {
        if (!g_settings_startbuttonposition.startMenuOnTheLeft) {
            return FALSE;
        }

        HWND hCoreWnd = StartMenuUI::GetCoreWnd();
        if (hCoreWnd) {
            Wh_Log(L"Applying settings - Found core window");
            RunFromWindowThread(
                hCoreWnd, [](PVOID) { StartMenuUI::SettingsChanged(); },
                nullptr);
        }
    }

    return TRUE;
}
//------- end: dependencies/modified-dependencies/b_taskbar-start-button-position.wh.cpp -------
//------- source: mod-parts/ascii-art-and-imports.cpp | upstream: no (hand-written in this repository) -------
/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////
////  ____    __    ____  __  .__   __.  _______    ______     ______  __  ___   ////
////  \   \  /  \  /   / |  | |  \ |  | |       \  /  __  \   /      ||  |/  /   ////
////   \   \/    \/   /  |  | |   \|  | |  .--.  ||  |  |  | |  ,----'|  '  /    ////
////    \            /   |  | |  . `  | |  |  |  ||  |  |  | |  |     |    <     ////
////     \    /\    /    |  | |  |\   | |  '--'  ||  `--'  | |  `----.|  .  \    ////
////      \__/  \__/     |__| |__| \__| |_______/  \______/   \______||__|\__\   ////
////                                                                             ////
/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////
#include <algorithm>
#include <atomic>
#include <chrono>
#include <cmath>
#include <commctrl.h>
#include <dwmapi.h>
#include <functional>
#include <limits>
#include <memory>
#include <psapi.h>
#include <regex>
#include <roapi.h>
#include <sddl.h>
#include <sstream>
#include <string>
#include <string_view>
#include <thread>
#include <uiautomationclient.h>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>
#include <windows.h>
#include <windhawk_api.h>
#include <windhawk_utils.h>
#include <winstring.h>
#undef GetCurrentTime
#include <winrt/Windows.Foundation.Collections.h>
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.System.h>
#include <winrt/Windows.UI.Composition.h>
#include <winrt/Windows.UI.Core.h>
#include <winrt/Windows.UI.Text.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Data.h>
#include <winrt/Windows.UI.Xaml.Hosting.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Markup.h>
#include <winrt/Windows.UI.Xaml.Media.Animation.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.Shapes.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/base.h>
using namespace winrt::Windows::UI::Xaml;
//------- end: mod-parts/ascii-art-and-imports.cpp -------
//------- source: utils/log.hpp | upstream: no (hand-written in this repository) -------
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
//------- end: utils/log.hpp -------
//------- source: utils/redirect.hpp | upstream: no (hand-written in this repository) -------
// utils/redirect.hpp - route Wh_Log through the asynchronous logger.
//
// The guard is the stock macro's own guard, copied verbatim: the same InternalWh_IsLogEnabled check
// on the same module pointer. That keeps one control point - the mod's log flag - so turning logging
// off means log() is never called at all: no worker thread, no queue, no formatting. No separate
// compile-time switch, nothing else to keep in sync.
//
// The macro is undefined first because windhawk_api.h already defines it.
#undef Wh_Log
#define Wh_Log(...)                                     \
    do {                                                \
        if (::utils::logging_enabled()) {               \
            ::utils::log(__VA_ARGS__);                  \
        }                                               \
    } while (0)
//------- end: utils/redirect.hpp -------
//------- source: mod-parts/utils-style-xml.cpp | upstream: no (hand-written in this repository) -------
// Cached XAML setter reflection: Markup::XamlReader::Load is ~1.5 ms per call, so parsed
// (DependencyProperty, Value) pairs and DependencyProperty lookups are cached on the UI thread
// and released on unload via ClearXamlStyleCache().
struct CachedXamlSetter {
  DependencyProperty property{nullptr};
  winrt::Windows::Foundation::IInspectable value{nullptr};
};

static std::unordered_map<std::wstring, CachedXamlSetter> g_xamlSetterCache;
static std::unordered_map<std::wstring, DependencyProperty> g_xamlDpCache;

void ClearXamlStyleCache() {
  g_xamlSetterCache.clear();
  g_xamlDpCache.clear();
}

std::wstring EscapeXmlAttribute(std::wstring_view data) {
  std::wstring buffer;
  buffer.reserve(data.size());
  for (wchar_t c : data) {
    switch (c) {
      case L'&': buffer.append(L"&amp;"); break;
      case L'\"': buffer.append(L"&quot;"); break;
      case L'<': buffer.append(L"&lt;"); break;
      case L'>': buffer.append(L"&gt;"); break;
      default: buffer.push_back(c); break;
    }
  }
  return buffer;
}

Style GetStyleFromXamlSetters(std::wstring_view type, std::wstring_view xamlStyleSetters,
                              std::wstring& outXaml) {
  std::wstring xaml =
      LR"(<ResourceDictionary
    xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation"
    xmlns:x="http://schemas.microsoft.com/winfx/2006/xaml"
    xmlns:d="http://schemas.microsoft.com/expression/blend/2008"
    xmlns:mc="http://schemas.openxmlformats.org/markup-compatibility/2006"
    xmlns:muxc="using:Microsoft.UI.Xaml.Controls")";
  if (auto pos = type.rfind(L'.'); pos != std::wstring_view::npos) {
    xaml += L"\n    xmlns:windhawkstyler=\"using:";
    xaml += EscapeXmlAttribute(type.substr(0, pos));
    xaml += L"\">\n    <Style TargetType=\"windhawkstyler:";
    xaml += EscapeXmlAttribute(type.substr(pos + 1));
    xaml += L"\">\n";
  } else {
    xaml += L">\n    <Style TargetType=\"";
    xaml += EscapeXmlAttribute(type);
    xaml += L"\">\n";
  }
  xaml += xamlStyleSetters;
  xaml += L"    </Style>\n</ResourceDictionary>";
  outXaml = xaml;
  auto resourceDictionary = Markup::XamlReader::Load(xaml).as<ResourceDictionary>();
  auto [styleKey, styleInspectable] = resourceDictionary.First().Current();
  return styleInspectable.as<Style>();
}

void SetElementPropertyFromString(FrameworkElement obj, const std::wstring& type,
                                  const std::wstring& propertyName,
                                  const std::wstring& propertyValue, bool isXamlValue) {
  if (!obj) return;
  std::wstring cacheKey;
  cacheKey.reserve(type.size() + propertyName.size() + propertyValue.size() + 4);
  cacheKey += type;
  cacheKey.push_back(L'|');
  cacheKey += propertyName;
  cacheKey.push_back(L'|');
  cacheKey.push_back(isXamlValue ? L'X' : L'S');
  cacheKey.push_back(L'|');
  cacheKey += propertyValue;

  if (auto it = g_xamlSetterCache.find(cacheKey); it != g_xamlSetterCache.end()) {
    try {
      if (it->second.property) {
        obj.SetValue(it->second.property, it->second.value);
      }
    } catch (...) {
    }
    return;
  }

  std::wstring outXamlResult;
  try {
    std::wstring xamlSetter = L"<Setter Property=\"";
    xamlSetter += EscapeXmlAttribute(propertyName);
    xamlSetter += L"\"";
    if (isXamlValue) {
      xamlSetter += L">\n    <Setter.Value>\n";
      xamlSetter += propertyValue;
      xamlSetter += L"\n    </Setter.Value>\n</Setter>";
    } else {
      xamlSetter += L" Value=\"";
      xamlSetter += EscapeXmlAttribute(propertyValue);
      xamlSetter += L"\"/>";
    }
    auto style = GetStyleFromXamlSetters(type, xamlSetter, outXamlResult);
    if (style.Setters().Size() > 0) {
      auto setter = style.Setters().GetAt(0).as<Setter>();
      auto prop = setter.Property();
      auto val = setter.Value();
      // Cache non-brush / brush values alike; brushes in WinRT XAML are shareable across elements.
      g_xamlSetterCache.emplace(std::move(cacheKey), CachedXamlSetter{prop, val});
      g_xamlDpCache.try_emplace(type + L"|" + propertyName, prop);
      obj.SetValue(prop, val);
    }
  } catch (const winrt::hresult_error& ex) {
    Wh_Log(L"Error %08X: %s. Xaml: %s", ex.code(), ex.message().c_str(), outXamlResult.c_str());
  } catch (...) {
    Wh_Log(L"Error setting property %s.%s", type.c_str(), propertyName.c_str());
  }
}

void SetElementPropertyFromString(FrameworkElement obj, const std::wstring& type,
                                  const std::wstring& propertyName,
                                  const std::wstring& propertyValue) {
  SetElementPropertyFromString(obj, type, propertyName, propertyValue, false);
}

bool ClearElementPropertyFromString(FrameworkElement obj, const std::wstring& type,
                                    const std::wstring& propertyName, bool isXamlValue) {
  if (!obj) return false;
  const std::wstring dpKey = type + L"|" + propertyName;
  if (auto it = g_xamlDpCache.find(dpKey); it != g_xamlDpCache.end() && it->second) {
    try {
      obj.ClearValue(it->second);
      return true;
    } catch (...) {
      return false;
    }
  }
  std::wstring outXamlResult;
  try {
    std::wstring xamlSetter = L"<Setter Property=\"";
    xamlSetter += EscapeXmlAttribute(propertyName);
    xamlSetter += L"\"";
    xamlSetter += isXamlValue
                      ? L"><Setter.Value><SolidColorBrush Color=\"#00000000\"/></Setter.Value></Setter>"
                      : L" Value=\"0\"/>";
    auto style = GetStyleFromXamlSetters(type, xamlSetter, outXamlResult);
    if (style.Setters().Size() < 1) return false;
    auto property = style.Setters().GetAt(0).as<Setter>().Property();
    g_xamlDpCache.try_emplace(dpKey, property);
    obj.ClearValue(property);
    return true;
  } catch (...) {
    return false;
  }
}
//------- end: mod-parts/utils-style-xml.cpp -------
//------- source: mod-parts/utils-string.cpp | upstream: no (hand-written in this repository) -------
std::vector<std::wstring> SplitAndTrim(const std::optional<std::wstring>& input) {
  std::vector<std::wstring> result;
  if (!input.has_value() || input->empty()) return result;
  std::wstringstream ss(*input);
  std::wstring item;
  while (std::getline(ss, item, L';')) {
    const size_t start = item.find_first_not_of(L" \t");
    if (start == std::wstring::npos) continue;
    const size_t end = item.find_last_not_of(L" \t");
    result.push_back(item.substr(start, end - start + 1));
  }
  return result;
}

std::vector<std::wregex> CompileRegexPatterns(std::vector<std::wstring> const& patterns) {
  std::vector<std::wregex> compiled;
  compiled.reserve(patterns.size());
  for (auto const& pat : patterns) {
    if (pat.empty()) continue;
    try {
      compiled.emplace_back(pat, std::regex_constants::icase | std::regex_constants::optimize);
    } catch (const std::regex_error&) {
    }
  }
  return compiled;
}

bool RegexMatchAny(std::wstring const& haystack, std::vector<std::wregex> const& compiled) {
  if (haystack.empty() || compiled.empty()) return false;
  for (auto const& re : compiled) {
    if (std::regex_search(haystack, re)) return true;
  }
  return false;
}
//------- end: mod-parts/utils-string.cpp -------
//------- source: mod-parts/utils-debouncer.cpp | upstream: no (hand-written in this repository) -------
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
//------- end: mod-parts/utils-debouncer.cpp -------
//------- source: mod-parts/utils-apply-style-helpers.cpp | upstream: no (hand-written in this repository) -------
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
//------- end: mod-parts/utils-apply-style-helpers.cpp -------
//------- source: mod-parts/win-dock-mod.cpp | upstream: no (hand-written in this repository) -------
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
  return WindhawkUtils::SetFunctionHook(pFn, DwmSetWindowAttribute_Hook,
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
      WindhawkUtils::SetFunctionHook(pSwp, SetWindowPos_Hook, &SetWindowPos_Original);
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
//------- end: mod-parts/win-dock-mod.cpp -------