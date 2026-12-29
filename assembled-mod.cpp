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

// Card 48: the one state machine for the dock's horizontal animation.
//
// There is exactly one clock: the pill's geometry animation (the numbers in `rigFrom*` / `rigTo*` /
// `rigStartMs` / `rigDurMs`, evaluated by DriveRigFrame in win-dock-mod.cpp). The pill, the widget
// panel, the RootGrid and the tray grid are all written absolutely once per displayed frame from
// that clock by the CompositionTarget::Rendering callback - the single writer. There are no
// per-carrier keyframe animations and no legacy pill timeline left in this struct.
//
// `rigFrom*` is what was on screen when the current segment started, `rigTo*` is that segment's
// model endpoint. While a segment runs, a newer model is only remembered in `rigPend*`; it starts
// its own segment after the current one finishes (merge: a running segment is never restarted).
struct TaskbarState {
  std::chrono::steady_clock::time_point lastApplyStyleTime{};
  struct Data {
    int childrenCount;
    int rightMostEdge;
    unsigned int childrenWidth;
  } lastTaskbarData{};
  unsigned int lastChildrenWidthTaskbar{0};
  unsigned int lastTrayFrameWidth{0};
  float lastTargetWidth{0};
  float initOffsetX{-1};
  bool wasOverflowing{false};
  float lastStartButtonXCalculated=0.0f;
  double widgetDefaultStart{0.0};
  double widgetDefaultStartKey{-1.0};
  float lastStartButtonXActual=0.0f;
  float lastRootWidth{0.0f};
  float lastTargetTaskFrameOffsetX{0.0f};
  float lastLeftMostEdgeTray{0};
  int lastRightMostEdgeTray{0};
  // A dock width far from the one in effect must hold for a moment before it is applied (the shell
  // briefly arranges the cluster across most of the taskbar while it rebuilds).
  double pendingDockWidth{0.0};
  std::chrono::steady_clock::time_point pendingDockSince{};
  int lastAppliedWidgetLeftmost{-1};
  // The tray's host Translation (cancels the repeater's composition offset for pointer input).
  winrt::weak_ref<FrameworkElement> translatedTrayHost;
  float nativeTrayTranslationX{0};
  float nativeTrayTranslationY{0};
  float nativeTrayTranslationZ{0};
  bool trayNativeCaptured{false};
  bool trayNativeStable{false};
  float appliedTrayTranslationX{0};
  // The inset the tray's paint surface omits relative to its layout (positive dip), carried on the
  // grid's RenderTransform Y.
  float trayPaintedInset{0};
  float appliedTrayRenderShiftX{0};
  bool hasTrayRenderShift{false};
  double lastMeasuredClusterWidth{0.0};
  // Absolute (root space) model target of the widget, exported from ComputeDockLayout.
  double widgetTargetAbs{0.0};
  // R27 vertical carrier targets measured on the last ApplyStyle. LayoutUpdated / startup Rendering
  // ticks re-assert only these Y values when the shell's first layout pushed a carrier off target.
  bool vAlignValid{false};
  double vAlignTargetRepeaterY{0.0};
  double vAlignTargetWidgetY{0.0};
  double vAlignTargetTrayGridY{0.0};
  double vAlignTargetTrayHostY{0.0};

  // ---- the single clock (rig) -------------------------------------------------------------------
  bool rigActive{false};      // a segment is on the Rendering clock right now
  int rigSegId{0};            // monotonic segment id for the per-frame `rig:` trace
  int64_t rigStartMs{0};
  // Set when a segment is armed at apply time; the first rendered frame stamps rigStartMs so the
  // 250 ms travel always starts on a displayed frame (rawP = 0) instead of at the apply timestamp.
  bool rigStartPending{false};
  int64_t rigDurMs{0};
  // Start values (what was on screen when the segment began) and endpoint values (this segment's
  // model), all interpolated on the same cubic-bezier(0.16,1,0.30,1) by DriveRigFrame.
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
  // Newest model that arrived while a segment runs (merge: applied after the segment lands).
  bool rigPending{false};
  double rigPendLeft{0.0}, rigPendWidth{0.0}, rigPendPadding{0.0}, rigPendWidgetWidth{0.0};
  double rigPendWidgetGap{0.0}, rigPendClusterWidth{0.0}, rigPendClusterGap{0.0}, rigPendTrayWidth{0.0};
  bool rigPendWidgetLeftmost{false};
  bool rigPendWidgetPresent{false};
  // Hover guard counters: applies that hit a running segment (hold, never restart) and applies that
  // were inside the dead zone (<1 dip) and wrote nothing.
  int rigHoldApplies{0};
  int rigSkipApplies{0};
  // Last RenderingTime timestamp passed to DriveRigFrame for the active segment, so a synchronous
  // LayoutUpdated pass in the same frame evaluates the clock at the exact same instant.
  int64_t rigLastRenderMs{0};
  // Elements the rig writes. Captured before the first segment is armed.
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
  // Cluster membership for the per-child takeover (card 69), captured on every apply so the takeover
  // drives the same children the width measurement counted (IsClusterContentChild): the widget
  // button, the tray frame (its repeater host is excluded by containment) and the start button when
  // the shell gave it a section of its own.
  winrt::weak_ref<FrameworkElement> clusterWidgetButton;
  winrt::weak_ref<FrameworkElement> clusterTrayFrame;
  winrt::weak_ref<FrameworkElement> clusterExcludeButton;
  struct ClusterChildTrack {
    double lastActualX{0.0};
    bool clipped{false};
    winrt::Windows::UI::Composition::CompositionClip savedClip{nullptr};
  };
  std::unordered_map<void*, ClusterChildTrack> clusterChildTracks;
  float repeaterNativeX{0.0f};
  bool repeaterNativeCaptured{false};
  // The fill's compositor objects are reused for the whole session (see win-dock-mod.cpp).
  winrt::Windows::UI::Composition::CompositionRoundedRectangleGeometry pillGeometry{nullptr};
  winrt::Windows::UI::Composition::CompositionRoundedRectangleGeometry pillBorderGeometry{nullptr};
  winrt::Windows::UI::Composition::ShapeVisual pillShapeVisual{nullptr};
  float pillCornerRadius{-1.0f};
  float pillBorderThickness{-1.0f};
  // Taskbar hit-test window region matching the drawn pill (cleared on full-width/overflow/unload).
  HWND hitRgnHwnd{nullptr};
  bool hitRgnApplied{false};
  RECT hitRgnRect{};
  int hitRgnDiam{0};
  double pillLocalTopDip{0.0};
  // Layout trace diagnostic (only while %TEMP%\windock-layout-trace exists).
  double traceClusterTailLayoutRight{0.0};
  double traceClusterTailPaintRight{0.0};
  double traceMeasuredClusterWidth{0.0};
  double traceModelDockWidth{0.0};
  double traceChevronLeft{0.0};
  double tracePillLeft{0.0};
  double tracePillRight{0.0};
  winrt::weak_ref<FrameworkElement> traceWidget;
  double traceWidgetTargetX{0.0};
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
  ApplySettingsFromTaskbarThreadIfRequired();
  return TrayUI_WndProc_Original(pThis, hWnd, Msg, wParam, lParam, flag);
}
using CSecondaryTray_v_WndProc_t = LRESULT(WINAPI*)(void* pThis, HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam);
CSecondaryTray_v_WndProc_t CSecondaryTray_v_WndProc_Original;
LRESULT WINAPI CSecondaryTray_v_WndProc_Hook(void* pThis, HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam) {
  ApplySettingsFromTaskbarThreadIfRequired();
  return CSecondaryTray_v_WndProc_Original(pThis, hWnd, Msg, wParam, lParam);
}
using CTaskBand__ProcessWindowDestroyed_t = void(WINAPI*)(void* pThis, void* pHwnd);
CTaskBand__ProcessWindowDestroyed_t CTaskBand__ProcessWindowDestroyed_Original;
void WINAPI CTaskBand__ProcessWindowDestroyed_Hook(void* pThis, void* pHwnd) {
  Wh_Log(L"CTaskBand::CTaskBand__ProcessWindowDestroyed_Hook Hook");
  CTaskBand__ProcessWindowDestroyed_Original(pThis, pHwnd);
  ApplySettingsFromTaskbarThreadIfRequired();
}
using CTaskBand__InsertItem_t = long(WINAPI*)(void* pThis, void* pHwnd, void** ppTaskItem, void* pHwnd1, void* pHwnd2);
CTaskBand__InsertItem_t CTaskBand__InsertItem_Original;
long WINAPI CTaskBand__InsertItem_Hook(void* pThis, void* pHwnd, void** ppTaskItem, void* pHwnd1, void* pHwnd2) {
  Wh_Log(L"CTaskBand::_InsertItem Hook");
  auto original_call = CTaskBand__InsertItem_Original(pThis, pHwnd, ppTaskItem, pHwnd1, pHwnd2);
  ApplySettingsFromTaskbarThreadIfRequired();
  return original_call;
}
using CTaskBand__UpdateAllIcons_t = void(WINAPI*)(void* pThis);
CTaskBand__UpdateAllIcons_t CTaskBand__UpdateAllIcons_Original;
void WINAPI CTaskBand__UpdateAllIcons_Hook(void* pThis) {
  Wh_Log(L"CTaskBand::_UpdateAllIcons Hook");
  CTaskBand__UpdateAllIcons_Original(pThis);
  ApplySettingsFromTaskbarThreadIfRequired();
}
using CTaskBand__TaskOrderChanged_t = void(WINAPI*)(void* pThis, void* pTaskGroup, int param);
CTaskBand__TaskOrderChanged_t CTaskBand__TaskOrderChanged_Original;
void WINAPI CTaskBand__TaskOrderChanged_Hook(void* pThis, void* pTaskGroup, int param) {
  Wh_Log(L"CTaskBand::TaskOrderChanged Hook");
  CTaskBand__TaskOrderChanged_Original(pThis, pTaskGroup, param);
  ApplySettingsFromTaskbarThreadIfRequired();
}
using CImpWndProc__WndProc_t = __int64(WINAPI*)(void* pThis, void* pHwnd, unsigned int msg, unsigned __int64 wParam, __int64 lParam);
CImpWndProc__WndProc_t CImpWndProc__WndProc_Original;
__int64 WINAPI CImpWndProc__WndProc_Hook(void* pThis, void* pHwnd, unsigned int msg, unsigned __int64 wParam, __int64 lParam) {
  ApplySettingsFromTaskbarThreadIfRequired();
  return CImpWndProc__WndProc_Original(pThis, pHwnd, msg, wParam, lParam);
}
using CTaskBand__WndProc_t = __int64(WINAPI*)(void* pThis, void* pHwnd, unsigned int msg, unsigned __int64 wParam, __int64 lParam);
CTaskBand__WndProc_t CTaskBand__WndProc_Original;
__int64 WINAPI CTaskBand__WndProc_Hook(void* pThis, void* pHwnd, unsigned int msg, unsigned __int64 wParam, __int64 lParam) {
  ApplySettingsFromTaskbarThreadIfRequired();
  return CTaskBand__WndProc_Original(pThis, pHwnd, msg, wParam, lParam);
}
using CTaskListWnd__WndProc_t = __int64(WINAPI*)(void* pThis, void* pHwnd, unsigned int msg, unsigned __int64 wParam, __int64 lParam);
CTaskListWnd__WndProc_t CTaskListWnd__WndProc_Original;
__int64 WINAPI CTaskListWnd__WndProc_Hook(void* pThis, void* pHwnd, unsigned int msg, unsigned __int64 wParam, __int64 lParam) {
  ApplySettingsFromTaskbarThreadIfRequired();
  return CTaskListWnd__WndProc_Original(pThis, pHwnd, msg, wParam, lParam);
}
using CSecondaryTaskBand__WndProc_t = __int64(WINAPI*)(void* pThis, void* pHwnd, unsigned int msg, unsigned __int64 wParam, __int64 lParam);
CSecondaryTaskBand__WndProc_t CSecondaryTaskBand__WndProc_Original;
__int64 WINAPI CSecondaryTaskBand__WndProc_Hook(void* pThis, void* pHwnd, unsigned int msg, unsigned __int64 wParam, __int64 lParam) {
  ApplySettingsFromTaskbarThreadIfRequired();
  return CSecondaryTaskBand__WndProc_Original(pThis, pHwnd, msg, wParam, lParam);
}
using CTraySearchControl__WndProc_t = __int64(WINAPI*)(void* pThis, void* pHwnd, unsigned int msg, unsigned __int64 wParam, __int64 lParam);
CTraySearchControl__WndProc_t CTraySearchControl__WndProc_Original;
__int64 WINAPI CTraySearchControl__WndProc_Hook(void* pThis, void* pHwnd, unsigned int msg, unsigned __int64 wParam, __int64 lParam) {
  ApplySettingsFromTaskbarThreadIfRequired();
  return CTraySearchControl__WndProc_Original(pThis, pHwnd, msg, wParam, lParam);
}
interface ITaskGroup;
interface ITaskItem;
using CTaskBand__UpdateItemIcon_WithArgs_t = void(WINAPI*)(void* pThis, ITaskGroup* param1, ITaskItem* param2);
CTaskBand__UpdateItemIcon_WithArgs_t CTaskBand__UpdateItemIcon_WithArgs_Original;
void WINAPI CTaskBand__UpdateItemIcon_WithArgs_Hook(void* pThis, ITaskGroup* param1, ITaskItem* param2) {
  Wh_Log(L"Method called: CTaskBand__UpdateItemIcon");
  CTaskBand__UpdateItemIcon_WithArgs_Original(pThis, param1, param2);
  ApplySettingsFromTaskbarThreadIfRequired();
}
using CTaskBand_RemoveIcon_WithArgs_t = void(WINAPI*)(void* pThis, ITaskItem* param1);
CTaskBand_RemoveIcon_WithArgs_t CTaskBand_RemoveIcon_WithArgs_Original;
void WINAPI CTaskBand_RemoveIcon_WithArgs_Hook(void* pThis, ITaskItem* param1) {
  Wh_Log(L"Method called: CTaskBand_RemoveIcon");
  CTaskBand_RemoveIcon_WithArgs_Original(pThis, param1);
  ApplySettingsFromTaskbarThreadIfRequired();
}

using ITaskbarSettings_get_Alignment_t = HRESULT(WINAPI*)(void* pThis, int* alignment);
ITaskbarSettings_get_Alignment_t ITaskbarSettings_get_Alignment_Original;
HRESULT WINAPI ITaskbarSettings_get_Alignment_Hook(void* pThis, int* alignment) {
  HRESULT ret = ITaskbarSettings_get_Alignment_Original(pThis, alignment);
  Wh_Log(L"Method called: ITaskbarSettings_get_Alignment_Hook alignment: %d", *alignment);

  if (SUCCEEDED(ret)) {
    *alignment = 1;
  }

  return ret;
}
#include <windowsx.h>
using CTaskListWnd_ComputeJumpViewPosition_t = HRESULT(WINAPI*)(void* pThis, void* taskBtnGroup, int param2, winrt::Windows::Foundation::Point* point, HorizontalAlignment* horizontalAlignment, VerticalAlignment* verticalAlignment);
CTaskListWnd_ComputeJumpViewPosition_t CTaskListWnd_ComputeJumpViewPosition_Original;
HRESULT WINAPI CTaskListWnd_ComputeJumpViewPosition_Hook(void* pThis, void* taskBtnGroup, int param2, winrt::Windows::Foundation::Point* point, HorizontalAlignment* horizontalAlignment, VerticalAlignment* verticalAlignment) {
  HRESULT ret = CTaskListWnd_ComputeJumpViewPosition_Original(pThis, taskBtnGroup, param2, point, horizontalAlignment, verticalAlignment);
  DWORD messagePos = GetMessagePos();
  POINT pt{
      GET_X_LPARAM(messagePos),
      GET_Y_LPARAM(messagePos),
  };
  point->X = pt.x;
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
#include <dwmapi.h>
#include <chrono>
#include <string>
#include <regex>
#include <sstream>
#include <algorithm>
#include <unordered_map>
#include <limits>
#include <utility>
#include <windhawk_api.h>
#include <windhawk_utils.h>
#include <functional>
#include <unordered_set>
#undef GetCurrentTime
#include <winrt/Windows.Foundation.h>
#include <winrt/Windows.Foundation.Collections.h>
#include <coroutine>
#include <semaphore>
#include <memory>
#include <sddl.h>
#include <uiautomationclient.h>
#include <winrt/Windows.System.h>
#include <winrt/Windows.UI.Composition.h>
#include <winrt/Windows.UI.Core.h>
#include <winrt/Windows.UI.Text.h>
#include <winrt/Windows.UI.Xaml.Automation.h>
#include <winrt/Windows.UI.Xaml.Controls.h>
#include <winrt/Windows.UI.Xaml.Data.h>
#include <winrt/Windows.UI.Xaml.Hosting.h>
#include <winrt/Windows.UI.Xaml.Markup.h>
#include <winrt/Windows.UI.Xaml.Media.Animation.h>
#include <winrt/Windows.UI.Xaml.Input.h>
#include <winrt/Windows.UI.Xaml.Media.h>
#include <winrt/Windows.UI.Xaml.h>
#include <winrt/base.h>
#include <commctrl.h>
#include <roapi.h>
#include <winstring.h>
#include <string_view>
#include <vector>
#include <atomic>
#include <deque>
#include <mutex>
#include <condition_variable>
#include <winrt/Windows.Graphics.Imaging.h>
#include <winrt/Windows.Storage.Streams.h>
#include <winrt/Windows.Storage.h>
#include <winrt/Windows.UI.Xaml.Media.Imaging.h>
#include <winrt/Windows.Storage.Search.h>
#include <chrono>
#include <thread>
#include <windows.h>
#include <psapi.h>
#include <winrt/Windows.UI.Xaml.Shapes.h>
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
std::wstring EscapeXmlAttribute(std::wstring_view data) {
  std::wstring buffer;
  buffer.reserve(data.size());
  for (wchar_t c : data) buffer.append((c == L'&') ? L"&amp;" : (c == L'\"') ? L"&quot;" : (c == L'<') ? L"&lt;" : (c == L'>') ? L"&gt;" : std::wstring(1, c));
  return buffer;
}
Style GetStyleFromXamlSetters(const std::wstring_view type, const std::wstring_view xamlStyleSetters, std::wstring& outXaml) {
  std::wstring xaml =
      LR"(<ResourceDictionary
    xmlns="http://schemas.microsoft.com/winfx/2006/xaml/presentation"
    xmlns:x="http://schemas.microsoft.com/winfx/2006/xaml"
    xmlns:d="http://schemas.microsoft.com/expression/blend/2008"
    xmlns:mc="http://schemas.openxmlformats.org/markup-compatibility/2006"
    xmlns:muxc="using:Microsoft.UI.Xaml.Controls")";
  if (auto pos = type.rfind('.'); pos != type.npos) {
    auto typeNamespace = std::wstring_view(type).substr(0, pos);
    auto typeName = std::wstring_view(type).substr(pos + 1);
    xaml += L"\n    xmlns:windhawkstyler=\"using:";
    xaml += EscapeXmlAttribute(typeNamespace);
    xaml += L"\">\n    <Style TargetType=\"windhawkstyler:";
    xaml += EscapeXmlAttribute(typeName);
    xaml += L"\">\n";
  } else {
    xaml += L">\n    <Style TargetType=\"";
    xaml += EscapeXmlAttribute(type);
    xaml += L"\">\n";
  }
  xaml += xamlStyleSetters;
  xaml +=
      L"    </Style>\n"
      L"</ResourceDictionary>";
  outXaml = xaml;
  auto resourceDictionary = Markup::XamlReader::Load(xaml).as<ResourceDictionary>();
  auto [styleKey, styleInspectable] = resourceDictionary.First().Current();
  return styleInspectable.as<Style>();
}
void SetElementPropertyFromString(FrameworkElement obj, const std::wstring& type, const std::wstring& propertyName, const std::wstring& propertyValue, bool isXamlValue) {
  if(!obj) return;
  std::wstring outXamlResult;
  try {
    std::wstring xamlSetter = L"<Setter Property=\"";
    xamlSetter += EscapeXmlAttribute(propertyName);
    xamlSetter += L"\"";
    if (isXamlValue) {
      xamlSetter +=
          L">\n"
          L"    <Setter.Value>\n";
      xamlSetter += propertyValue;
      xamlSetter += L"\n    </Setter.Value>\n";
      xamlSetter += L"</Setter>";
    } else {
      xamlSetter += L" Value=\"";
      xamlSetter += EscapeXmlAttribute(propertyValue);
      xamlSetter += L"\"/>";
    }
    auto style = GetStyleFromXamlSetters(type, xamlSetter, outXamlResult);
    for (uint32_t i = 0; i < style.Setters().Size(); ++i) {
      auto setter = style.Setters().GetAt(i).as<Setter>();
      obj.SetValue(setter.Property(), setter.Value());
    }
  } catch (const std::exception& ex) {
    if (!outXamlResult.empty()) {
      Wh_Log(L"Error: %S. Xaml Result: %s", ex.what(), outXamlResult.c_str());
    } else {
      Wh_Log(L"Error: %S", ex.what());
    }
  } catch (const winrt::hresult_error& ex) {
    if (!outXamlResult.empty()) {
      Wh_Log(L"Error %08X: %s. Xaml Result: %s", ex.code(), ex.message().c_str(), outXamlResult.c_str());
    } else {
      Wh_Log(L"Error %08X: %s", ex.code(), ex.message().c_str());
    }
  } catch (...) {
    if (!outXamlResult.empty()) {
      Wh_Log(L"Unknown error occurred while setting property. Xaml Result: %s", outXamlResult.c_str());
    } else {
      Wh_Log(L"Unknown error occurred while setting property.");
    }
  }
}
void SetElementPropertyFromString(FrameworkElement obj, const std::wstring& type, const std::wstring& propertyName, const std::wstring& propertyValue) {
  return SetElementPropertyFromString(obj, type, propertyName, propertyValue, false); }

bool ClearElementPropertyFromString(FrameworkElement obj, const std::wstring& type, const std::wstring& propertyName, bool isXamlValue) {
  if (!obj) return false;
  std::wstring outXamlResult;
  try {
    std::wstring xamlSetter = L"<Setter Property=\"";
    xamlSetter += EscapeXmlAttribute(propertyName);
    xamlSetter += L"\"";
    if (isXamlValue) {
      xamlSetter += L"><Setter.Value><SolidColorBrush Color=\"#00000000\"/></Setter.Value></Setter>";
    } else {
      xamlSetter += L" Value=\"0\"/>";
    }
    auto style = GetStyleFromXamlSetters(type, xamlSetter, outXamlResult);
    if (style.Setters().Size() < 1) return false;
    auto property = style.Setters().GetAt(0).as<Setter>().Property();
    obj.ClearValue(property);
    return true;
  } catch (...) {
    return false;
  }
}
//------- end: mod-parts/utils-style-xml.cpp -------
//------- source: mod-parts/utils-string.cpp | upstream: no (hand-written in this repository) -------
#include <regex>
std::vector<std::wstring> SplitAndTrim(const std::optional<std::wstring>& input) {
  std::vector<std::wstring> result;
  if (!input.has_value() || input->empty()) {
    return result;
  }
  std::wstringstream ss(*input);
  std::wstring item;
  while (std::getline(ss, item, L';')) {
    size_t start = item.find_first_not_of(L" \t");
    size_t end = item.find_last_not_of(L" \t");
    if (start != std::wstring::npos && end != std::wstring::npos) {
      std::wstring trimmed = item.substr(start, end - start + 1);
      if (!trimmed.empty()) {
        result.push_back(trimmed);
      }
    }
  }
  return result;
}
bool RegexMatchInsensitive(const std::wstring& haystack, const std::wstring& pattern) {
  try {
    std::wregex regexPattern(pattern, std::regex_constants::icase);
    return std::regex_search(haystack, regexPattern);
  } catch (const std::regex_error&) {
    return false;
  }
}
//------- end: mod-parts/utils-string.cpp -------
//------- source: mod-parts/utils-debouncer.cpp | upstream: no (hand-written in this repository) -------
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
//------- end: mod-parts/utils-debouncer.cpp -------
//------- source: mod-parts/utils-apply-style-helpers.cpp | upstream: no (hand-written in this repository) -------
bool IsWeirdFrameworkElement(winrt::Windows::UI::Xaml::FrameworkElement const& element) {
  if (!element) return false;
  auto transform = element.TransformToVisual(nullptr);
  winrt::Windows::Foundation::Rect rect = transform.TransformBounds(winrt::Windows::Foundation::Rect(0, 0, element.ActualWidth(), element.ActualHeight()));
  return rect.X < 0 || rect.Y < 0;
}
bool IsTaskbarWidgetsEnabled() {
    DWORD value = 0;
    DWORD size = sizeof(value);
    HKEY hKey;
    if (RegOpenKeyExW(HKEY_CURRENT_USER,
                      L"Software\\Microsoft\\Windows\\CurrentVersion\\Explorer\\Advanced",
                      0, KEY_READ, &hKey) == ERROR_SUCCESS) {
        if (RegQueryValueExW(hKey, L"TaskbarDa", nullptr, nullptr,
                             reinterpret_cast<LPBYTE>(&value), &size) == ERROR_SUCCESS) {
            RegCloseKey(hKey);
            return value == 1;
        }
        RegCloseKey(hKey);
    }
    return false;
}
//------- end: mod-parts/utils-apply-style-helpers.cpp -------
//------- source: mod-parts/win-dock-mod.cpp | upstream: no (hand-written in this repository) -------
using StartDocked__StartSizingFrame_UpdateWindowRegion_WithArgs_t = void(WINAPI*)(void* pThis, winrt::Windows::Foundation::Size param1);
StartDocked__StartSizingFrame_UpdateWindowRegion_WithArgs_t StartDocked__StartSizingFrame_UpdateWindowRegion_WithArgs_Original;
void WINAPI StartDocked__StartSizingFrame_UpdateWindowRegion_WithArgs_Hook(void* pThis, winrt::Windows::Foundation::Size param1) {
  StartDocked__StartSizingFrame_UpdateWindowRegion_WithArgs_Original(pThis, param1);
  Wh_Log(L"Method called: StartDocked__StartSizingFrame_UpdateWindowRegion (Width: %.2f, Height: %.2f)", param1.Width, param1.Height);
  if (g_lastRecordedStartMenuWidth != param1.Width) {
    g_lastRecordedStartMenuWidth = static_cast<int>(param1.Width);
    Wh_SetIntValue(L"lastRecordedStartMenuWidth", g_lastRecordedStartMenuWidth);
  }
}
std::atomic<int64_t> g_update_flag_set_time_ms = 0;
std::atomic<int64_t> g_initStartMs{0};
std::atomic<int64_t> g_initPreloadMs{0};
std::atomic<int64_t> g_initHooksDoneMs{0};
std::atomic<int64_t> g_afterInitStartMs{0};
std::atomic<int64_t> g_afterInitTbIconMs{0};
std::atomic<int64_t> g_afterInitStartBtnMs{0};
std::atomic<bool> g_initTimingLogged{false};
int64_t NowMs() {
  return std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::steady_clock::now().time_since_epoch()).count(); }
bool SyncNotificationCenterWindowPosition(bool restoreOriginal);
void TraceShellExperienceHostWindows();
void AppendTextTrace(PCWSTR text);
void RunUndoLog();
void RunUndoLogOnUiThread();
void RunUndoLogAndReleaseOnUiThread();
void ReleaseUiOwnedReferencesOnUiThread();
void RememberUiDispatcherQueue();
void RefreshCachedFlyoutSettings();
void RecordUndo(std::wstring key, std::function<void()> undo);
template <typename T> void SetOnce(std::wstring const& key, T newValue, std::function<T()> get, std::function<void(T)> set);
void RunOnce(std::wstring const& key, std::function<void()> apply, std::function<void()> undo);
HWND FindNotificationCenterWindow();
HWND FindControlCenterWindow();
bool SyncControlCenterWindowPosition(bool restoreOriginal);

// ---------------------------------------------------------------------------
// R30: reserve the gap between a maximized app's visible bottom and the dock.
// A standard AppBar only shrinks the native work area; Windows/Chrome/UWP then
// compute their own maximized bounds. The target is derived from measured pill
// and monitor boundaries, never from a fixed gap. One hidden message window on
// a joinable worker thread owns the registration and removes it on shutdown.
// ---------------------------------------------------------------------------
extern bool g_PartialMode;
std::atomic<bool> g_backgroundWorkersTerminal{false};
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
HWND g_gapOwnWindow = nullptr;
int g_gapMeasuredBottomPx = 0;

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
  if (msg == kDockGapAppBarCallback) {
    return 0;
  }
  return DefWindowProcW(hWnd, msg, wParam, lParam);
}

void PublishDockGapReservation(HWND taskbarWnd, double scale, double pillTopDip,
                               double pillBottomDip) {
  if (g_PartialMode || g_unloading || !taskbarWnd || !(scale > 0.01)) return;
  HMONITOR monitor = MonitorFromWindow(taskbarWnd, MONITOR_DEFAULTTONEAREST);
  MONITORINFO info{sizeof(info)};
  if (!GetMonitorInfoW(monitor, &info)) return;
  const double screenBottomDip = static_cast<double>(info.rcMonitor.bottom) / scale;
  // R30 dynamic target: LoadSettings stores TaskbarOffsetY internally as -abs(offsetY) unless
  // the bottom is flattened/unloading. The existing frame-height formula adds
  // abs(internal * 2) to the taskbar height; the pill floats inside that enlarged frame and its
  // measured lower gap equals that same 2*|offsetY|. Derive the expected gap from the effective
  // setting only (no numeric gap literals). TaskbarOffsetY=6 therefore yields expectedGap=12.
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
    if (HANDLE ev = g_dockGapWakeEvent.load(std::memory_order_acquire)) {
      SetEvent(ev);
    }
  }
}

void StartDockGapAppBar() {
  if (g_PartialMode || g_unloading || g_backgroundWorkersTerminal.load() || g_dockGapThread.joinable()) return;
  g_dockGapStop = false;
  HANDLE wakeEvent = CreateEventW(nullptr, FALSE, FALSE, nullptr);
  if (HANDLE oldEv = g_dockGapWakeEvent.exchange(wakeEvent, std::memory_order_acq_rel)) {
    CloseHandle(oldEv);
  }
  g_dockGapThread = std::thread([wakeEvent] {
    AppendTextTrace(L"dock-gap-worker: begin");
    const HRESULT comHr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
    WNDCLASSEXW wc{};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = &DockGapAppBarProc;
    wc.hInstance = GetModuleHandleW(nullptr);
    wc.lpszClassName = kDockGapAppBarClass;
    ATOM atom = RegisterClassExW(&wc);
    if (!atom && GetLastError() != ERROR_CLASS_ALREADY_EXISTS) {
      wchar_t line[128];
      swprintf_s(line, L"dock-gap-worker: RegisterClass failed err=%lu", GetLastError());
      AppendTextTrace(line);
      return;
    }
    HWND hwnd = CreateWindowExW(0, kDockGapAppBarClass, L"WinDock R30 reserved gap",
                                WS_POPUP, 0, 0, 0, 0, nullptr, nullptr, wc.hInstance, nullptr);
    if (!hwnd) {
      wchar_t line[128];
      swprintf_s(line, L"dock-gap-worker: CreateWindow failed err=%lu", GetLastError());
      AppendTextTrace(line);
      return;
    }
    g_gapOwnWindow = hwnd;
    APPBARDATA abd{};
    abd.cbSize = sizeof(abd);
    abd.hWnd = hwnd;
    abd.uCallbackMessage = kDockGapAppBarCallback;
    SetLastError(0);
    BOOL registered = SHAppBarMessage(ABM_NEW, &abd);
    DWORD abmError = registered ? 0 : GetLastError();
    int regAttempts = 1;
    ULONGLONG lastRegTry = GetTickCount64();
    {
      wchar_t regLine[192];
      swprintf_s(regLine, L"dock-gap-worker: ABM_NEW result=%d err=%lu hwnd=%p comHr=0x%08X",
                 registered ? 1 : 0, abmError, hwnd, static_cast<unsigned>(comHr));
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
        if (registered || regAttempts % 10 == 0) {
          wchar_t regLine[192];
          swprintf_s(regLine,
                     L"dock-gap-worker: ABM_NEW retry attempt=%d result=%d err=%lu target=%d",
                     regAttempts, registered ? 1 : 0, registered ? 0UL : GetLastError(), target);
          AppendTextTrace(regLine);
        }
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
        wchar_t line[256];
        swprintf_s(line,
                   L"dock-gap-worker: ABM_SETPOS result=%llu target=%d rect=[%ld,%ld,%ld,%ld]",
                   static_cast<unsigned long long>(setResult), target, abd.rc.left, abd.rc.top,
                   abd.rc.right, abd.rc.bottom);
        AppendTextTrace(line);
      }
      if (utils::logging_enabled() && appliedTarget > 0 && GetTickCount64() - lastAppliedTick > 80) {
        const int measured = MeasureMaximizedVisibleBottomImpl(hwnd);
        if (measured > 0 && measured != lastLoggedBottom) {
          lastLoggedBottom = measured;
          TraceDockGap(measured, L"reserved");
        }
      }
      if (g_dockGapStop.load()) break;
      DWORD waitMs = 500;
      if (!registered && target > 0) {
        waitMs = 25;
      } else if (utils::logging_enabled() && appliedTarget > 0 && lastLoggedBottom < 0) {
        waitMs = 85;
      }
      if (wakeEvent) {
        MsgWaitForMultipleObjects(1, &wakeEvent, FALSE, waitMs, QS_ALLINPUT);
      } else {
        Sleep(waitMs < 20 ? waitMs : 20);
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
    if (hwnd) DestroyWindow(hwnd);
    const int64_t destroyMs = NowMs() - tDest0;
    g_gapOwnWindow = nullptr;
    if (atom) UnregisterClassW(kDockGapAppBarClass, wc.hInstance);
    if (SUCCEEDED(comHr)) CoUninitialize();
    {
      wchar_t line[160];
      swprintf_s(line, L"abm-timing: remove=%lldms destroy=%lldms",
                 static_cast<long long>(abmRemoveMs),
                 static_cast<long long>(destroyMs));
      AppendTextTrace(line);
    }
    AppendTextTrace(L"dock-gap-worker: end");
  });
}

void SignalDockGapAppBarStop() {
  g_dockGapStop = true;
  if (HANDLE ev = g_dockGapWakeEvent.load(std::memory_order_acquire)) {
    SetEvent(ev);
  }
}

void JoinDockGapAppBar() {
  SignalDockGapAppBarStop();
  if (g_dockGapThread.joinable()) g_dockGapThread.join();
  if (HANDLE ev = g_dockGapWakeEvent.exchange(nullptr, std::memory_order_acq_rel)) {
    CloseHandle(ev);
  }
}

void StopDockGapAppBar() {
  JoinDockGapAppBar();
}

// ---------------------------------------------------------------------------
// Undo log.
//
// The mod rewrites a lot of shell state: element sizes, margins, corner radii, icon sizes,
// opacities, clips, child visuals and composition offsets. Unloading has to put explorer back
// the way it was, and "the way it was" is not the same as "some default" - the shell's own
// values depend on the build, the theme and the current state.
//
// So every mutation records what it replaced, once per key, and unload replays the log in
// reverse. Keys are strings because the same property is touched from several code paths and
// only the first write must be recorded.
// ---------------------------------------------------------------------------
std::vector<std::pair<std::wstring, std::function<void()>>> g_undoLog;
std::unordered_set<std::wstring> g_undoKeys;

void RecordUndo(std::wstring key, std::function<void()> undo) {
  if (!g_undoKeys.insert(key).second) {
    return;  // already recorded: the original value is what matters
  }
  g_undoLog.emplace_back(std::move(key), std::move(undo));
}

// Reads the current value once, records how to put it back, then writes the new one.
template <typename T>
void SetOnce(std::wstring const& key, T newValue, std::function<T()> get,
             std::function<void(T)> set) {
  if (g_undoKeys.insert(key).second) {
    const T original = get();
    g_undoLog.emplace_back(key, [set, original] { set(original); });
  }
  set(newValue);
}

// Same for a void-returning mutation whose undo is a lambda (visuals, child visuals, clips).
void RunOnce(std::wstring const& key, std::function<void()> apply, std::function<void()> undo) {
  if (g_undoKeys.insert(key).second) {
    g_undoLog.emplace_back(key, std::move(undo));
  }
  apply();
}

std::wstring UndoKey(void const* element, PCWSTR property);

// Records a visual's full composition offset before the first mod write. Restore the captured
// vector on the owning XAML thread after the frame ticker has been detached.
void RecordVisualOffsetVectorOnce(std::wstring const&,
                                  winrt::Windows::UI::Composition::Visual const& visual,
                                  PCWSTR traceLabel) {
  if (!visual) return;
  const auto original = visual.Offset();
  const std::wstring key = UndoKey(winrt::get_abi(visual), L"compositionOffset");
  if (g_undoKeys.insert(key).second) {
    g_undoLog.emplace_back(key, [visual, original, traceLabel] {
      wchar_t line[240];
      swprintf_s(line, L"undo-carrier: %s original=(%.2f,%.2f,%.2f) restore",
                 traceLabel, static_cast<double>(original.x), static_cast<double>(original.y),
                 static_cast<double>(original.z));
      AppendTextTrace(line);
      visual.StopAnimation(L"Offset");
      visual.Offset(original);
    });
  }
}

// Records the real base composition offset before the first horizontal/vertical write.
void RecordVisualOffsetOnce(std::wstring const&,
                            winrt::Windows::UI::Composition::Visual const& visual) {
  if (!visual) return;
  const auto original = visual.Offset();
  const std::wstring key = UndoKey(winrt::get_abi(visual), L"compositionOffset");
  if (g_undoKeys.insert(key).second) {
    g_undoLog.emplace_back(key, [visual, original] {
      wchar_t line[240];
      swprintf_s(line, L"undo-carrier: visual=%p original=(%.2f,%.2f,%.2f) restore",
                 winrt::get_abi(visual), static_cast<double>(original.x),
                 static_cast<double>(original.y), static_cast<double>(original.z));
      AppendTextTrace(line);
      visual.StopAnimation(L"Offset");
      visual.Offset(original);
    });
  }
}

// Per-element key for the undo log. The element's identity is its COM pointer, which is stable
// for the lifetime of the shell object the mod mutates.
std::wstring UndoKey(void const* element, PCWSTR property) {
  wchar_t buffer[96] = {};
  swprintf_s(buffer, L"%p.%s", element, property);
  return buffer;
}

// Registers a one-time native-default restore for a dependency property this mod sets.
void ClearDpOnUndoOnce(winrt::Windows::UI::Xaml::FrameworkElement const& element,
                       winrt::Windows::UI::Xaml::DependencyProperty const& property,
                       PCWSTR label) {
  if (!element || !property) return;
  const std::wstring key = UndoKey(winrt::get_abi(element), label);
  if (g_undoKeys.insert(key).second) {
    g_undoLog.emplace_back(key, [element, property] { element.ClearValue(property); });
  }
}

// Same for properties written through the reflection style setter (CornerRadius/Fill/etc.).
void ClearStringOnUndoOnce(winrt::Windows::UI::Xaml::FrameworkElement const& element,
                           std::wstring type, std::wstring property, bool isXamlValue) {
  if (!element) return;
  const std::wstring key = UndoKey(winrt::get_abi(element), property.c_str());
  if (g_undoKeys.insert(key).second) {
    g_undoLog.emplace_back(key, [element, type, property, isXamlValue] {
      if (!ClearElementPropertyFromString(element, type, property, isXamlValue)) {
        throw winrt::hresult_error(E_FAIL);
      }
    });
  }
}

// Layout position of an element inside the XAML root, from summed ActualOffsets. Deliberately
// not TransformToVisual: on this shell that already folds in composition offsets, and the point
// here is the position the input system routes to, which is layout only.
double LayoutLeftInRoot(FrameworkElement const& element, FrameworkElement const& root) {
  double left = 0.0;
  for (FrameworkElement node = element; node && node != root;
       node = Media::VisualTreeHelper::GetParent(node).try_as<FrameworkElement>()) {
    left += static_cast<double>(node.ActualOffset().x);
  }
  return left;
}

// Same walk, for an inset measured from an ancestor's leading edge.
double LayoutLeftOf(FrameworkElement const& element, FrameworkElement const& ancestor) {
  return LayoutLeftInRoot(element, ancestor);
}

// Vertical layout position inside the root, from ActualOffset only. Used for the tray input rect
// and to derive the counterweight the host Translation has to carry; never as a paint position.
double LayoutTopInRoot(FrameworkElement const& element, FrameworkElement const& root) {
  double top = 0.0;
  for (FrameworkElement node = element; node && node != root;
       node = Media::VisualTreeHelper::GetParent(node).try_as<FrameworkElement>()) {
    top += static_cast<double>(node.ActualOffset().y);
  }
  return top;
}

// Sum of the composition offsets (base values) from an element up to and including the root.
// The vertical carriers are static, so base values are the displayed values; this is the same
// quantity uwpspy reports as visual_offset_sum.y and is what the R27 gate compares.
double CompositionOffsetYInRoot(FrameworkElement const& element, FrameworkElement const& root) {
  double total = 0.0;
  for (FrameworkElement node = element; node;
       node = Media::VisualTreeHelper::GetParent(node).try_as<FrameworkElement>()) {
    if (auto visual = winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::
                          GetElementVisual(node)) {
      total += static_cast<double>(visual.Offset().y);
    }
    if (node == root) break;
  }
  return total;
}

// Horizontal extent of the visible *glyphs* inside an element, in that element's coordinates.
//
// Padding is judged by the glyphs the user sees, and every section keeps an internal margin between
// its box and its first/last glyph. The boxes themselves are useless for this: the weather panel's
// first child is a full-width presenter (its rect equals the panel's), and the tray frame's children
// are stacks that span the whole frame. So the walk goes down to the leaf elements - the ones with
// no visible children, which is where the TextBlocks and icons are - and takes their rects.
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
    if (!child) continue;
    if (child.Visibility() != Visibility::Visible) continue;
    if (Media::VisualTreeHelper::GetChildrenCount(child) > 0) {
      MeasureInkLeaves(child, reference, extent, depth + 1);
      descended = true;
      continue;
    }
    const double width = static_cast<double>(child.ActualWidth());
    const double height = static_cast<double>(child.ActualHeight());
    if (width < 1.0 || height < 1.0) continue;
    // ActualOffset chain, never TransformToVisual: across this subtree the transform returns
    // non-finite values on this shell (measured 1.#INF for the tray frame).
    const double left = LayoutLeftOf(child, reference);
    const double right = left + width;
    if (!std::isfinite(left) || !std::isfinite(right)) continue;
    if (!std::isfinite(extent.left) || left < extent.left) extent.left = left;
    if (!std::isfinite(extent.right) || right > extent.right) extent.right = right;
    descended = true;
  }
  if (!descended) {
    // A leaf that is itself the visual (no children at all): its own box is the ink.
    const double width = static_cast<double>(element.ActualWidth());
    const double height = static_cast<double>(element.ActualHeight());
    if (width >= 1.0 && height >= 1.0 && element != reference) {
      const double left = LayoutLeftOf(element, reference);
      const double right = left + width;
      if (std::isfinite(left) && std::isfinite(right)) {
        if (!std::isfinite(extent.left) || left < extent.left) extent.left = left;
        if (!std::isfinite(extent.right) || right > extent.right) extent.right = right;
      }
    }
  }
}

InkExtent MeasureInkExtent(FrameworkElement const& container) {
  InkExtent extent;
  if (!container) return extent;
  MeasureInkLeaves(container, container, extent, 0);
  // A leaf that is not inside its own container is not ink for this box (the tree contains captures
  // and presenters whose transform lands elsewhere); keeping it would shrink the pill without bound.
  const double width = static_cast<double>(container.ActualWidth());
  if (std::isfinite(extent.left) && (extent.left < -0.5 || extent.left > width)) {
    extent.left = std::numeric_limits<double>::quiet_NaN();
  }
  if (std::isfinite(extent.right) && (extent.right < -0.5 || extent.right > width + 0.5)) {
    extent.right = std::numeric_limits<double>::quiet_NaN();
  }
  return extent;
}

// Puts the shell's own XAML Translation back on the tray host. Pointer input is routed by layout
// plus Translation, and the translation is what cancels the repeater's composition offset there,
// so it must not be left behind while the mod is alive: the host's native value is restored when
// the shell hands over a new host.
// Deliberately not recorded in the undo log: writing the tray's XAML from the unload path crashed
// explorer inside Windows.UI.Xaml.dll (0xc0000005, measured 2026-12-12), the same failure the
// unload path already avoided for the tray frame. The shell rebuilds these elements anyway.
void RestoreTrayHostTranslation(TaskbarState& state) {
  if (auto host = state.translatedTrayHost.get()) {
    auto value = host.Translation();
    if (std::abs(value.x - state.appliedTrayTranslationX) <= 0.5f) {
      value.x = state.nativeTrayTranslationX;
      value.y = state.nativeTrayTranslationY;
      value.z = state.nativeTrayTranslationZ;
      host.Translation(value);
    }
  }
  state.translatedTrayHost = {};
  state.appliedTrayTranslationX = state.nativeTrayTranslationX;
}

// Writes the input half of the tray's displacement into the host's XAML Translation.
bool ApplyTrayHostTranslation(TaskbarState& state, FrameworkElement const& host,
                              float desiredX, float desiredY) {
  if (!host) return false;
  if (state.translatedTrayHost.get() != host) {
    // Put a previous host back before adopting a new one, then remember the shell's own value ONCE.
    // Only the self-applied X component is restored; Y/Z stay whatever the live carrier holds.
    if (auto previous = state.translatedTrayHost.get()) {
      try {
        auto previousValue = previous.Translation();
        if (std::abs(previousValue.x - state.appliedTrayTranslationX) <= 0.5f) {
          previousValue.x = state.nativeTrayTranslationX;
          previous.Translation(previousValue);
        }
      } catch (winrt::hresult_error const& e) {
        wchar_t line[192];
        swprintf_s(line, L"tray-host-adopt: previous restore hr=0x%08X no-throw",
                   static_cast<unsigned>(e.code().value));
        AppendTextTrace(line);
      } catch (...) {
        AppendTextTrace(L"tray-host-adopt: previous restore exception no-throw");
      }
    }
    if (!state.trayNativeCaptured) {
      try {
        // Read-only sampling happens before any write. The very first ApplyStyle must still apply
        // the input translation; withholding it until a later pass left hit rects at native x.
        // Only two consecutive equal samples are eligible as the native for unload restoration.
        float candidateX = 0.0f, candidateY = 0.0f, candidateZ = 0.0f;
        bool haveCandidate = false;
        bool confirmed = false;
        int samples = 0;
        for (int attempt = 0; attempt < 4; ++attempt) {
          const auto observedRaw = host.Translation();
          const float ox = static_cast<float>(observedRaw.x);
          const float oy = static_cast<float>(observedRaw.y);
          const float oz = static_cast<float>(observedRaw.z);
          ++samples;
          if (haveCandidate && std::abs(ox - candidateX) <= 0.001f &&
              std::abs(oy - candidateY) <= 0.001f && std::abs(oz - candidateZ) <= 0.001f) {
            candidateX = ox; candidateY = oy; candidateZ = oz;
            confirmed = true;
            break;
          }
          candidateX = ox; candidateY = oy; candidateZ = oz;
          haveCandidate = true;
        }
        state.nativeTrayTranslationX = candidateX;
        state.nativeTrayTranslationY = candidateY;
        state.nativeTrayTranslationZ = candidateZ;
        state.trayNativeStable = confirmed;
        state.trayNativeCaptured = true;
        wchar_t line[288];
        swprintf_s(line, L"tray-host-native: captured Translation=(%.2f,%.2f,%.2f) stable=%d samples=%d",
                   static_cast<double>(candidateX), static_cast<double>(candidateY),
                   static_cast<double>(candidateZ), confirmed ? 1 : 0, samples);
        AppendTextTrace(line);
      } catch (winrt::hresult_error const& e) {
        wchar_t line[192];
        swprintf_s(line, L"tray-host-native: read failed hr=0x%08X stable=0 no-throw",
                   static_cast<unsigned>(e.code().value));
        AppendTextTrace(line);
      } catch (...) {
        AppendTextTrace(L"tray-host-native: read exception stable=0 no-throw");
      }
      const float nativeY = state.nativeTrayTranslationY;
      RecordUndo(L"v-align.tray.host.translation", [nativeY] {
        wchar_t line[192];
        swprintf_s(line, L"undo-carrier: tray.host TranslationY=%.2f",
                   static_cast<double>(nativeY));
        AppendTextTrace(line);
      });
    }
    state.appliedTrayTranslationX = state.nativeTrayTranslationX;
    state.translatedTrayHost = winrt::make_weak(host);
  }
  // X carries the horizontal model displacement; Y carries the counterweight for the vertical one.
  // The paint surface omits the repeater's inset relative to the layout the hit rectangles use, so
  // the inset is added to the grid's RenderTransform (what paint follows) and taken back out of
  // this Translation (what pointer input follows). The shell's transient Y is not adopted.
  try {
    auto value = host.Translation();
    const float targetY = desiredY;
    if (std::abs(value.x - desiredX) > 0.001f || std::abs(value.y - targetY) > 0.001f) {
      value.x = desiredX;
      value.y = targetY;
      host.Translation(value);
      state.appliedTrayTranslationX = desiredX;
    } else {
      state.appliedTrayTranslationX = static_cast<float>(value.x);
    }
    return true;
  } catch (winrt::hresult_error const& e) {
    wchar_t line[192];
    swprintf_s(line, L"tray-host-apply: write failed hr=0x%08X no-throw",
               static_cast<unsigned>(e.code().value));
    AppendTextTrace(line);
    return false;
  } catch (...) {
    AppendTextTrace(L"tray-host-apply: write exception no-throw");
    return false;
  }
}
// Moves the tray through the tray grid's XAML RenderTransform. Measured on this shell: the tray's
// paint surface follows the grid's own transform but not its ancestors' Translation, while pointer
// input follows both. A RenderTransform is therefore the place where the pixels move, and the host
// Translation (above) is what makes input land on the same spot.
float TrayRenderShiftY(FrameworkElement const& grid);
// A template's own transform is never replaced when it does real work (rotation, scale or an
// offset): replacing that would move the icons. R27 records the original RenderTransform Y for
// the unload audit; the undo only writes Y if it differs from the original and never replaces the
// transform object during unload (that crashed explorer inside Windows.UI.Xaml.dll).
bool ApplyTrayRenderShift(TaskbarState& state, FrameworkElement const& grid, float x,
                          float y) {
  if (!grid) return false;
  auto current = grid.RenderTransform();
  auto shift = current ? current.try_as<Media::TranslateTransform>() : nullptr;
  Media::Transform originalTransform = current;
  float originalX = 0.0f;
  float originalY = 0.0f;
  if (!shift) {
    if (current) {
      auto origin = current.TransformPoint({0, 0});
      auto unitX = current.TransformPoint({1, 0});
      auto unitY = current.TransformPoint({0, 1});
      if (std::abs(origin.X) + std::abs(origin.Y) +
              std::abs(unitX.X - 1) + std::abs(unitX.Y) +
              std::abs(unitY.X) + std::abs(unitY.Y - 1) >
          0.001) {
        return false;
      }
    }
    const std::wstring key = UndoKey(winrt::get_abi(grid), L"RenderTransform");
    if (g_undoKeys.insert(key).second) {
      g_undoLog.emplace_back(key, [grid, originalTransform] {
        AppendTextTrace(L"undo-restore-detail: tray.grid RenderTransform -> native default (no local identity)");
        grid.ClearValue(winrt::Windows::UI::Xaml::UIElement::RenderTransformProperty());
      });
    }
    shift = Media::TranslateTransform();
    grid.RenderTransform(shift);
  } else {
    originalX = static_cast<float>(shift.X());
    originalY = static_cast<float>(shift.Y());
    const std::wstring key = UndoKey(winrt::get_abi(grid), L"RenderTransform");
    if (g_undoKeys.insert(key).second) {
      g_undoLog.emplace_back(key, [grid, shift, originalX, originalY] {
        wchar_t line[224];
        swprintf_s(line, L"undo-restore-detail: tray.grid TranslateTransform -> X=%.2f Y=%.2f",
                   static_cast<double>(originalX), static_cast<double>(originalY));
        AppendTextTrace(line);
        shift.X(originalX);
        shift.Y(originalY);
        grid.RenderTransform(shift);
      });
    }
  }
  if (std::abs(shift.X() - x) > 0.001) shift.X(x);
  if (std::abs(shift.Y() - y) > 0.001) shift.Y(y);
  state.appliedTrayRenderShiftX = x;
  state.hasTrayRenderShift = true;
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

// The queue of the thread that owns the taskbar's XAML. Unload runs on whatever thread Windhawk
// uses, and XAML property writes from there throw RPC_E_WRONG_THREAD - which is why every entry in
// the undo log appeared to fail with "element gone".
winrt::Windows::System::DispatcherQueue g_uiDispatcherQueue{nullptr};
HWND g_uiTaskbarHwnd = nullptr;

// The thread that owns the taskbar's XAML. Everything that can block - named pipe I/O, UI
// Automation queries into another process, enumerating every top-level window and resolving each
// one's process name - must never run here: one of those blocking on a closing window is enough to
// freeze the whole taskbar. Those jobs belong to a worker; the XAML thread only reads results.
std::atomic<DWORD> g_uiThreadId{0};

bool OnUiThread() {
  const DWORD id = g_uiThreadId.load();
  return id != 0 && GetCurrentThreadId() == id;
}

void RememberUiDispatcherQueue() {
  auto queue = winrt::Windows::System::DispatcherQueue::GetForCurrentThread();
  if (queue) {
    g_uiDispatcherQueue = queue;
  }
  g_uiTaskbarHwnd = FindCurrentProcessTaskbarWnd();
  g_uiThreadId = GetCurrentThreadId();
}

// Replays the log on the XAML thread and waits for it, because the caller is about to let the DLL
// be unmapped. The wait is bounded: if the dispatcher stops pumping, the module pins itself before
// returning so an already queued callback cannot outlive the mapping it points into.
int64_t WallClockMs();
std::atomic<bool> g_undoUiTimedOut{false};
constexpr DWORD kUndoUiTimeoutMs = 5000;

std::wstring UndoTestMarkerPath(PCWSTR name) {
  wchar_t temp[MAX_PATH] = {};
  if (!GetTempPathW(MAX_PATH, temp)) return {};
  return std::wstring(temp) + name;
}

DWORD ReadUndoTestDelayMs(bool& drop) {
  drop = false;
  const std::wstring path = UndoTestMarkerPath(L"windock-undo-test.txt");
  if (path.empty()) return 0;
  HANDLE file = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                            nullptr, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
  if (file == INVALID_HANDLE_VALUE) return 0;
  char buffer[96] = {};
  DWORD got = 0;
  const BOOL ok = ReadFile(file, buffer, sizeof(buffer) - 1, &got, nullptr);
  CloseHandle(file);
  if (!ok || !got) return 0;
  if (strstr(buffer, "drop")) {
    drop = true;
    return 0;
  }
  if (strstr(buffer, "delay=")) {
    const unsigned long parsed = strtoul(strstr(buffer, "delay=") + 6, nullptr, 10);
    return parsed > 30000 ? 30000 : static_cast<DWORD>(parsed);
  }
  return 0;
}

void WriteUndoTestLateMarker(PCWSTR event, DWORD delayMs) {
  const std::wstring path = UndoTestMarkerPath(L"windock-undo-late.txt");
  if (path.empty()) return;
  HANDLE file = CreateFileW(path.c_str(), FILE_APPEND_DATA, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE,
                            nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
  if (file == INVALID_HANDLE_VALUE) return;
  char buffer[160] = {};
  const int n = sprintf_s(buffer, "event=%ls wall_ms=%lld delay_ms=%lu tid=%lu\n", event,
                          static_cast<long long>(WallClockMs()), static_cast<unsigned long>(delayMs),
                          static_cast<unsigned long>(GetCurrentThreadId()));
  DWORD written = 0;
  if (n > 0) WriteFile(file, buffer, static_cast<DWORD>(n), &written, nullptr);
  CloseHandle(file);
}

void RunUndoLogOnUiThreadImpl(bool alsoReleaseUiRefs) {
  g_undoUiTimedOut = false;
  if (OnUiThread() || !g_uiDispatcherQueue) {
    try {
      RunUndoLog();
    } catch (winrt::hresult_error const& e) {
      wchar_t line[192];
      swprintf_s(line, L"undo-log: inline replay hr=0x%08X no-throw",
                 static_cast<unsigned>(e.code().value));
      AppendTextTrace(line);
    } catch (...) {
      AppendTextTrace(L"undo-log: inline replay exception no-throw");
    }
    if (alsoReleaseUiRefs) {
      ReleaseUiOwnedReferencesOnUiThread();
      AppendTextTrace(L"unload-clean: final UI reference barrier returned");
    }
    return;
  }
  struct Sync {
    std::binary_semaphore done{0};
  };
  auto sync = std::make_shared<Sync>();
  bool testDrop = false;
  const DWORD testDelay = ReadUndoTestDelayMs(testDrop);
  bool queued = false;
  if (testDrop) {
    AppendTextTrace(L"undo-log: TEST-INJECT drop (callback intentionally not queued)");
    queued = true;
  } else {
    queued = g_uiDispatcherQueue.TryEnqueue([sync, testDelay, alsoReleaseUiRefs] {
      if (testDelay) {
        WriteUndoTestLateMarker(L"callback-begin", testDelay);
        Sleep(testDelay);
      }
      try {
        RunUndoLog();
      } catch (winrt::hresult_error const& e) {
        wchar_t line[192];
        swprintf_s(line, L"undo-log: queued replay hr=0x%08X no-throw",
                   static_cast<unsigned>(e.code().value));
        AppendTextTrace(line);
      } catch (...) {
        AppendTextTrace(L"undo-log: queued replay exception no-throw");
      }
      if (alsoReleaseUiRefs) {
        try {
          ReleaseUiOwnedReferencesOnUiThread();
        } catch (...) {
          AppendTextTrace(L"unload-clean: final UI reference release exception no-throw");
        }
      }
      if (testDelay) WriteUndoTestLateMarker(L"callback-finished", testDelay);
      sync->done.release();
    });
  }
  if (!queued) {
    AppendTextTrace(L"undo-log: could not queue on the XAML thread, running inline");
    try {
      RunUndoLog();
    } catch (winrt::hresult_error const& e) {
      wchar_t line[192];
      swprintf_s(line, L"undo-log: inline fallback hr=0x%08X no-throw",
                 static_cast<unsigned>(e.code().value));
      AppendTextTrace(line);
    } catch (...) {
      AppendTextTrace(L"undo-log: inline fallback exception no-throw");
    }
    if (alsoReleaseUiRefs) {
      ReleaseUiOwnedReferencesOnUiThread();
      AppendTextTrace(L"unload-clean: final UI reference barrier returned");
    }
    return;
  }
  if (sync->done.try_acquire_for(std::chrono::milliseconds(kUndoUiTimeoutMs))) {
    AppendTextTrace(L"undo-log: XAML task completed within 5000 ms");
    if (alsoReleaseUiRefs) {
      AppendTextTrace(L"unload-clean: final UI reference barrier returned");
    }
    return;
  }
  g_undoUiTimedOut = true;
  {
    wchar_t line[240];
    swprintf_s(line, L"undo-log: TIMEOUT waiting %lu ms for XAML task; outcome=FAIL_SLOW_UI; pinning module",
               static_cast<unsigned long>(kUndoUiTimeoutMs));
    AppendTextTrace(line);
  }
  SetLastError(ERROR_SUCCESS);
  HMODULE pinned = nullptr;
  const BOOL pinOk = GetModuleHandleExW(
      GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS | GET_MODULE_HANDLE_EX_FLAG_PIN,
      reinterpret_cast<LPCWSTR>(&RunUndoLogOnUiThread), &pinned);
  const DWORD pinError = pinOk ? ERROR_SUCCESS : GetLastError();
  {
    wchar_t line[256];
    swprintf_s(line, L"undo-log: timeout safety pin result=%ls module=%p hr=0x%08lX",
               pinOk ? L"OK" : L"FAIL", reinterpret_cast<void*>(pinned),
               static_cast<unsigned long>(pinError));
    AppendTextTrace(line);
  }
  if (!pinOk) {
    AppendTextTrace(L"undo-log: pin failed; waiting for callback to avoid unmapping live code");
    sync->done.acquire();
  }
}

void RunUndoLogOnUiThread() {
  RunUndoLogOnUiThreadImpl(false);
}

void RunUndoLogAndReleaseOnUiThread() {
  RunUndoLogOnUiThreadImpl(true);
}
void RunUndoLog() {
  {
    wchar_t line[128] = {};
    swprintf_s(line, L"undo-log: replaying %zu entr%s", g_undoLog.size(),
               g_undoLog.size() == 1 ? L"y" : L"ies");
    AppendTextTrace(line);
  }
  int failed = 0;
  int succeeded = 0;
  for (auto it = g_undoLog.rbegin(); it != g_undoLog.rend(); ++it) {
    const std::wstring label = it->first.empty() ? L"(anonymous)" : it->first;
    if (!it->second) continue;
    try {
      it->second();
      ++succeeded;
      wchar_t line[240];
      swprintf_s(line, L"undo-restore: key=%s outcome=OK", label.c_str());
      AppendTextTrace(line);
    } catch (winrt::hresult_error const& error) {
      ++failed;
      wchar_t line[320];
      swprintf_s(line, L"undo-restore: key=%s outcome=FAIL hr=0x%08X no-throw continue",
                 label.c_str(), static_cast<unsigned>(error.code().value));
      AppendTextTrace(line);
      if (failed == 1) {
        wchar_t detail[240];
        swprintf_s(detail, L"undo-log: first failure hr=0x%08X (%s)",
                   static_cast<unsigned>(error.code().value), error.message().c_str());
        AppendTextTrace(detail);
      }
    } catch (...) {
      ++failed;
      wchar_t line[280];
      swprintf_s(line, L"undo-restore: key=%s outcome=FAIL exception no-throw continue",
                 label.c_str());
      AppendTextTrace(line);
    }
  }
  {
    wchar_t line[160];
    swprintf_s(line, L"undo-log: restored=%d failed=%d total=%zu", succeeded, failed,
               g_undoLog.size());
    AppendTextTrace(line);
  }
  g_undoLog.clear();
  g_undoKeys.clear();
}

// Path of the diagnostic trace, resolved once. Returned as a borrowed pointer because the logger
// stores it without copying - it must outlive every call, which a function-local static does.
const wchar_t* TraceFilePath() {
  static std::wstring path = [] {
    wchar_t tempPath[MAX_PATH] = {};
    if (!GetTempPathW(MAX_PATH, tempPath)) {
      return std::wstring();
    }
    std::wstring result(tempPath);
    result += L"windock-apply-trace.txt";
    return result;
  }();
  return path.c_str();
}

// Set while the width follow loop applies: those passes run ~60 times a second and must stay cheap
// (no tracing, no restyling, no flyout sync). Only the taskbar's XAML thread touches it.
bool g_fastFollowApply{false};

extern bool g_layoutTraceEnabled;

// Milliseconds since the Unix epoch, so a trace line can be placed on the same wall clock as the
// recording that produced the frames next to it.
int64_t WallClockMs() {
  FILETIME fileTime{};
  GetSystemTimeAsFileTime(&fileTime);
  ULARGE_INTEGER value{};
  value.LowPart = fileTime.dwLowDateTime;
  value.HighPart = fileTime.dwHighDateTime;
  return static_cast<int64_t>(value.QuadPart / 10000ULL - 11644473600000ULL);
}

void AppendTextTrace(PCWSTR text) {
  // Same single switch as the Wh_Log macro: with logging off nothing is queued and no worker starts.
  // The follow loop applies ~60 times a second while a program opens or closes; tracing every pass
  // would turn the log into the bottleneck. The animation evidence (armed / re-armed / sampled) is
  // the exception: it only exists while the trace marker is on, and those passes are exactly the
  // ones that have to be visible.
  if (!text || !utils::logging_enabled()) {
    return;
  }
  const bool animTrace = g_layoutTraceEnabled && wcsncmp(text, L"anim-", 5) == 0;
  const bool vAlignTrace = wcsncmp(text, L"v-align:", 8) == 0;
  if (g_fastFollowApply && !animTrace && !vAlignTrace) {
    return;
  }
  // The acceptance work aligns these lines with a 30 fps recording frame by frame, which needs a wall
  // clock on the line itself. Only the lines that carry positions get the prefix; the rest of the
  // trace keeps its old shape so existing parsers stay valid.
  const bool needsWallClock = wcsncmp(text, L"rig:", 4) == 0 || wcsncmp(text, L"rig-arm:", 8) == 0 ||
                              wcsncmp(text, L"rig-child:", 10) == 0 ||
                              wcsncmp(text, L"overlap:", 8) == 0 || wcsncmp(text, L"lprobe:", 7) == 0 ||
                              wcsncmp(text, L"pad-eq:", 7) == 0 || wcsncmp(text, L"pillwrite:", 10) == 0 ||
                              vAlignTrace ||
                              wcsncmp(text, L"overlap-measured:", 16) == 0 ||
                              wcsncmp(text, L"rig-anchor:", 11) == 0 ||
                              wcsncmp(text, L"rig-retarget:", 13) == 0 ||
                              wcsncmp(text, L"layout-sync:", 12) == 0 ||
                              wcsncmp(text, L"tray-size:", 10) == 0 ||
                              wcsncmp(text, L"v-align-reassert:", 17) == 0 ||
                              wcsncmp(text, L"trayY:", 6) == 0 || wcsncmp(text, L"trayY-assert:", 13) == 0 ||
                              wcsncmp(text, L"dock-gap:", 9) == 0 || wcsncmp(text, L"dock-gap-worker:", 16) == 0 ||
                              wcsncmp(text, L"unload:", 7) == 0 || wcsncmp(text, L"unload-clean:", 13) == 0 ||
                              wcsncmp(text, L"undo-log:", 9) == 0 || wcsncmp(text, L"undo-carrier:", 13) == 0 ||
                              wcsncmp(text, L"uninit:", 7) == 0 ||
                              wcsncmp(text, L"init-timing:", 12) == 0 ||
                              wcsncmp(text, L"unload-timing:", 14) == 0 ||
                              wcsncmp(text, L"uninit-timing:", 14) == 0 ||
                              wcsncmp(text, L"tbicon-timing:", 14) == 0 ||
                              wcsncmp(text, L"abm-timing:", 11) == 0 ||
                              wcsncmp(text, L"after-init-timing:", 18) == 0;
  if (needsWallClock) {
    wchar_t stamped[1024];
    swprintf_s(stamped, L"[wall=%lld] %s", static_cast<long long>(WallClockMs()), text);
    utils::log(L"%s", stamped).to(TraceFilePath());
    return;
  }
  utils::log(L"%s", text).to(TraceFilePath());
}



void AppendApplyTrace(PCWSTR tag, double cluster, unsigned int childrenWidth,
                      double offsetTaskbar, double offsetTray, double offsetWidget,
                      double dockWidth, double dockLeft);

// ---------------------------------------------------------------------------
// A minimal coroutine scheduler.
//
// The mod has no main loop: it runs inside explorer's taskbar thread, and every
// XAML/Composition write has to happen on that thread. So the only viable driver is a
// DispatcherQueueTimer created there (the delayed dump already proved that queue is
// available); a std::thread may only post work back to it.
//
// This replaces the "sleep in a detached thread, then clear a flag" debounce: the flag
// could stay set forever when the sleep woke a millisecond early, and after that every
// later request was dropped and the dock stopped re-laying out.
// ---------------------------------------------------------------------------
std::atomic<int> g_dockRightEdgeForFlyout{-1};

// Window messages are the one channel an AppContainer cannot block: a medium-integrity sender
// may post to a low-integrity window. The instance inside ShellExperienceHost subclasses the
// flyout and records what it receives here, so it can position the window correctly on the very
// first arrange instead of being moved after its opening animation has already played - which is
// what the user saw as a jump.
constexpr UINT kDockEdgeMessage = WM_APP + 0x51;
std::atomic<int> g_dockEdgeFromPeer{-1};
HWND g_flyoutSubclassedWnd = nullptr;

LRESULT CALLBACK FlyoutEdgeSubclassProc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam,
                                        UINT_PTR, DWORD_PTR) {
  if (msg == kDockEdgeMessage) {
    g_dockEdgeFromPeer = static_cast<int>(wParam);
    return 0;
  }
  return DefSubclassProc(hWnd, msg, wParam, lParam);
}

void EnsureFlyoutSubclassed(HWND hWnd) {
  if (!hWnd || hWnd == g_flyoutSubclassedWnd) return;
  if (SetWindowSubclass(hWnd, FlyoutEdgeSubclassProc, 1, 0)) {
    g_flyoutSubclassedWnd = hWnd;
  }
}

// ---------------------------------------------------------------------------
// The dock's right edge, served over a named pipe.
//
// The flyouts are positioned by ShellExperienceHost.exe / ShellHost.exe, which run in an
// AppContainer; every shared-memory and registry channel into them is blocked. A named pipe
// with the security descriptor the Windhawk community settled on is not: it grants access to
// ALL APPLICATION PACKAGES and ALL RESTRICTED APPLICATION PACKAGES (the restricted variant
// Windows 11 24H2+ uses) and carries a low mandatory label so a low-integrity client may open
// it.
//
// The direction matters. Pushing the value (PostMessage) raced the opening animation; here the
// sandboxed side *asks* inside the positioning call, so the very first SetWindowPos already
// uses the right edge and the popup never has to be moved afterwards.
// ---------------------------------------------------------------------------
constexpr PCWSTR kDockEdgePipeName = L"\\\\.\\pipe\\WinDockDockEdge";
constexpr PCWSTR kDockEdgePipeSddl =
    L"D:(A;;GA;;;SY)(A;;GA;;;BA)(A;;GA;;;OW)(A;;GRGW;;;AC)(A;;GRGW;;;S-1-15-2-2)"
    L"S:(ML;;NW;;;LW)";

std::atomic<bool> g_pipeServerRunning{false};
std::thread g_flyoutWorkerThread;
std::thread g_dockEdgePipeServerThread;
// What the sandboxed host told us a window is. Its verdict comes from the window's title, which
// only that process can read for its own XAML surfaces.
std::atomic<HWND> g_reportedNotificationCenterWnd{nullptr};
// Which flyout a tray button just asked for, and when. The taskbar's own buttons are named
// XAML elements (SystemTray.OmniButton 'NotificationCenterButton' / 'ControlCenterButton'), so
// tapping them tells us authoritatively which window is about to appear - no guessing from size
// or content afterwards.
// The tray-button correlation is off by default. It relies on the flyout appearing within 1.5 s of
// the tap; a loaded machine can exceed that, and then the next window to appear is accepted as the
// flyout - a misclassification, not just a missed hint. The XAML identifier test below covers the
// same ground without that timing assumption. Flip to true to experiment with it.
// The flyout work is split into three independent pieces, because only one of them is safe.
//
//   kEnableFlyoutAlignment       position a flyout from the process that owns it, using the dock
//                                edge fetched over the named pipe. Cheap and local: the owning
//                                process sees its own window's SetWindowPos and only reads an
//                                atomic. This is what makes the flyouts follow the dock.
//   kUseAutomationClassification identify the flyout with a UI Automation query. Off: a UIA query
//                                crosses into ShellExperienceHost and is enough to keep its message
//                                loop busy, and then none of its popups - notification centre, app
//                                jump lists, IME window - come up at all.
//   kMoveFlyoutFromExplorer      find the flyout from explorer by enumerating every top-level
//                                window and move it. Off, for the same reason: the enumeration and
//                                the per-window process lookups run on the XAML thread.
constexpr bool kEnableFlyoutAlignment = true;
constexpr bool kUseAutomationClassification = false;
constexpr bool kMoveFlyoutFromExplorer = false;

constexpr bool kUseTrayTapCorrelation = false;

std::atomic<int> g_expectedFlyoutKind{0};  // 0 none, 1 notification centre, 2 control centre
std::atomic<int64_t> g_expectedFlyoutAtMs{0};
std::atomic<bool> g_trayButtonsHooked{false};
std::atomic<int> g_reportedNotificationCenterKind{0};
HANDLE g_pipeServerHandle = nullptr;
HANDLE g_pipeServerStopEvent = nullptr;

// Every pipe operation is overlapped and has a hard deadline. The stop event wins every wait and
// CancelIoEx is followed by GetOverlappedResult so no kernel operation can outlive its buffers.
enum class PipeIoStatus { Ok, Stopped, Timeout, Eof, Error };
constexpr DWORD kPipeFirstByteTimeoutMs = 1500;
constexpr DWORD kPipeFrameTimeoutMs = 8000;
constexpr DWORD kPipeWriteTimeoutMs = 1500;

void TracePipeOutcome(PCWSTR stage, PCWSTR outcome, DWORD detail) {
  wchar_t line[192];
  swprintf_s(line, L"pipe-server: stage=%s outcome=%s detail=%lu", stage, outcome,
             static_cast<unsigned long>(detail));
  AppendTextTrace(line);
}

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
    if (error == ERROR_BROKEN_PIPE || error == ERROR_PIPE_NOT_CONNECTED) {
      return PipeIoStatus::Eof;
    }
    return PipeIoStatus::Error;
  }
  if (wait == WAIT_TIMEOUT) {
    CancelIoEx(pipe, &ov);
    DWORD ignored = 0;
    // The cancellation completion is required before the OVERLAPPED storage can go away.
    GetOverlappedResult(pipe, &ov, &ignored, TRUE);
    *transferredOut = ignored;
    *errorOut = ERROR_TIMEOUT;
    return PipeIoStatus::Timeout;
  }
  if (wait == WAIT_OBJECT_0) {
    CancelIoEx(pipe, &ov);
    DWORD ignored = 0;
    GetOverlappedResult(pipe, &ov, &ignored, TRUE);
    *transferredOut = 0;
    *errorOut = ERROR_CANCELLED;
    return PipeIoStatus::Stopped;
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
    const BOOL ok = ReadFile(pipe, buffer + total, length - total, &got, &ov);
    DWORD error = ERROR_SUCCESS;
    if (ok) {
      if (got == 0) {
        *totalOut = total;
        *errorOut = ERROR_NO_DATA;
        return total == 0 ? PipeIoStatus::Eof : PipeIoStatus::Error;
      }
      total += got;
      continue;
    }
    error = GetLastError();
    if (error == ERROR_MORE_DATA) {
      if (got > 0) {
        total += got;
        continue;
      }
      *totalOut = total;
      *errorOut = error;
      return PipeIoStatus::Error;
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
    const PipeIoStatus status =
        WaitPipeOverlapped(pipe, ov, stopEvent, static_cast<DWORD>(deadline - now), &transferred,
                           &error);
    if (transferred > 0) total += transferred;
    if (status != PipeIoStatus::Ok) {
      *totalOut = total;
      *errorOut = error;
      if (status == PipeIoStatus::Eof && total > 0) {
        // A clean EOF can carry the final bytes of this small frame; return them once, then the
        // next call observes the closed end.
        return total == length ? PipeIoStatus::Ok : status;
      }
      return status;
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
    const BOOL ok = WriteFile(pipe, buffer + total, length - total, &written, &ov);
    if (ok) {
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
      return (error == ERROR_BROKEN_PIPE || error == ERROR_PIPE_NOT_CONNECTED || error == ERROR_NO_DATA)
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
    const PipeIoStatus status =
        WaitPipeOverlapped(pipe, ov, stopEvent, static_cast<DWORD>(deadline - now), &transferred,
                           &error);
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
  DWORD got = 0;
  DWORD error = 0;
  char request = 0;
  PipeIoStatus status = ReadPipeExact(pipe, &request, 1, ov, stopEvent, kPipeFirstByteTimeoutMs, &got, &error);
  if (status != PipeIoStatus::Ok) {
    TracePipeOutcome(L"read-request", status == PipeIoStatus::Timeout ? L"timeout"
                    : status == PipeIoStatus::Stopped ? L"stopped"
                    : status == PipeIoStatus::Eof ? L"eof" : L"error", error);
    return false;
  }
  char reply[8] = {};
  DWORD replyLength = 0;
  bool sent = false;
  if (request == 0) {
    const int edge = g_dockRightEdgeForFlyout.load();
    memcpy(reply, &edge, sizeof(edge));
    replyLength = sizeof(edge);
  } else if (request == 2) {
    const uint64_t reported = static_cast<uint64_t>(reinterpret_cast<uintptr_t>(
        g_reportedNotificationCenterWnd.load()));
    memcpy(reply, &reported, sizeof(reported));
    replyLength = sizeof(reported);
  } else if (request == 3) {
    struct Report {
      uint64_t hwnd;
      int32_t kind;
    } report{};
    DWORD payloadGot = 0;
    DWORD payloadError = 0;
    const PipeIoStatus readStatus =
        ReadPipeExact(pipe, reinterpret_cast<char*>(&report), sizeof(report), ov, stopEvent,
                      kPipeFrameTimeoutMs, &payloadGot, &payloadError);
    if (readStatus != PipeIoStatus::Ok || payloadGot != sizeof(report)) {
      TracePipeOutcome(L"read-payload",
                       readStatus == PipeIoStatus::Timeout ? L"timeout"
                       : readStatus == PipeIoStatus::Stopped ? L"stopped"
                       : readStatus == PipeIoStatus::Eof ? L"eof-partial" : L"error",
                       readStatus == PipeIoStatus::Ok ? payloadGot : payloadError);
      return false;
    }
    g_reportedNotificationCenterWnd =
        reinterpret_cast<HWND>(static_cast<uintptr_t>(report.hwnd));
    g_reportedNotificationCenterKind = report.kind;
    reply[0] = 1;
    replyLength = 1;
  } else {
    TracePipeOutcome(L"request", L"invalid", static_cast<DWORD>(static_cast<unsigned char>(request)));
    return false;
  }
  DWORD sentBytes = 0;
  DWORD writeError = 0;
  const PipeIoStatus writeStatus = WritePipeAll(pipe, reply, replyLength, ov, stopEvent,
                                                kPipeWriteTimeoutMs, &sentBytes, &writeError);
  if (writeStatus != PipeIoStatus::Ok) {
    TracePipeOutcome(L"write-reply", writeStatus == PipeIoStatus::Timeout ? L"timeout"
                    : writeStatus == PipeIoStatus::Stopped ? L"stopped"
                    : writeStatus == PipeIoStatus::Eof ? L"eof" : L"error", writeError);
    return false;
  }
  sent = sentBytes == replyLength;
  if (sent) {
    // A tiny reply still sits in the outbound buffer. DisconnectNamedPipe discards unread data,
    // and FlushFileBuffers has no timeout on an uncooperative peer. Waiting for the one-shot
    // client to read and close is bounded, keeps the reply deliverable, and lets an unresponsive
    // peer be cancelled through the same OVERLAPPED stop path.
    const ULONGLONG deadline = GetTickCount64() + kPipeWriteTimeoutMs;
    char unexpected = 0;
    DWORD ignoredGot = 0;
    DWORD drainError = 0;
    PipeIoStatus drain = PipeIoStatus::Timeout;
    while (GetTickCount64() < deadline) {
      const DWORD remaining = static_cast<DWORD>(deadline - GetTickCount64());
      drain = ReadPipeExact(pipe, &unexpected, 1, ov, stopEvent, remaining, &ignoredGot, &drainError);
      if (drain == PipeIoStatus::Ok) continue;
      break;
    }
    if (drain == PipeIoStatus::Stopped) {
      TracePipeOutcome(L"reply-drain", L"stopped", drainError);
    } else if (drain != PipeIoStatus::Eof) {
      TracePipeOutcome(L"reply-drain", drain == PipeIoStatus::Timeout ? L"timeout" : L"closed",
                       drainError);
    }
  }
  return sent;
}

DWORD WINAPI DockEdgePipeThread(LPVOID) {
  HANDLE stopEvent = g_pipeServerStopEvent;
  if (!stopEvent) return 0;
  while (g_pipeServerRunning.load()) {
    SECURITY_ATTRIBUTES sa{};
    sa.nLength = sizeof(sa);
    PSECURITY_DESCRIPTOR descriptor = nullptr;
    if (!ConvertStringSecurityDescriptorToSecurityDescriptorW(kDockEdgePipeSddl, 1,
                                                              &descriptor, nullptr)) {
      return 0;
    }
    sa.lpSecurityDescriptor = descriptor;
    HANDLE pipe = CreateNamedPipeW(
        kDockEdgePipeName, PIPE_ACCESS_DUPLEX | FILE_FLAG_OVERLAPPED,
        PIPE_TYPE_BYTE | PIPE_READMODE_BYTE | PIPE_WAIT | PIPE_REJECT_REMOTE_CLIENTS,
        PIPE_UNLIMITED_INSTANCES, 64, 64, 0, &sa);
    LocalFree(descriptor);
    if (pipe == INVALID_HANDLE_VALUE) {
      TracePipeOutcome(L"create", L"error", GetLastError());
      return 0;
    }
    {
      static bool traced = false;
      if (!traced) {
        traced = true;
        AppendTextTrace(L"pipe-server: listening");
      }
    }
    g_pipeServerHandle = pipe;
    HANDLE ioEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    if (!ioEvent) {
      TracePipeOutcome(L"create-io-event", L"error", GetLastError());
      CloseHandle(pipe);
      g_pipeServerHandle = nullptr;
      return 0;
    }
    OVERLAPPED ov{};
    ov.hEvent = ioEvent;
    bool connected = false;
    BOOL ok = ConnectNamedPipe(pipe, &ov);
    DWORD connectError = ok ? ERROR_SUCCESS : GetLastError();
    if (ok || connectError == ERROR_PIPE_CONNECTED) {
      connected = true;
    } else if (connectError == ERROR_IO_PENDING) {
      HANDLE handles[2] = {stopEvent, ioEvent};
      const DWORD wait = WaitForMultipleObjects(2, handles, FALSE, INFINITE);
      if (wait == WAIT_OBJECT_0 + 1) {
        DWORD ignored = 0;
        const BOOL result = GetOverlappedResult(pipe, &ov, &ignored, FALSE);
        const DWORD doneError = result ? ERROR_SUCCESS : GetLastError();
        connected = result || doneError == ERROR_PIPE_CONNECTED;
      } else if (wait == WAIT_OBJECT_0) {
        CancelIoEx(pipe, &ov);
        DWORD ignored = 0;
        GetOverlappedResult(pipe, &ov, &ignored, TRUE);
        TracePipeOutcome(L"accept", L"stopped", ERROR_CANCELLED);
      }
    } else {
      TracePipeOutcome(L"accept", L"error", connectError);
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
int QueryDockEdgeFromPipe();
HWND QueryReportedNotificationCenterHwnd();

// Everything that can block lives here, on its own thread: refreshing the dock edge from the pipe,
// enumerating top-level windows and resolving their process names, and asking UI Automation what a
// window contains. The XAML thread only reads the atomics this publishes.
std::atomic<bool> g_flyoutWorkerRunning{false};
std::atomic<HANDLE> g_flyoutWorkerStopEvent{nullptr};
std::atomic<HWND> g_classifiedNotificationCenter{nullptr};

HWND FindNotificationCenterWindow();

DWORD WINAPI FlyoutWorkerThread(LPVOID param) {
  HANDLE stopEvent = static_cast<HANDLE>(param);
  while (g_flyoutWorkerRunning.load()) {
    if (stopEvent) {
      WaitForSingleObject(stopEvent, 500);
    } else {
      Sleep(500);
    }
    if (!g_flyoutWorkerRunning.load()) break;
    // Only the pipe: one connect, one small exchange, on this thread. No window enumeration and no
    // UI Automation - those are what kept ShellExperienceHost's message loop busy and stopped its
    // popups from appearing.
    const int edge = QueryDockEdgeFromPipe();
    if (edge > 0) {
      g_dockEdgeFromPeer = edge;
    }
  }
  return 0;
}

void StartFlyoutWorker() {
  if (!g_PartialMode || g_unloading || g_backgroundWorkersTerminal.load()) return;
  if (g_flyoutWorkerRunning.exchange(true)) return;
  if (g_flyoutWorkerThread.joinable()) g_flyoutWorkerThread.join();
  HANDLE stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
  if (HANDLE oldEv = g_flyoutWorkerStopEvent.exchange(stopEvent, std::memory_order_acq_rel)) {
    CloseHandle(oldEv);
  }
  g_flyoutWorkerThread = std::thread([stopEvent] { FlyoutWorkerThread(stopEvent); });
}

void StartDockEdgePipeServer() {
  if (g_unloading || g_backgroundWorkersTerminal.load()) return;
  if (g_pipeServerRunning.exchange(true)) return;
  // A plain worker thread: it never touches XAML, it only serves a number.
  if (g_dockEdgePipeServerThread.joinable()) g_dockEdgePipeServerThread.join();
  if (!g_pipeServerStopEvent) g_pipeServerStopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
  if (!g_pipeServerStopEvent || !ResetEvent(g_pipeServerStopEvent)) {
    g_pipeServerRunning = false;
    TracePipeOutcome(L"start", L"error-no-stop-event", GetLastError());
    return;
  }
  g_dockEdgePipeServerThread = std::thread([] { DockEdgePipeThread(nullptr); });
}

void SignalFlyoutServicesStop() {
  g_flyoutWorkerRunning = false;
  if (HANDLE ev = g_flyoutWorkerStopEvent.load(std::memory_order_acquire)) {
    SetEvent(ev);
  }
  g_pipeServerRunning = false;
  if (g_pipeServerStopEvent) SetEvent(g_pipeServerStopEvent);
}

void JoinFlyoutServicesForUnload() {
  SignalFlyoutServicesStop();
  if (g_flyoutWorkerThread.joinable()) g_flyoutWorkerThread.join();
  if (HANDLE ev = g_flyoutWorkerStopEvent.exchange(nullptr, std::memory_order_acq_rel)) {
    CloseHandle(ev);
  }
  if (g_dockEdgePipeServerThread.joinable()) {
    g_dockEdgePipeServerThread.join();
  }
  if (g_pipeServerStopEvent) {
    CloseHandle(g_pipeServerStopEvent);
    g_pipeServerStopEvent = nullptr;
  }
  AppendTextTrace(L"unload-clean: flyout worker and pipe server joined");
}

void StopFlyoutServicesForUnload() {
  JoinFlyoutServicesForUnload();
}

// The dock's right edge, resolved the same way everywhere: the value handed over by message,
// then this instance's live value, then the pipe, then the cached setting. Two paths used to
// compute the flyout's x from different sources and with different formulas (the SetWindowPos
// hook centred it over the tray while the sync aligned its right edge), so the window was
// placed twice at different x - that is the jump.
int QueryDockEdgeFromPipe();
HWND QueryReportedNotificationCenterHwnd();
bool ReportFlyoutKind(HWND hWnd, int kind);

int ResolveDockRightEdge() {
  if (g_dockEdgeFromPeer.load() > 0) return g_dockEdgeFromPeer.load();
  if (g_dockRightEdgeForFlyout.load() > 0) return g_dockRightEdgeForFlyout.load();
  // No pipe here on purpose: the worker refreshes g_dockEdgeFromPeer, and this can be called from a
  // SetWindowPos hook on any thread, including the XAML one.
  return -1;
}

// Ask the sandbox which window it identified. Returns null when it has not reported one.
HWND QueryReportedNotificationCenterHwnd() {
  if (OnUiThread()) return nullptr;
  HANDLE pipe = CreateFileW(kDockEdgePipeName, GENERIC_READ | GENERIC_WRITE, 0, nullptr,
                            OPEN_EXISTING, 0, nullptr);
  if (pipe == INVALID_HANDLE_VALUE) return nullptr;
  DWORD mode = PIPE_READMODE_MESSAGE;
  SetNamedPipeHandleState(pipe, &mode, nullptr, nullptr);
  char request = 2;
  DWORD written = 0;
  uint64_t reported = 0;
  DWORD read = 0;
  HWND result = nullptr;
  if (WriteFile(pipe, &request, 1, &written, nullptr) &&
      ReadFile(pipe, &reported, sizeof(reported), &read, nullptr) &&
      read == sizeof(reported) && reported) {
    result = reinterpret_cast<HWND>(static_cast<uintptr_t>(reported));
  }
  CloseHandle(pipe);
  return result;
}

// Report what a window is, from the process that owns it.
bool ReportFlyoutKind(HWND hWnd, int kind) {
  if (OnUiThread()) return false;
  HANDLE pipe = CreateFileW(kDockEdgePipeName, GENERIC_READ | GENERIC_WRITE, 0, nullptr,
                            OPEN_EXISTING, 0, nullptr);
  if (pipe == INVALID_HANDLE_VALUE) return false;
  DWORD mode = PIPE_READMODE_MESSAGE;
  SetNamedPipeHandleState(pipe, &mode, nullptr, nullptr);
  struct Report {
    uint64_t hwnd;
    int32_t kind;
  } report{static_cast<uint64_t>(reinterpret_cast<uintptr_t>(hWnd)), kind};
  char request = 3;
  DWORD written = 0;
  bool ok = false;
  if (WriteFile(pipe, &request, 1, &written, nullptr) &&
      WriteFile(pipe, &report, sizeof(report), &written, nullptr)) {
    char ack = 0;
    DWORD read = 0;
    ok = ReadFile(pipe, &ack, 1, &read, nullptr) && ack == 1;
  }
  CloseHandle(pipe);
  return ok;
}

int QueryDockEdgeFromPipe() {
  if (OnUiThread()) return -1;  // never block the XAML thread on pipe I/O
  HANDLE pipe = CreateFileW(kDockEdgePipeName, GENERIC_READ | GENERIC_WRITE, 0, nullptr,
                            OPEN_EXISTING, 0, nullptr);
  if (pipe == INVALID_HANDLE_VALUE) return -1;
  int edge = -1;
  DWORD mode = PIPE_READMODE_MESSAGE;
  SetNamedPipeHandleState(pipe, &mode, nullptr, nullptr);
  char request = 0;
  DWORD written = 0;
  if (WriteFile(pipe, &request, 1, &written, nullptr)) {
    DWORD read = 0;
    if (ReadFile(pipe, &edge, sizeof(edge), &read, nullptr) && read == sizeof(edge)) {
      // got it
    } else {
      edge = -1;
    }
  }
  CloseHandle(pipe);
  return edge;
}

namespace coro {

struct Task {
  struct promise_type {
    Task get_return_object() { return {}; }
    std::suspend_never initial_suspend() noexcept { return {}; }
    std::suspend_never final_suspend() noexcept { return {}; }
    void return_void() {}
    void unhandled_exception() {
      Wh_Log(L"coro: unhandled exception, coroutine aborted");
    }
  };
};

struct Scheduler {
  struct Waiter {
    std::coroutine_handle<> handle;
    std::function<bool()> ready;
    int64_t deadline;
  };

  winrt::Windows::System::DispatcherQueueTimer timer{nullptr};
  winrt::event_token tickToken{};
  std::vector<Waiter> waiters;
  bool ticking = false;

  bool ensureTimer() {
    if (timer) return true;
    auto queue = winrt::Windows::System::DispatcherQueue::GetForCurrentThread();
    if (!queue) return false;
    timer = queue.CreateTimer();
    timer.Interval(std::chrono::milliseconds(16));
    timer.IsRepeating(true);
    tickToken = timer.Tick([this](auto const&, auto const&) { tick(); });
    timer.Start();
    return true;
  }

  void wait(std::coroutine_handle<> handle, std::function<bool()> ready, int64_t ms) {
    if (!ensureTimer()) {
      // Never resume here: a failed wait that resumes immediately turns the caller into
      // a busy loop. Dropping the wait is safe - the next request re-arms the loop.
      Wh_Log(L"coro: no dispatcher queue on this thread; wait dropped");
      return;
    }
    waiters.push_back({handle, std::move(ready), NowMs() + ms});
    if (!ticking) timer.Start();
  }

  void tick() {
    if (waiters.empty()) {
      timer.Stop();
      return;
    }
    const int64_t now = NowMs();
    std::vector<std::coroutine_handle<>> due;
    // Collect first, then resume: a resumed coroutine may register new waiters, which
    // would invalidate an iterator over this vector.
    for (auto it = waiters.begin(); it != waiters.end();) {
      if (it->ready() || now >= it->deadline) {
        due.push_back(it->handle);
        it = waiters.erase(it);
      } else {
        ++it;
      }
    }
    ticking = true;
    for (auto handle : due) handle.resume();
    ticking = false;
    if (waiters.empty()) timer.Stop();
  }

  void stop() {
    if (timer) {
      try {
        timer.Stop();
      } catch (winrt::hresult_error const& e) {
        wchar_t line[192];
        swprintf_s(line, L"unload-clean: scheduler timer.Stop hr=0x%08X no-throw continue",
                   static_cast<unsigned>(e.code().value));
        AppendTextTrace(line);
      } catch (...) {
        AppendTextTrace(L"unload-clean: scheduler timer.Stop exception no-throw continue");
      }
      try {
        if (tickToken) timer.Tick(tickToken);
      } catch (winrt::hresult_error const& e) {
        wchar_t line[192];
        swprintf_s(line, L"unload-clean: scheduler Tick detach hr=0x%08X no-throw continue",
                   static_cast<unsigned>(e.code().value));
        AppendTextTrace(line);
      } catch (...) {
        AppendTextTrace(L"unload-clean: scheduler Tick detach exception no-throw continue");
      }
      tickToken = {};
      timer = nullptr;
    }
    waiters.clear();
  }
};

Scheduler& scheduler() {
  static Scheduler instance;
  return instance;
}

struct WaitAwaiter {
  std::function<bool()> ready;
  int64_t ms;
  bool await_ready() { return ready(); }
  void await_suspend(std::coroutine_handle<> handle) {
    scheduler().wait(handle, ready, ms);
  }
  void await_resume() {}
};

WaitAwaiter until(std::function<bool()> ready, int64_t ms) {
  return WaitAwaiter{std::move(ready), ms};
}

WaitAwaiter delay(int64_t ms) {
  return WaitAwaiter{[] { return false; }, ms};
}

}  // namespace coro

std::atomic<bool> g_applyRequested{false};

// Verify where the visuals actually ended up, not just what was asked for: the model
// and the rendered result diverged and nothing in the trace showed it, because only the
// requested targets were logged.
// The background geometry as it was last created, so the settled check can read what it actually
// ended up as. The pill is drawn from this object, and a model/pill mismatch lives here rather than
// in the XAML elements the settled line already covers.
winrt::Windows::UI::Composition::CompositionRoundedRectangleGeometry g_lastRoundedRect{nullptr};
// The shape visual that paints the border of the pill. It is a different object from the rounded
// rect used as the clip, so both have to be read: a mismatch between the model and what the user
// sees lives in one of them.
winrt::Windows::UI::Composition::Visual g_lastBackgroundShape{nullptr};
winrt::weak_ref<FrameworkElement> g_lastXamlRootContent;
// The XAML root of the last apply: the cluster loop turns the start button into root space with it.
// The tray's measured content width, the width the layout reserved for it, and the width the tray
// actually renders. A tray that sticks out of the dock means the first two disagree with the third.
std::atomic<double> g_lastTrayContentWidth{0};
std::atomic<double> g_lastTrayWidthReserved{0};


coro::Task flyoutWatch() {
  if constexpr (!kMoveFlyoutFromExplorer) {
    co_return;
  }
  for (;;) {
    // Fast while nothing is known: the point is to reach the owning process before its opening
    // animation has played, and that animation is shorter than 300 ms.
    co_await coro::delay(g_notificationCenterWnd ? 300 : 50);
    if (g_unloading) co_return;
    if (!g_notificationCenterWnd) {
      g_notificationCenterWnd = FindNotificationCenterWindow();
    }
    if (!g_controlCenterWnd) {
      g_controlCenterWnd = FindControlCenterWindow();
    }
    AppendApplyTrace(L"flyout-watch", g_notificationCenterWnd ? 1.0 : 0.0,
                     g_notificationCenterWnd && IsWindowVisible(g_notificationCenterWnd) ? 1 : 0,
                     g_controlCenterWnd ? 1.0 : 0.0, 0.0, 0.0, 0.0, 0.0);
    if (g_notificationCenterWnd && IsWindowVisible(g_notificationCenterWnd)) {
      // Hand the value over first: the owning process positions the window on its own arrange,
      // and if it already knows the edge the popup animation ends in the right place instead of
      // being moved afterwards.
      if (g_dockRightEdgeForFlyout.load() > 0) {
        PostMessage(g_notificationCenterWnd, kDockEdgeMessage,
                    static_cast<WPARAM>(g_dockRightEdgeForFlyout.load()), 0);
      }
      SyncNotificationCenterWindowPosition(false);
    }
    if (g_controlCenterWnd && IsWindowVisible(g_controlCenterWnd)) {
      SyncControlCenterWindowPosition(false);
    }
  }
}

coro::Task applyLoop() {
  for (;;) {
    // Semaphore-style wait: the scheduler polls every 16 ms and resumes the moment a
    // request arrives, so nothing sits through a fixed delay. The predicate only *checks*
    // the flag - the wait also resumes on its timeout, and consuming the flag there would
    // make the loop apply once a second for no reason.
    co_await coro::until([] { return g_applyRequested.load(); }, 1000);
    if (g_unloading) co_return;
    if (!g_applyRequested.exchange(false)) {
      continue;  // woke on the timeout, not on a request: nothing changed
    }
    // Opening or closing a program fires a burst of requests. Coalesce the burst by
    // waiting until they stop arriving, then apply once: this is what keeps the loop
    // responsive instead of sitting in a long cooldown while the queue grows.
    while (g_applyRequested.exchange(false)) {
      co_await coro::delay(60);
      if (g_unloading) co_return;
    }
    AppendApplyTrace(L"coro-apply", 0.0, 0, 0.0, 0.0, 0.0, 0.0, 0.0);
    // 50 ms, not the old low-priority 700 ms: the dock follows the button set instead of
    // arriving after the user has stopped looking.
    ApplySettingsDebounced(50);
    // No fixed cooldown. The wait at the top of the loop is signal-driven - the
    // scheduler resumes it on the next 16 ms tick after a request arrives - so a fixed
    // delay here only made every later change queue up behind it.
  }
}

std::atomic<bool> g_resetFlagThreadStop{false};
std::atomic<HANDLE> g_resetFlagStopEvent{nullptr};
std::thread g_resetFlagThread;
void ResetFlagAfterDelay(HANDLE stopEvent) {
  // The flag has to clear, unconditionally: while it stays set every later request
  // is dropped, and the dock stops re-laying out altogether. The old version only
  // cleared it when `now - set_time >= 1400` held, which a sleep(1400) that actually
  // woke a millisecond early never satisfied - so one unlucky wake froze the layout
  // at whatever it was, and new taskbar buttons no longer widened the dock.
  while (!g_resetFlagThreadStop.load()) {
    if (!g_scheduled_low_priority_update) return;
    const int64_t elapsed = NowMs() - g_update_flag_set_time_ms.load();
    if (elapsed >= 1400) {
      g_scheduled_low_priority_update = false;
      return;
    }
    const DWORD waitMs = static_cast<DWORD>(1400 - elapsed);
    if (stopEvent) {
      WaitForSingleObject(stopEvent, waitMs);
    } else {
      std::this_thread::sleep_for(
          std::chrono::milliseconds(waitMs < 50 ? waitMs : 50));
    }
  }
}
void SignalResetFlagThreadStop() {
  g_resetFlagThreadStop = true;
  if (HANDLE ev = g_resetFlagStopEvent.load(std::memory_order_acquire)) {
    SetEvent(ev);
  }
}
void JoinResetFlagThread() {
  SignalResetFlagThreadStop();
  if (g_resetFlagThread.joinable()) g_resetFlagThread.join();
  if (HANDLE ev = g_resetFlagStopEvent.exchange(nullptr, std::memory_order_acq_rel)) {
    CloseHandle(ev);
  }
  g_scheduled_low_priority_update = false;
}
void StopResetFlagThread() {
  JoinResetFlagThread();
}
void ApplySettingsFromTaskbarThreadIfRequired() {
  if (g_unloading || g_backgroundWorkersTerminal.load()) return;
  AppendTextTrace(L"apply-thread: entry");
  // The coroutine loop must be created on a thread that owns a dispatcher queue; the
  // taskbar hooks can call this from other threads, where it would never tick.
  if (!winrt::Windows::System::DispatcherQueue::GetForCurrentThread()) {
    if (!g_scheduled_low_priority_update) {
      g_scheduled_low_priority_update = true;
      g_update_flag_set_time_ms = NowMs();
      JoinResetFlagThread();
      g_resetFlagThreadStop = false;
      HANDLE stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
      g_resetFlagStopEvent.store(stopEvent, std::memory_order_release);
      g_resetFlagThread = std::thread([stopEvent] { ResetFlagAfterDelay(stopEvent); });
      ApplySettingsDebounced(-1);
    }
    return;
  }
  static bool loopStarted = false;
  if (!loopStarted) {
    loopStarted = true;
    applyLoop();
    flyoutWatch();
    AppendApplyTrace(L"coro-start", 0.0, 0, 0.0, 0.0, 0.0, 0.0, 0.0);
  }
  g_applyRequested = true;
}
void SetDividerForElement(FrameworkElement const& element, float const& panelHeight, bool dividerVisible, bool dividerShouldBeOnLeft = g_settings.userDefinedDividerLeftAligned) {
  if (!element) return;
  if (panelHeight <= 0.0f) return;
  auto visual = winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::GetElementVisual(element);
  if (!visual) return;
  auto compositor = visual.Compositor();
  if (!compositor) return;
  auto shapeVisual = compositor.CreateShapeVisual();
  if (!shapeVisual) return;
  const std::wstring dividerKey = UndoKey(winrt::get_abi(element), L"dividerChildVisual");
  if (g_undoKeys.insert(dividerKey).second) {
    auto originalChild = winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::
        GetElementChildVisual(element);
    g_undoLog.emplace_back(dividerKey, [element, originalChild] {
      AppendTextTrace(L"undo-restore-detail: divider child visual -> original object");
      winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::
          SetElementChildVisual(element, originalChild);
    });
  }
  dividerVisible = dividerVisible && !g_unloading;
  if (dividerVisible) {
    auto lineGeometry = compositor.CreateLineGeometry();
    if (!lineGeometry) return;
    auto lineShape = compositor.CreateSpriteShape(lineGeometry);
    if (!lineShape) return;
    float borderThicknessFloat = static_cast<float>(g_settings.userDefinedAppsDividerThickness) * 2.0f;
    float scaledHeight = panelHeight * g_settings.userDefinedAppsDividerVerticalScale;
    float yOffset = (panelHeight - scaledHeight) * 0.5f;
    auto size = visual.Size();
    float xOffset = (dividerShouldBeOnLeft) ? 0.0f : (size.x - borderThicknessFloat / 2.0f);
    shapeVisual.Size({borderThicknessFloat, scaledHeight});
    shapeVisual.Offset({xOffset, yOffset, 0.0f});
    lineGeometry.Start({0.0f, 0.0f});
    lineGeometry.End({0.0f, scaledHeight});
    winrt::Windows::UI::Color borderColor = {g_settings.userDefinedTaskbarBorderOpacity, static_cast<BYTE>(g_settings.borderColorR), static_cast<BYTE>(g_settings.borderColorG), static_cast<BYTE>(g_settings.borderColorB)};
    auto strokeBrush = compositor.CreateColorBrush(borderColor);
    if (!strokeBrush) return;
    lineShape.StrokeBrush(strokeBrush);
    lineShape.StrokeThickness(borderThicknessFloat);
    shapeVisual.Shapes().Append(lineShape);
  }
  winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::SetElementChildVisual(element, shapeVisual);
}
void ChangeControlCenterIconSize(FrameworkElement const& systemTrayFrameGrid) {
  if (!g_settings.userDefinedStyleTrayArea) return;
  if (auto ControlCenterButton = FindChildByName(systemTrayFrameGrid, L"ControlCenterButton")) {
    if (auto innerGrid = FindChildByClassName(ControlCenterButton, L"Windows.UI.Xaml.Controls.Grid")) {
      if (auto ContentPresenter = FindChildByName(innerGrid, L"ContentPresenter")) {
        if (auto innerItemPresenter = FindChildByClassName(ContentPresenter, L"Windows.UI.Xaml.Controls.ItemsPresenter")) {
          if (auto innerStackPanel = FindChildByClassName(innerItemPresenter, L"Windows.UI.Xaml.Controls.StackPanel")) {
            auto userDefinedTrayIconSizeStr = std::to_wstring(g_settings.userDefinedTrayIconSize);
            int childCount = Media::VisualTreeHelper::GetChildrenCount(innerStackPanel);
            for (int i = 0; i < childCount; ++i) {
              auto child = Media::VisualTreeHelper::GetChild(innerStackPanel, i).try_as<FrameworkElement>();
              if (!child) continue;
              auto SystemTrayIcon = FindChildByName(child, L"SystemTrayIcon");
              if (!SystemTrayIcon) continue;
              auto ContainerGrid = FindChildByName(SystemTrayIcon, L"ContainerGrid");
              if (!ContainerGrid) continue;
              auto ContentGrid = FindChildByName(ContainerGrid, L"ContentGrid");
              if (!ContentGrid) continue;
              auto TextIconContent = FindChildByClassName(ContentGrid, L"SystemTray.TextIconContent");
              if (!TextIconContent) continue;
              auto ContainerGridInner = FindChildByName(TextIconContent, L"ContainerGrid");
              if (!ContainerGridInner) continue;
              if (auto Layer = FindChildByName(ContainerGridInner, L"Underlay")) {
                if (auto InnerTextBlock = FindChildByName(Layer, L"InnerTextBlock")) {
                  ClearStringOnUndoOnce(InnerTextBlock, L"Windows.UI.Xaml.Controls.TextBlock", L"FontSize", false);
                  SetElementPropertyFromString(InnerTextBlock, L"Windows.UI.Xaml.Controls.TextBlock", L"FontSize", userDefinedTrayIconSizeStr);
                }
              }
              if (auto Layer = FindChildByName(ContainerGridInner, L"Base")) {
                if (auto InnerTextBlock = FindChildByName(Layer, L"InnerTextBlock")) {
                  ClearStringOnUndoOnce(InnerTextBlock, L"Windows.UI.Xaml.Controls.TextBlock", L"FontSize", false);
                  SetElementPropertyFromString(InnerTextBlock, L"Windows.UI.Xaml.Controls.TextBlock", L"FontSize", userDefinedTrayIconSizeStr);
                }
              }
              if (auto Layer = FindChildByName(ContainerGridInner, L"AccentOverlay")) {
                if (auto InnerTextBlock = FindChildByName(Layer, L"InnerTextBlock")) {
                  ClearStringOnUndoOnce(InnerTextBlock, L"Windows.UI.Xaml.Controls.TextBlock", L"FontSize", false);
                  SetElementPropertyFromString(InnerTextBlock, L"Windows.UI.Xaml.Controls.TextBlock", L"FontSize", userDefinedTrayIconSizeStr);
                }
              }
            }
          }
        }
      }
    }
  }
}
void ProcessStackPanelChildren(FrameworkElement const& stackPanel, float const& panelHeight) {
  if (!g_settings.userDefinedStyleTrayArea) return;
  auto userDefinedTaskButtonCornerRadius = std::to_wstring(g_settings.userDefinedTaskButtonCornerRadius);
  int childCount = Media::VisualTreeHelper::GetChildrenCount(stackPanel);
  for (int i = 0; i < childCount; ++i) {
    auto child = Media::VisualTreeHelper::GetChild(stackPanel, i).try_as<FrameworkElement>();
    if (!child) continue;
    auto notifyItemIcon = FindChildByName(child, L"NotifyItemIcon");
    if (!notifyItemIcon) continue;
    auto containerGrid = FindChildByName(notifyItemIcon, L"ContainerGrid");
    if (!containerGrid) continue;
    auto innerContentPresenter = FindChildByName(containerGrid, L"ContentPresenter");
    if (!innerContentPresenter) continue;
    auto contentGrid = FindChildByName(innerContentPresenter, L"ContentGrid");
    if (!contentGrid) continue;
    auto imageIconContent = FindChildByClassName(contentGrid, L"SystemTray.ImageIconContent");
    if (!imageIconContent) continue;
    auto innerContainerGrid = FindChildByName(imageIconContent, L"ContainerGrid");
    if (!innerContainerGrid) continue;
    auto image = FindChildByClassName(innerContainerGrid, L"Windows.UI.Xaml.Controls.Image");
    if (!image) continue;
    auto imageCtrl = image.try_as<winrt::Windows::UI::Xaml::Controls::Image>();
    if (!imageCtrl) continue;
    if (g_settings.userDefinedStyleTrayArea) {
      ClearDpOnUndoOnce(child, winrt::Windows::UI::Xaml::FrameworkElement::WidthProperty(), L"Width");
      ClearDpOnUndoOnce(child, winrt::Windows::UI::Xaml::FrameworkElement::HeightProperty(), L"Height");
      ClearStringOnUndoOnce(containerGrid, L"Windows.UI.Xaml.Controls.Grid", L"CornerRadius", false);
      ClearDpOnUndoOnce(imageCtrl, winrt::Windows::UI::Xaml::FrameworkElement::WidthProperty(), L"Width");
      ClearDpOnUndoOnce(imageCtrl, winrt::Windows::UI::Xaml::FrameworkElement::HeightProperty(), L"Height");
      child.Width(g_settings.userDefinedTrayButtonSize);
      child.Height(g_settings.userDefinedTaskbarHeight);
      SetElementPropertyFromString(containerGrid, L"Windows.UI.Xaml.Controls.Grid", L"CornerRadius", userDefinedTaskButtonCornerRadius);
      image.Width(g_settings.userDefinedTrayIconSize);
      image.Height(g_settings.userDefinedTrayIconSize);
    }
  }
}
void StyleNativeDividerElement(winrt::Windows::UI::Xaml::FrameworkElement const& element) {
  if (!element) return;
  using namespace winrt::Windows::UI::Xaml::Hosting;
  using namespace winrt::Windows::Foundation::Numerics;
  ClearDpOnUndoOnce(element, winrt::Windows::UI::Xaml::UIElement::OpacityProperty(), L"Opacity");
  ClearDpOnUndoOnce(element, winrt::Windows::UI::Xaml::FrameworkElement::WidthProperty(), L"Width");
  element.Opacity(g_unloading ? 1.0f : std::min(1.0f, static_cast<float>(g_settings.userDefinedTaskbarBorderOpacity / 255.0f)));
  element.Width(std::max(0.0, g_settings.userDefinedAppsDividerThickness * 0.99));
  if (auto visual = ElementCompositionPreview::GetElementVisual(element)) {
    if (auto compositor = visual.Compositor()) {
      const auto originalCenter = visual.CenterPoint();
      const auto originalScale = visual.Scale();
      const std::wstring key = UndoKey(winrt::get_abi(element), L"dividerCenterScale");
      if (g_undoKeys.insert(key).second) {
        g_undoLog.emplace_back(key, [visual, originalCenter, originalScale] {
          visual.StopAnimation(L"CenterPoint");
          visual.CenterPoint(originalCenter);
          visual.StopAnimation(L"Scale");
          visual.Scale(originalScale);
        });
      }
      visual.CenterPoint({0.0f, static_cast<float>(element.ActualHeight()) / 2.0f, 0.0f});
      visual.Scale({1.0f, g_unloading ? 1.0f : g_settings.userDefinedAppsDividerVerticalScale, 1.0f});
    }
  }
  PCWSTR hex = Wh_GetStringSetting(L"TaskbarBorderColorHex");
  PCWSTR originalHex = hex;
  if (!hex || *hex == L'\0') {
    hex = L"#ffffff";
    originalHex = nullptr;
  }
  if (*hex == L'#') ++hex;
  std::wstring fillBrush = L"<SolidColorBrush Color=\"#" + std::wstring(hex) + L"\"/>";
  if (auto rectangle = element.try_as<winrt::Windows::UI::Xaml::Shapes::Rectangle>()) {
    const std::wstring brushKey = UndoKey(winrt::get_abi(element), L"FillBrush");
    if (g_undoKeys.insert(brushKey).second) {
      auto originalBrush = rectangle.Fill();
      g_undoLog.emplace_back(brushKey, [rectangle, originalBrush] { rectangle.Fill(originalBrush); });
    }
  }
  SetElementPropertyFromString(element, L"Windows.UI.Xaml.Shapes.Rectangle", L"Fill", fillBrush.c_str(), true);
  if (originalHex) {
    Wh_FreeStringSetting(originalHex);
  }
}
// Breadth-first search for a descendant with that class. FindChildByClassName only looks at direct
// children, and on this shell the system tray sits four levels down
// (TaskbarFrameRepeater -> TaskbarExtensionElement -> ContentPresenter -> SystemTrayFrame), so the
// direct look-up found nothing and every apply bailed with "no trayFrame".
FrameworkElement FindDescendantByClassName(FrameworkElement root, PCWSTR className,
                                           int maxDepth = 8) {
  if (!root) return nullptr;
  struct Pending {
    FrameworkElement element;
    int depth;
  };
  std::vector<Pending> queue{{root, 0}};
  for (std::size_t head = 0; head < queue.size(); ++head) {
    const Pending current = queue[head];
    const int count = Media::VisualTreeHelper::GetChildrenCount(current.element);
    for (int i = 0; i < count; i++) {
      auto child = Media::VisualTreeHelper::GetChild(current.element, i)
                       .try_as<FrameworkElement>();
      if (!child) continue;
      if (winrt::get_class_name(child) == className) {
        return child;
      }
      if (current.depth + 1 < maxDepth) {
        queue.push_back({child, current.depth + 1});
      }
    }
  }
  return nullptr;
}

// True when `descendant` sits inside `ancestor` (the element itself counts).
bool IsDescendantOf(FrameworkElement descendant, FrameworkElement ancestor) {
  for (FrameworkElement element = descendant; element;
       element = Media::VisualTreeHelper::GetParent(element)
                     .try_as<FrameworkElement>()) {
    if (element == ancestor) return true;
  }
  return false;
}

// Which repeater children belong to the cluster (card 69). This is the membership rule the cluster
// span is measured over, and the per-child paint takeover in DriveClusterChildren has to drive
// exactly the same children: a member left to the shell's own 333 ms implicit Offset animation
// drifts against the cluster while our clock runs. On 26200 that member is the search button, a
// Taskbar.TaskbarExtensionElement - the same class as the tray's repeater host, so picking members
// by class would drive the tray and fight its translation.
//
// paintLeft / paintTop are the child's position inside its parent (the measurement passes the
// TransformToVisual bounds, the takeover the composition-free ActualOffset); they only drop
// recycled views and collapsed children.
bool IsClusterContentChild(FrameworkElement child, double paintLeft, double paintTop,
                           FrameworkElement widgetButton, FrameworkElement excludeIfContains,
                           FrameworkElement excludeIfEquals) {
  if (!child) return false;
  if (widgetButton && child == widgetButton) return false;
  // A detached start button gets its own section, so it is not part of the span.
  if (excludeIfEquals && child == excludeIfEquals) return false;
  // The tray's repeater host contains the tray frame; testing containment instead of the item's
  // class or index keeps it out whatever the shell puts around the tray.
  if (excludeIfContains && IsDescendantOf(excludeIfContains, child)) return false;
  if (paintLeft < -1000.0 || paintTop < -1000.0) return false;
  double width = 0.0;
  try {
    width = static_cast<double>(child.ActualWidth());
  } catch (...) {
    return false;
  }
  if (width <= 0.0) return false;
  // The widget button is its own section; recognized by class so the measurement path, which has
  // no element reference, applies the same rule.
  try {
    return winrt::get_class_name(child) != L"Taskbar.AugmentedEntryPointButton";
  } catch (...) {
    return false;
  }
}

double CalculateValidChildrenWidth(FrameworkElement element, int& childrenCount,
                                    TaskbarState& state,
                                    FrameworkElement excludeIfContains = nullptr,
                                    FrameworkElement excludeIfEquals = nullptr,
                                    bool styleChildren = true,
                                    FrameworkElement* clusterTailElement = nullptr) {
  if (!element) return 0.0;
  const float tbHeightFloat = static_cast<float>(g_settings.userDefinedTaskbarHeight);
  auto userDefinedTaskButtonCornerRadius =
      std::to_wstring(g_settings.userDefinedTaskButtonCornerRadius);
  auto userDefinedTaskbarIconSize =
      std::to_wstring(g_settings.userDefinedTaskbarIconSize);

  // Two passes on purpose. The old version measured and restyled in the same loop, so the
  // widths it summed already reflected the MinWidth it had just written, and a button
  // collapsed by the crowding logic changed the total by a whole button (353 <-> 309)
  // between applies. Measuring first keeps the number independent of the styling.
  struct Item {
    FrameworkElement child{nullptr};
    winrt::Windows::Foundation::Rect rect{};
    winrt::hstring className{};
  };
  std::vector<Item> items;

  const int tentative = Media::VisualTreeHelper::GetChildrenCount(element);
  for (int i = 0; i < tentative; i++) {
    auto child = Media::VisualTreeHelper::GetChild(element, i).try_as<FrameworkElement>();
    if (!child) {
      Wh_Log(L"Failed to get child %d of %d", i + 1, tentative);
      continue;
    }
    auto rect = child.TransformToVisual(element)
                    .TransformBounds(winrt::Windows::Foundation::Rect(
                        0, 0, child.ActualWidth(), child.ActualHeight()));
    // Exclude recycled views, but not the buttons this mod moved: the dock offsets put
    // ordinary buttons at a negative x, and dropping those made the measured cluster far
    // too narrow, which placed the widget and the tray from wrong numbers.
    if (rect.X < -1000 || rect.Y < -1000 || child.ActualWidth() <= 0) {
      continue;
    }
    auto className = winrt::get_class_name(child);
    if (className == L"Taskbar.ExperienceToggleButton") {
      if (auto togglePanel = FindChildByName(child, L"ExperienceToggleButtonRootPanel")
                                 .try_as<Controls::Grid>()) {
        const double panelWidth = togglePanel.Width();
        if (panelWidth > 0) {
          const bool isStartButton =
              winrt::Windows::UI::Xaml::Automation::AutomationProperties::GetAutomationId(child) ==
              L"StartButton";
          // Upstream's dynamic-scaling unload guard leaves the customized 48-dip button extent
          // on these two shell-owned panels. Its own native baseline is the 44-dip medium
          // extent plus padding and the start-button correction (-3, others -4). The padding is
          // read at undo time: the first startup pass can still expose the shell's transient
          // pre-template padding, which must not become the restored width.
          RecordUndo(UndoKey(winrt::get_abi(togglePanel), L"nativeTogglePanelWidth"),
                     [togglePanel, isStartButton] {
                       // Measured native taskbar baseline (no mod): the Start button panel and the
                       // mirrored second toggle are 45 and 44 dip at native 48-dip taskbar height.
                       // Do not derive these from undo-time padding: the shell is mid-relayout and
                       // still exposes transient template padding there.
                       double nativeWidth = static_cast<double>(g_originalTaskbarHeight) +
                                            (isStartButton ? -3.0 : -4.0);
                       const auto pad = togglePanel.Padding();
                       togglePanel.Width(nativeWidth);
                       wchar_t line[240];
                       swprintf_s(line,
                                  L"undo-restore-detail: togglePanel isStart=%d pad=(%.1f,%.1f,%.1f,%.1f) set=%.1f readback=%.1f",
                                  isStartButton ? 1 : 0, static_cast<double>(pad.Left),
                                  static_cast<double>(pad.Top), static_cast<double>(pad.Right),
                                  static_cast<double>(pad.Bottom), nativeWidth,
                                  static_cast<double>(togglePanel.Width()));
                       AppendTextTrace(line);
                     });
        }
      }
    }
    // The widget button is excluded from the cluster width, and its margins are left
    // alone on purpose: zeroing them made the shell and the mod take turns writing the
    // host's layout, so every measurement caught a different value. IsClusterContentChild is the
    // one membership rule: the tray's repeater host and a start button with its own section are
    // excluded there too, and DriveClusterChildren drives exactly this set.
    if (!IsClusterContentChild(child, rect.X, rect.Y, nullptr, excludeIfContains,
                               excludeIfEquals)) {
      continue;
    }
    items.push_back(Item{child, rect, className});
  }

  // The cluster's extent is the span its buttons occupy, not the sum of their widths:
  // summing ignored the gaps and overlaps between them and made the value jump whenever
  // a child was skipped.
  //
  // It has to be the span of the *contiguous* group, though. While the shell rebuilds the taskbar -
  // which it does on every WidgetLeftmost switch - a child can still report its old, unarranged
  // offset (0, or the previous mode's position). Taking the minimum and maximum over all children
  // then measured from that outlier to the real cluster and reported 966.5 instead of 397, i.e. the
  // dock was told to be nearly as wide as the taskbar and the pill flashed across the screen. Split
  // the children into runs where a hole is wider than a button, and keep the widest run: that is
  // the cluster the user can see.
  std::vector<Item const*> ordered;
  ordered.reserve(items.size());
  for (const auto& item : items) {
    ordered.push_back(&item);
  }
  std::sort(ordered.begin(), ordered.end(), [](Item const* a, Item const* b) {
    return a->rect.X < b->rect.X;
  });
  bool haveRun = false;
  double widestSpan = 0.0;
  FrameworkElement widestTail{nullptr};
  FrameworkElement runTail{nullptr};
  double runLeft = 0.0;
  double runRight = 0.0;
  for (auto const* item : ordered) {
    const double itemLeft = item->rect.X;
    const double itemRight = item->rect.X + item->rect.Width;
    if (!haveRun) {
      runLeft = itemLeft;
      runRight = itemRight;
      runTail = item->child;
      haveRun = true;
      continue;
    }
    // A hole wider than the button about to be placed means a new run starts here.
    if (itemLeft - runRight > item->rect.Width) {
      if (runRight - runLeft > widestSpan) {
        widestSpan = runRight - runLeft;
        widestTail = runTail;
      }
      runLeft = itemLeft;
      runRight = itemRight;
      runTail = item->child;
    } else {
      runRight = std::max(runRight, itemRight);
      runTail = item->child;
    }
  }
  if (haveRun && runRight - runLeft > widestSpan) {
    widestSpan = runRight - runLeft;
    widestTail = runTail;
  }
  if (clusterTailElement) {
    *clusterTailElement = widestTail;
  }
  // The island's width is the SUM of the buttons' widths, not the span they occupy. A span includes
  // the gaps the shell leaves while it inserts or removes a button, and those gaps make the width
  // overshoot and bounce back - reference/ilo.wh.cpp:21828-21831 carries the same measurement for
  // the same reason, and its dock does not oscillate on open/close. The span is still computed above
  // to pick the contiguous run and its tail, which the tray anchor needs.
  // ActualWidth, not the transformed rect: the shell animates the buttons' paint, and its last frame
  // moved the transformed sum by two dips after the slide had started, which showed up as the pill
  // turning around at the end (727 -> 729 on a 737-wide dock). The layout width is the settled value.
  double sumWidth = 0.0;
  for (auto const* item : ordered) {
    sumWidth += static_cast<double>(item->child.ActualWidth());
  }

  if (!styleChildren) {
    // Follow passes only need the measurement: restyling 60 times a second would rewrite MinWidth
    // on every button on every frame and fight the shell's own animation.
    childrenCount = static_cast<int>(items.size());
    return sumWidth;
  }

  for (const auto& item : items) {
    const auto& child = item.child;
    const auto& rect = item.rect;
    const auto& className = item.className;
    ClearStringOnUndoOnce(child, std::wstring(className.c_str()), L"CornerRadius", false);
    SetElementPropertyFromString(child, className.c_str(), L"CornerRadius",
                                 userDefinedTaskButtonCornerRadius);
    if (className == L"Taskbar.TaskListButton" ||
        className == L"Taskbar.ExperienceToggleButton" ||
        className == L"Taskbar.OverflowToggleButton") {
      ClearDpOnUndoOnce(child, winrt::Windows::UI::Xaml::FrameworkElement::MinWidthProperty(), L"MinWidth");
      child.MinWidth(g_settings.userDefinedTaskbarButtonSize);
      if (auto innerElementChild = FindChildByClassName(child, L"Taskbar.TaskListButtonPanel")) {
        ClearDpOnUndoOnce(innerElementChild, winrt::Windows::UI::Xaml::FrameworkElement::MinWidthProperty(), L"MinWidth");
        innerElementChild.MinWidth(g_settings.userDefinedTaskbarButtonSize);
      }
    }
    if (className == L"Taskbar.SearchBoxButton") {
      ClearDpOnUndoOnce(child, winrt::Windows::UI::Xaml::FrameworkElement::MinWidthProperty(), L"MinWidth");
      child.MinWidth(g_settings.userDefinedTaskbarButtonSize);
      if (auto innerElementChild = FindChildByClassName(child, L"Taskbar.TaskListButtonPanel")) {
        ClearDpOnUndoOnce(innerElementChild, winrt::Windows::UI::Xaml::FrameworkElement::MinWidthProperty(), L"MinWidth");
        innerElementChild.MinWidth(g_settings.userDefinedTaskbarButtonSize);
      }
    } else if (className == L"Taskbar.ExperienceToggleButton") {
      state.lastStartButtonXActual = rect.X - rect.Width;
    } else if (className == L"Taskbar.TaskListButton") {
      auto innerElementChild = FindChildByClassName(child, L"Taskbar.TaskListLabeledButtonPanel");
      if (innerElementChild) {
        auto iconElementChild = FindChildByName(innerElementChild, L"Icon");
        if (iconElementChild) {
          ClearDpOnUndoOnce(iconElementChild, winrt::Windows::UI::Xaml::FrameworkElement::WidthProperty(), L"Width");
          ClearDpOnUndoOnce(iconElementChild, winrt::Windows::UI::Xaml::FrameworkElement::HeightProperty(), L"Height");
          iconElementChild.Width(g_settings.userDefinedTaskbarIconSize);
          iconElementChild.Height(g_settings.userDefinedTaskbarIconSize);
          auto currentIconAppName = child.GetValue(
              winrt::Windows::UI::Xaml::Automation::AutomationProperties::NameProperty());
          const std::wstring currentIconAppNameStr =
              winrt::unbox_value<winrt::hstring>(currentIconAppName).c_str();
          SetDividerForElement(child, tbHeightFloat, false);
          if (!currentIconAppNameStr.empty()) {
            for (const auto& pat : g_settings.userDefinedDividedAppNames) {
              if (RegexMatchInsensitive(currentIconAppNameStr, pat)) {
                SetDividerForElement(child, tbHeightFloat, true);
                break;
              }
            }
          }
        }
      }
    } else if (className == L"Taskbar.OverflowToggleButton") {
      if (auto OverflowToggleButtonRootPanel =
              FindChildByName(child, L"OverflowToggleButtonRootPanel")) {
        if (auto RightOverflowButtonDivider =
                FindChildByName(OverflowToggleButtonRootPanel, L"RightOverflowButtonDivider")) {
          if (g_settings.userDefinedTrayAreaDivider) {
            ClearDpOnUndoOnce(RightOverflowButtonDivider, winrt::Windows::UI::Xaml::UIElement::OpacityProperty(), L"Opacity");
            RightOverflowButtonDivider.Opacity(0);
          } else {
            StyleNativeDividerElement(RightOverflowButtonDivider);
          }
        }
      }
    }
    if (auto iconPanelElement = FindChildByName(child, L"IconPanel")) {
      if (auto mostRecentlyUsedDivider =
              FindChildByName(iconPanelElement, L"MostRecentlyUsedDivider")) {
        StyleNativeDividerElement(mostRecentlyUsedDivider);
      }
      if (auto progressIndicator = FindChildByName(iconPanelElement, L"ProgressIndicator")) {
        if (auto layoutRoot = FindChildByName(progressIndicator, L"LayoutRoot")) {
          if (auto progressBarRoot = FindChildByName(layoutRoot, L"ProgressBarRoot")) {
            if (auto border = FindChildByClassName(progressBarRoot,
                                                   L"Windows.UI.Xaml.Controls.Border")) {
              if (auto grid = FindChildByClassName(border,
                                                   L"Windows.UI.Xaml.Controls.Grid")) {
                ClearDpOnUndoOnce(grid, winrt::Windows::UI::Xaml::FrameworkElement::HeightProperty(), L"Height");
                grid.Height(3.8);
                if (auto progressBarTrack = FindChildByName(grid, L"ProgressBarTrack")) {
                  ClearDpOnUndoOnce(progressBarTrack, winrt::Windows::UI::Xaml::UIElement::OpacityProperty(), L"Opacity");
                  progressBarTrack.Opacity(0.5);
                }
              }
            }
          }
        }
      } else if (auto runningIndicator = FindChildByName(iconPanelElement, L"RunningIndicator")) {
        ClearDpOnUndoOnce(runningIndicator, winrt::Windows::UI::Xaml::FrameworkElement::HeightProperty(), L"Height");
        ClearDpOnUndoOnce(runningIndicator, winrt::Windows::UI::Xaml::UIElement::OpacityProperty(), L"Opacity");
        runningIndicator.Height(3.5);
        runningIndicator.Opacity(1);
      }
    }
  }

  childrenCount = static_cast<int>(items.size());
  return sumWidth;
}

void UpdateGlobalSettings() {
  auto getInt = [&](PCWSTR key) {
  return Wh_GetIntSetting(key); };
  auto clamp = [](int v, int lo, int hi) {
  return v < lo ? lo : v > hi ? hi : v; };
  // Booleans
  g_settings.userDefinedFlatTaskbarBottomCorners = (getInt(L"FlatTaskbarBottomCorners") != 0);
  g_settings.userDefinedFullWidthTaskbarBackground = (getInt(L"FullWidthTaskbarBackground") != 0) || g_unloading;
  if (g_settings.userDefinedFullWidthTaskbarBackground) g_settings.userDefinedFlatTaskbarBottomCorners = true;
  g_settings.userDefinedIgnoreShowDesktopButton = (getInt(L"IgnoreShowDesktopButton") != 0);
  g_settings.userDefinedTrayAreaDivider = (getInt(L"TrayAreaDivider") != 0) && !g_unloading;
  g_settings.userDefinedStyleTrayArea = (getInt(L"StyleTrayArea") != 0);
  g_settings.userDefinedWidgetLeftmost = (getInt(L"WidgetLeftmost") != 0);
  g_settings.userDefinedPinStartButtonLeft = (getInt(L"PinStartButtonLeft") != 0);
  g_settings.userDefinedAlignFlyoutInner = (getInt(L"AlignFlyoutInner") != 0);
  g_settings.userDefinedCustomizeTaskbarBackground = (getInt(L"CustomizeTaskbarBackground") != 0);
  PCWSTR appsDividerAlignment = Wh_GetStringSetting(L"AppsDividerAlignment");
  g_settings.userDefinedDividerLeftAligned = (_wcsicmp(appsDividerAlignment, L"left") == 0);
  Wh_FreeStringSetting(appsDividerAlignment);
  // Gaps & Padding (non-negative)
  g_settings.userDefinedTrayTaskGap = g_unloading ? 0 : std::max(0, getInt(L"TrayTaskGap"));
  g_settings.userDefinedTaskbarBackgroundHorizontalPadding = g_unloading ? 0 : std::max(0, getInt(L"TaskbarBackgroundHorizontalPadding"));
  // Offset Y (negative up, zero if flat or unloading)
  int offsetY = abs(getInt(L"TaskbarOffsetY"));
  g_settings.userDefinedTaskbarOffsetY = (g_unloading || g_settings.userDefinedFlatTaskbarBottomCorners) ? 0 : -offsetY;
  // Height & Sizes
  int h = clamp(abs(getInt(L"TaskbarHeight")), 44, 200);
  g_settings.userDefinedTaskbarHeight = g_unloading ? 44 : h;
  g_settings.userDefinedTaskbarIconSize = g_unloading ? 24 : std::max(24, getInt(L"TaskbarIconSize"));
  g_settings.userDefinedTrayIconSize = std::max(15, getInt(L"TrayIconSize"));
  g_settings.userDefinedTaskbarButtonSize = g_unloading ? 44 : std::max(44, getInt(L"TaskbarButtonSize"));
  g_settings.userDefinedTrayButtonSize = std::max(20, getInt(L"TrayButtonSize"));
  // Corner radii
  float tcr = float(fmax(0.0f, getInt(L"TaskbarCornerRadius")));
  tcr = fmin(tcr, g_settings.userDefinedTaskbarHeight / 2.0f);
  g_settings.userDefinedTaskbarCornerRadius = g_unloading ? 0.0f : tcr;
  int btnCr = clamp(abs(getInt(L"TaskButtonCornerRadius")), 0, g_settings.userDefinedTaskbarHeight / 2);
  g_settings.userDefinedTaskButtonCornerRadius = g_unloading ? 0 : btnCr;
  // Opacities & tints (0–100)
  int bgOp = clamp(abs(getInt(L"TaskbarBackgroundOpacity")), 0, 100);
  g_settings.userDefinedTaskbarBackgroundOpacity = bgOp;
  g_settings.userDefinedTaskbarBackgroundTint = clamp(abs(getInt(L"TaskbarBackgroundTint")), 0, 100);
  g_settings.userDefinedTaskbarBackgroundLuminosity = clamp(abs(getInt(L"TaskbarBackgroundLuminosity")), 0, 100);
  // Border opacity: 0–255
  int bOp = clamp(abs(getInt(L"TaskbarBorderOpacity")), 0, 100);
  g_settings.userDefinedTaskbarBorderOpacity = uint8_t(round(bOp * 2.55f));
  // Border thickness: 0.0–10.0 (10% of [0–100])
  g_settings.userDefinedTaskbarBorderThickness = g_unloading ? 0.0f : (clamp(abs(getInt(L"TaskbarBorderThickness")), 0, 100) * 0.1f);
  g_settings.userDefinedAppsDividerThickness = g_unloading ? 0.0f : (clamp(abs(getInt(L"AppsDividerThickness")), 0, 100) * 0.1f);
  g_settings.userDefinedAppsDividerVerticalScale = g_unloading ? 0.0f : (clamp(abs(getInt(L"AppsDividerVerticalScale")), 0, 100) / 100.0f);
  // Border color
  PCWSTR hex = Wh_GetStringSetting(L"TaskbarBorderColorHex");
  PCWSTR originalHex = hex;
  if (!hex || *hex == L'\0') {
    hex = L"#ffffff";
    originalHex = nullptr;
  }
  if (*hex == L'#') ++hex;
  unsigned int r = 255, g = 255, b = 255;
  if (swscanf_s(hex, L"%02x%02x%02x", &r, &g, &b) != 3) {
    r = g = b = 255;
  }
  g_settings.borderColorR = r;
  g_settings.borderColorG = g;
  g_settings.borderColorB = b;
  if (originalHex) {
    Wh_FreeStringSetting(originalHex);
  }
  // String list
  PCWSTR dividerAppNames = Wh_GetStringSetting(L"DividedAppNames");
  g_settings.userDefinedDividedAppNames = SplitAndTrim(dividerAppNames);
  Wh_FreeStringSetting(dividerAppNames);
}
bool HasInvalidSettings() {
  if (g_settings.userDefinedTrayTaskGap < 0) return true;
  if (g_settings.userDefinedTaskbarBackgroundHorizontalPadding < 0) return true;
  if ((int)g_settings.userDefinedTaskbarOffsetY < 0 && !g_settings.userDefinedFlatTaskbarBottomCorners) return true;
  if (g_settings.userDefinedTaskbarHeight < 44 || g_settings.userDefinedTaskbarHeight > 200) return true;
  if (g_settings.userDefinedTaskbarIconSize <= 0) return true;
  if (g_settings.userDefinedTrayIconSize <= 0) return true;
  if (g_settings.userDefinedTaskbarButtonSize <= 0) return true;
  if (g_settings.userDefinedTrayButtonSize <= 0) return true;
  if (g_settings.userDefinedTaskbarCornerRadius < 0.0f || g_settings.userDefinedTaskbarCornerRadius > (g_settings.userDefinedTaskbarHeight / 2.0f)) return true;
  if (g_settings.userDefinedTaskButtonCornerRadius < 0 || g_settings.userDefinedTaskButtonCornerRadius > (g_settings.userDefinedTaskbarHeight / 2)) return true;
  if (g_settings.userDefinedTaskbarBackgroundOpacity > 100) return true;
  if (g_settings.userDefinedTaskbarBackgroundTint > 100) return true;
  if (g_settings.userDefinedTaskbarBackgroundLuminosity > 100) return true;
  if (g_settings.userDefinedTaskbarBorderOpacity > 255) return true;
  if (g_settings.userDefinedTaskbarBorderThickness < 0.0 || g_settings.userDefinedTaskbarBorderThickness > 10.0) return true;
  return false;
}
void LogAllSettings() {
  Wh_Log(L"setting %d %s", g_settings.userDefinedTrayTaskGap, L"userDefinedTrayTaskGap");
  Wh_Log(L"setting %d %s", g_settings.userDefinedTaskbarBackgroundHorizontalPadding, L"userDefinedTaskbarBackgroundHorizontalPadding");
  Wh_Log(L"setting %d %s", g_settings.userDefinedTaskbarOffsetY, L"userDefinedTaskbarOffsetY");
  Wh_Log(L"setting %d %s", g_settings.userDefinedTaskbarHeight, L"userDefinedTaskbarHeight");
  Wh_Log(L"setting %d %s", g_settings.userDefinedTaskbarIconSize, L"userDefinedTaskbarIconSize");
  Wh_Log(L"setting %d %s", g_settings.userDefinedTrayIconSize, L"userDefinedTrayIconSize");
  Wh_Log(L"setting %d %s", g_settings.userDefinedTaskbarButtonSize, L"userDefinedTaskbarButtonSize");
  Wh_Log(L"setting %d %s", g_settings.userDefinedTrayButtonSize, L"userDefinedTrayButtonSize");
  Wh_Log(L"setting %d %s", (int)g_settings.userDefinedTaskbarCornerRadius, L"userDefinedTaskbarCornerRadius");
  Wh_Log(L"setting %d %s", g_settings.userDefinedTaskButtonCornerRadius, L"userDefinedTaskButtonCornerRadius");
  Wh_Log(L"setting %d %s", g_settings.userDefinedFlatTaskbarBottomCorners ? 1 : 0, L"userDefinedFlatTaskbarBottomCorners");
  Wh_Log(L"setting %d %s", g_settings.userDefinedTaskbarBackgroundOpacity, L"userDefinedTaskbarBackgroundOpacity");
  Wh_Log(L"setting %d %s", g_settings.userDefinedTaskbarBackgroundTint, L"userDefinedTaskbarBackgroundTint");
  Wh_Log(L"setting %d %s", g_settings.userDefinedTaskbarBackgroundLuminosity, L"userDefinedTaskbarBackgroundLuminosity");
  Wh_Log(L"setting %d %s", g_settings.userDefinedTaskbarBorderOpacity, L"userDefinedTaskbarBorderOpacity");
  Wh_Log(L"setting %d %s", (int)(g_settings.userDefinedTaskbarBorderThickness * 100.0 / 10.0), L"userDefinedTaskbarBorderThickness (scaled)");
  Wh_Log(L"setting %d %s", g_settings.userDefinedFullWidthTaskbarBackground ? 1 : 0, L"userDefinedFullWidthTaskbarBackground");
  Wh_Log(L"setting %d %s", g_settings.userDefinedIgnoreShowDesktopButton ? 1 : 0, L"userDefinedIgnoreShowDesktopButton");
  Wh_Log(L"setting %d %s", g_settings.userDefinedStyleTrayArea ? 1 : 0, L"userDefinedStyleTrayArea");
  Wh_Log(L"setting %d %s", g_settings.userDefinedWidgetLeftmost ? 1 : 0, L"userDefinedWidgetLeftmost");
  Wh_Log(L"setting %d %s", g_settings.userDefinedPinStartButtonLeft ? 1 : 0, L"userDefinedPinStartButtonLeft");
  Wh_Log(L"setting %d %s", g_settings.userDefinedTrayAreaDivider ? 1 : 0, L"userDefinedTrayAreaDivider");
  Wh_Log(L"setting %d %s", g_settings.borderColorR, L"borderColorR");
  Wh_Log(L"setting %d %s", g_settings.borderColorG, L"borderColorG");
  Wh_Log(L"setting %d %s", g_settings.borderColorB, L"borderColorB");
}
// The shell resets the tray frame alignment on its own layout passes, so setting it
// once from ApplyStyle only holds until the next shell pass. Keep a handler attached
// and re-apply centering whenever the shell puts it back.
// Counts successful ApplyStyle passes. On a freshly started explorer the mod
// initialises before the taskbar window exists, so the one-shot apply is dropped
// and nothing re-applies the style; a short retry loop watches this counter.
std::atomic<int> g_applyStyleSuccessCount{0};
FrameworkElement g_trayFrameCentered{nullptr};
winrt::event_token g_trayFrameLayoutToken{};
FrameworkElement g_trayFrameSizeWatched{nullptr};
winrt::event_token g_trayFrameSizeToken{};
FrameworkElement g_trayGridSizeWatched{nullptr};
winrt::event_token g_trayGridSizeToken{};
void OnTraySizeChanged(winrt::Windows::Foundation::IInspectable const&,
                       winrt::Windows::UI::Xaml::SizeChangedEventArgs const& args);
void UnbindTraySizeHandlers() {
  if (g_trayFrameSizeWatched) {
    try {
      if (g_trayFrameSizeToken) {
        g_trayFrameSizeWatched.SizeChanged(g_trayFrameSizeToken);
        AppendTextTrace(L"unload-clean: trayFrame.SizeChanged unsubscribed");
      }
    } catch (winrt::hresult_error const& e) {
      wchar_t line[224];
      swprintf_s(line, L"unload-clean: trayFrame.SizeChanged detach hr=0x%08X no-throw continue",
                 static_cast<unsigned>(e.code().value));
      AppendTextTrace(line);
    } catch (...) {
      AppendTextTrace(L"unload-clean: trayFrame.SizeChanged detach exception no-throw continue");
    }
    g_trayFrameSizeToken = {};
    g_trayFrameSizeWatched = nullptr;
  }
  if (g_trayGridSizeWatched) {
    try {
      if (g_trayGridSizeToken) {
        g_trayGridSizeWatched.SizeChanged(g_trayGridSizeToken);
        AppendTextTrace(L"unload-clean: trayGrid.SizeChanged unsubscribed");
      }
    } catch (winrt::hresult_error const& e) {
      wchar_t line[224];
      swprintf_s(line, L"unload-clean: trayGrid.SizeChanged detach hr=0x%08X no-throw continue",
                 static_cast<unsigned>(e.code().value));
      AppendTextTrace(line);
    } catch (...) {
      AppendTextTrace(L"unload-clean: trayGrid.SizeChanged detach exception no-throw continue");
    }
    g_trayGridSizeToken = {};
    g_trayGridSizeWatched = nullptr;
  }
}
void EnsureTraySizeHandlers(FrameworkElement const& trayFrame,
                            FrameworkElement const& trayGrid) {
  if (trayFrame && (g_trayFrameSizeWatched != trayFrame || !g_trayFrameSizeToken)) {
    if (g_trayFrameSizeWatched && g_trayFrameSizeToken) {
      try {
        g_trayFrameSizeWatched.SizeChanged(g_trayFrameSizeToken);
      } catch (winrt::hresult_error const&) {
        // Previous tray frame may already be gone; dropping its token is safe.
      }
    }
    g_trayFrameSizeWatched = trayFrame;
    g_trayFrameSizeToken = trayFrame.SizeChanged({&OnTraySizeChanged});
  }
  if (trayGrid && (g_trayGridSizeWatched != trayGrid || !g_trayGridSizeToken)) {
    if (g_trayGridSizeWatched && g_trayGridSizeToken) {
      try {
        g_trayGridSizeWatched.SizeChanged(g_trayGridSizeToken);
      } catch (winrt::hresult_error const&) {
        // Previous tray grid may already be gone; dropping its token is safe.
      }
    }
    g_trayGridSizeWatched = trayGrid;
    g_trayGridSizeToken = trayGrid.SizeChanged({&OnTraySizeChanged});
  }
}
void UnbindTrayFrameCentered() {
  if (g_trayFrameCentered) {
    try {
      if (g_trayFrameLayoutToken) {
        g_trayFrameCentered.LayoutUpdated(g_trayFrameLayoutToken);
        AppendTextTrace(L"unload-clean: trayFrame.LayoutUpdated unsubscribed");
      }
    } catch (winrt::hresult_error const& e) {
      wchar_t line[224];
      swprintf_s(line, L"unload-clean: trayFrame.LayoutUpdated detach hr=0x%08X no-throw continue",
                 static_cast<unsigned>(e.code().value));
      AppendTextTrace(line);
    } catch (...) {
      AppendTextTrace(L"unload-clean: trayFrame.LayoutUpdated detach exception no-throw continue");
    }
    g_trayFrameLayoutToken = {};
    g_trayFrameCentered = nullptr;
  }
}
void EnsureTrayFrameCentered(FrameworkElement const& trayFrame) {
  if (!trayFrame) return;
  SetOnce<winrt::Windows::UI::Xaml::VerticalAlignment>(
      UndoKey(winrt::get_abi(trayFrame), L"VerticalAlignment"), VerticalAlignment::Center,
      [trayFrame] { return trayFrame.VerticalAlignment(); },
      [trayFrame](winrt::Windows::UI::Xaml::VerticalAlignment v) {
        trayFrame.VerticalAlignment(v);
      });
  if (g_trayFrameCentered == trayFrame && g_trayFrameLayoutToken) return;
  if (g_trayFrameCentered && g_trayFrameLayoutToken) {
    try {
      g_trayFrameCentered.LayoutUpdated(g_trayFrameLayoutToken);
    } catch (winrt::hresult_error const&) {
      // The previous tray frame may already be gone; dropping its token is still the safe choice.
    }
  }
  g_trayFrameCentered = trayFrame;
  winrt::weak_ref<FrameworkElement> weakTrayFrame = trayFrame;
  g_trayFrameLayoutToken = trayFrame.LayoutUpdated(
      [weakTrayFrame](auto const&, auto const&) {
        auto element = weakTrayFrame.get();
        if (!element) return;
        if (element.VerticalAlignment() != VerticalAlignment::Center) {
          element.VerticalAlignment(VerticalAlignment::Center);
        }
      });
}
// ---------------------------------------------------------------------------
// Dock layout model
//
// The three sections (taskbar cluster, system tray, widget) are laid out by the
// shell itself; this mod only shifts their composition offsets. See the Section
// table below: each section carries the position the shell would use and the
// position this mod wants, and the offset is the difference between them.
// ---------------------------------------------------------------------------
// Consumed by the taskbar arrange hook (declared extern there): the horizontal
// shift every cluster button has to get. Composition offsets on the repeater are
// overwritten by the shell's arrange, so the cluster moves through the arrange rect.
double g_taskbarClusterDeltaX = 0.0;
bool g_taskbarClusterDeltaValid = false;

// Last offsets the model produced and that were applied to the visuals, used to
// skip redundant work. They live in the model's own space, not in the visuals'.
static double g_lastAppliedOffsets[3] = {-1e9, -1e9, -1e9};

enum class DockSection { StartButton, Widget, Taskbar, Tray };

// The dock slide. One parameter set for every moving piece, copied from the reference implementation
// (reference/ilo.wh.cpp:11784, 11808-11836): 250 ms and cubic-bezier(0.16, 1, 0.30, 1). The pill, the
// cluster, the widget and the tray are animated by the compositor with these same values, so their
// relative distances are constant on every frame instead of being re-derived by a timer.
// ---------------------------------------------------------------------------
// The dock's single clock (R25 / card 48).
//
// One time source: the pill's geometry animation, with parameters we write ourselves
// (rigFromLeft -> rigToLeft, rigFromWidth -> rigToWidth, rigFrom*/rigTo* for padding and the three
// section widths and two gaps, rigStartMs, rigDurMs = kDockSlideMs, cubic-bezier(0.16,1,0.30,1)).
// One writer: DriveRigFrame, called once per displayed frame from the CompositionTarget::Rendering
// callback, writes every horizontal carrier absolutely from those values:
//
//   pillLeft(t), pillWidth(t)      = eval(the clock, t)
//   widgetLeft  = pillLeft(t) + padding
//   clusterLeft = widgetLeft + widgetWidth  + widgetGap
//   trayLeft    = clusterLeft + clusterWidth + clusterGap
//   trayRight   = trayLeft + trayWidth      (== pillLeft(t) + pillWidth(t) - padding)
//
// Nothing is read back from the shell as a time base: not offsets, not layout, not pixels. No
// per-carrier compositor animations exist any more; the old pill timeline (pillFromX / pillToX /
// pillStartMs / animCluster / animTray / animWidget / absorb / re-arm) is gone.
//
// Hover guard: a new segment is armed only when the model really moved (|d pillLeft| or
// |d pillWidth| >= 1 dip); an apply that arrives while a segment runs only records the newest model
// (merge, never restart); an apply inside the dead zone writes nothing; with no segment active the
// render callback is unbound and writes nothing.
// ---------------------------------------------------------------------------
constexpr int kDockSlideMs = 250;

// cubic-bezier(0.16, 1, 0.30, 1): Newton on x(t) then y(t). Eases our own clock only.
float EaseDockSlide(float progress) {
  const float x = std::clamp(progress, 0.0f, 1.0f);
  const float x1 = 0.16f, y1 = 1.0f, x2 = 0.30f, y2 = 1.0f;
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
    const float dx = bezier(t, x1, x2) - x;
    const float d = slope(t, x1, x2);
    if (std::abs(d) < 1e-6f) break;
    t = std::clamp(t - dx / d, 0.0f, 1.0f);
  }
  return bezier(t, y1, y2);
}

// The width target does not move for changes smaller than this (shell's late jitter while a button
// settles).
constexpr double kDockSizeHoldDip = 8.0;

extern bool g_layoutTraceEnabled;
bool LayoutTraceMarker();
void FlushLayoutTrace();
void AppendLayoutTraceRow(double clusterTailLayoutRight, double clusterTailPaintRight,
                          double widgetLayoutX, double widgetVisualOffsetX, double widgetTargetX,
                          double measuredClusterWidth, double modelDockWidth,
                          double chevronLayoutLeft, double repeaterOffsetX, double trayShiftX,
                          double pillLeft, double pillRight);

// The one clock: evaluate our own parameters at `nowMs`. Returns the current values of every
// parameter the layout is built from (used both by the frame writer and by the apply that has to
// start the next segment where this one currently is).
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
  const double p = state.rigStartPending
      ? 0.0
      : (state.rigDurMs > 0
             ? std::clamp(static_cast<double>(nowMs - state.rigStartMs) /
                              static_cast<double>(state.rigDurMs),
                          0.0, 1.0)
             : 1.0);
  const double e = static_cast<double>(EaseDockSlide(static_cast<float>(p)));
  auto lerp = [e](double from, double to) { return from + (to - from) * e; };
  RigSample out;
  out.left = lerp(state.rigFromLeft, state.rigToLeft);
  out.width = lerp(state.rigFromWidth, state.rigToWidth);
  out.padding = lerp(state.rigFromPadding, state.rigToPadding);
  out.widgetWidth = lerp(state.rigFromWidgetWidth, state.rigToWidgetWidth);
  out.widgetGap = lerp(state.rigFromWidgetGap, state.rigToWidgetGap);
  out.clusterWidth = lerp(state.rigFromClusterWidth, state.rigToClusterWidth);
  out.clusterGap = lerp(state.rigFromClusterGap, state.rigToClusterGap);
  out.trayWidth = lerp(state.rigFromTrayWidth, state.rigToTrayWidth);
  out.widgetLeftmost = state.rigToWidgetLeftmost;
  out.widgetPresent = state.rigToWidgetPresent;
  return out;
}

winrt::event_token g_renderToken{};
bool g_renderTickerAttached{false};
void LogLayoutProbe(int source);
extern std::atomic<double> g_probeRootShift;
extern std::atomic<double> g_probeClusterLeft;
int64_t g_renderBaseMs{0};
winrt::Windows::Foundation::TimeSpan g_renderBaseTime{};
bool g_renderBaseValid{false};
void StopRenderTicker();
void ReassertVerticalCarriers(TaskbarState& state, PCWSTR source);

// Cluster child takeover (cards #48 / #69): the shell gives every cluster child its own 333 ms
// implicit Offset animation, which makes the painted cluster trail the pill or drift on open/close.
// Removing only the implicit Offset animation (keeping Opacity) and snapping Visual.Offset.x to
// ActualOffset.x whenever a child's horizontal slot shifts lets RootGrid carry 100% of the smooth
// 250 ms slide on the single rig clock. Newly realized buttons whose ActualOffset.x has not yet
// shifted keep their shell entrance Offset.Y animation intact (avoiding snapping an unloaded
// DefaultIcon placeholder onto y=0), and any child overflowing [clusterLeft, clusterRight] during
// a transition is clipped to the cluster bounds so it cannot invade the tray or widget (R22).
void ClearClusterChildClips(TaskbarState& state) {
  auto repeater = state.slideRepeater.get();
  if (!repeater || state.clusterChildTracks.empty()) return;
  int count = 0;
  try {
    count = Media::VisualTreeHelper::GetChildrenCount(repeater);
  } catch (...) {
    return;
  }
  for (int i = 0; i < count; ++i) {
    FrameworkElement child{nullptr};
    try {
      child = Media::VisualTreeHelper::GetChild(repeater, i).try_as<FrameworkElement>();
    } catch (...) {
      continue;
    }
    if (!child) continue;
    auto it = state.clusterChildTracks.find(winrt::get_abi(child));
    if (it != state.clusterChildTracks.end() && it->second.clipped) {
      try {
        if (auto v = winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::GetElementVisual(
                child)) {
          v.Clip(it->second.savedClip);
        }
      } catch (...) {
      }
      it->second.savedClip = nullptr;
      it->second.clipped = false;
    }
  }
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
  for (int i = 0; i < count; ++i) {
    FrameworkElement child{nullptr};
    try {
      child = Media::VisualTreeHelper::GetChild(repeater, i).try_as<FrameworkElement>();
    } catch (...) {
      continue;
    }
    if (!child) continue;
    std::wstring name;
    try {
      name = std::wstring(child.Name());
    } catch (...) {
      continue;
    }
    double actualNow = 0.0;
    double actualTop = 0.0;
    double childW = 0.0;
    try {
      const auto actual = child.ActualOffset();
      actualNow = static_cast<double>(actual.x);
      actualTop = static_cast<double>(actual.y);
      childW = static_cast<double>(child.ActualWidth());
    } catch (...) {
      continue;
    }
    if (membershipKnown) {
      if (!IsClusterContentChild(child, actualNow, actualTop, widgetButton, trayFrame,
                                 excludeButton)) {
        continue;
      }
    } else if (name != L"LaunchListButton" && name != L"TaskListButton") {
      continue;
    }
    auto v = winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::GetElementVisual(child);
    if (!v) continue;
    void* abi = winrt::get_abi(child);
    seenAbis.push_back(abi);
    auto it = state.clusterChildTracks.find(abi);
    const bool hadPrev = (it != state.clusterChildTracks.end());
    const bool actualXChanged = hadPrev && std::abs(actualNow - it->second.lastActualX) > 0.5;
    auto& track = state.clusterChildTracks[abi];
    track.lastActualX = actualNow;

    const auto cur = v.Offset();
    const float targetX = static_cast<float>(actualNow);
    const bool isRecycledOffscreen = (cur.x < -1000.0f || cur.y < -1000.0f);
    const bool needOffsetSnap =
        hadPrev && !isRecycledOffscreen &&
        (actualXChanged || std::abs(cur.x - targetX) > 0.5f);
    try {
      // Do not strip or stop Offset animations on a brand-new or recycled-offscreen button
      // (ItemsRepeater parks recycled buttons at (-10048, -10034)): letting the shell run its
      // own realization/entrance transition prevents snapping an unloaded DefaultIcon square
      // onto y=0. Once on-screen, remove ImplicitAnimations["Offset"] so future shifts stay
      // locked to RootGrid with zero 333 ms shell lag.
      if (hadPrev && !isRecycledOffscreen) {
        if (auto ia = v.ImplicitAnimations()) {
          if (ia.HasKey(L"Offset")) {
            ia.Remove(L"Offset");
          }
        }
      }
      if (needOffsetSnap) {
        // Always write targetX after StopAnimation when X shifted: stopping a running implicit
        // animation freezes the visual at its mid-flight position even if cur.x already matched.
        v.StopAnimation(L"Offset");
        v.Offset({targetX, cur.y, cur.z});
      }
      const double childLeftInRoot = actualNow + rootShift;
      const double childRightInRoot = childLeftInRoot + childW;
      const double overflowLeft = clusterLeft - childLeftInRoot;
      const double overflowRight = childRightInRoot - clusterRight;
      if (overflowLeft > 0.5 || overflowRight > 0.5) {
        if (!track.clipped) {
          track.savedClip = v.Clip();
          track.clipped = true;
        }
        const double vW = v.Size().x > 0.5f ? static_cast<double>(v.Size().x) : childW;
        const float leftInset = static_cast<float>(std::clamp(overflowLeft, 0.0, vW));
        const float rightInset = static_cast<float>(std::clamp(overflowRight, 0.0, vW));
        v.Clip(v.Compositor().CreateInsetClip(leftInset, 0.0f, rightInset, 0.0f));
      } else if (track.clipped) {
        v.Clip(track.savedClip);
        track.savedClip = nullptr;
        track.clipped = false;
      }
    } catch (...) {
      // Visual may have been disconnected mid-pass.
    }
    if (!hadPrev && g_layoutTraceEnabled) {
      std::wstring className;
      double defaultIconW = -1.0;
      try {
        className = std::wstring(winrt::get_class_name(child));
        if (auto defIcon = FindChildByName(child, L"DefaultIcon")) {
          defaultIconW = static_cast<double>(defIcon.ActualWidth());
        }
      } catch (...) {
      }
      wchar_t row[320];
      swprintf_s(row,
                 L"rig-child-new: seg=%d cls=%s actual=(%.2f,%.2f) cur=(%.2f,%.2f) snap=%d "
                 L"childR=%.2f clusterR=%.2f clip=%d defIconW=%.2f",
                 state.rigSegId, className.c_str(), actualNow, actualTop,
                 static_cast<double>(cur.x), static_cast<double>(cur.y), needOffsetSnap ? 1 : 0,
                 actualNow + rootShift + childW, clusterRight, track.clipped ? 1 : 0, defaultIconW);
      AppendTextTrace(row);
    }
    if (emitTrace && g_layoutTraceEnabled && name != L"LaunchListButton" &&
        name != L"TaskListButton") {
      std::wstring className;
      try {
        className = std::wstring(winrt::get_class_name(child));
      } catch (...) {
      }
      wchar_t row[256];
      swprintf_s(row, L"rig-child: seg=%d cls=%s actual=%.2f from=%.2f to=%.2f painted=%.2f",
                 state.rigSegId, className.c_str(), actualNow, static_cast<double>(cur.x),
                 actualNow, actualNow);
      AppendTextTrace(row);
    }
  }
  for (auto it = state.clusterChildTracks.begin(); it != state.clusterChildTracks.end();) {
    if (std::find(seenAbis.begin(), seenAbis.end(), it->first) == seenAbis.end()) {
      it = state.clusterChildTracks.erase(it);
    } else {
      ++it;
    }
  }
}

extern std::atomic<bool> g_forceApplyOnce;
bool ApplyStyle(FrameworkElement const& xamlRootContent, std::wstring monitorName, bool fast);
std::atomic<bool> g_immediateLayoutApplyQueued{false};

void ScheduleImmediateLayoutApply(std::wstring const& monitorName) {
  if (g_unloading || g_backgroundWorkersTerminal.load()) return;
  if (g_immediateLayoutApplyQueued.exchange(true)) return;
  auto queue = winrt::Windows::System::DispatcherQueue::GetForCurrentThread();
  if (!queue) {
    g_immediateLayoutApplyQueued = false;
    return;
  }
  std::wstring mon = monitorName;
  const bool enqueued = queue.TryEnqueue([mon] {
    g_immediateLayoutApplyQueued = false;
    if (g_unloading || g_backgroundWorkersTerminal.load()) return;
    auto it = g_taskbarStates.find(mon);
    if (it == g_taskbarStates.end()) return;
    auto root = it->second.traceRoot.get();
    if (!root) return;
    g_forceApplyOnce = true;
    ApplyStyle(root, mon, false);
  });
  if (!enqueued) {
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
    if (!GetMonitorInfoW(hMon, &mi)) return false;
    return _wcsicmp(mi.szDevice, monitorName.c_str()) == 0;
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
  // On single-monitor setups fall back to the primary taskbar even if device string differed.
  if (secondaryCount == 0 && primary && IsWindow(primary)) return primary;
  return nullptr;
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
    if (state.hitRgnApplied) {
      RestoreTaskbarHitRegion(hWnd, &state);
    }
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
    const int expectedBoxBottom = std::min(bottomUnclampedPx, wndH);
    if (curType != ERROR && std::abs(curBox.left - leftPx) <= 2 &&
        std::abs(curBox.top - topPx) <= 2 && std::abs(curBox.right - rightPx) <= 2 &&
        std::abs(curBox.bottom - expectedBoxBottom) <= 2) {
      return;
    }
  }
  // GDI CreateRoundRectRgn excludes the right/bottom edge pixel, so add +1 to match [left, right).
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
    swprintf_s(row, L"hit-rgn: l=%d t=%d r=%d b=%d diam=%d wnd=%dx%d",
               leftPx, topPx, rightPx, bottomUnclampedPx, diamPx, wndW, wndH);
    AppendTextTrace(row);
  }
}

// Writes every horizontal carrier once, absolutely, from a single RigSample evaluated on our clock.
// Shared by DriveRigFrame (Rendering tick) and synchronous LayoutUpdated / SizeChanged compensation
// so shell re-arrangements never expose a one-frame jump or tray invasion before the next tick.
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
  const double widgetLeft = s.widgetLeft;
  const double widgetRight = s.widgetRight;
  const double clusterLeft = s.clusterLeft;
  const double clusterRight = s.clusterRight;
  const double trayLeft = s.trayLeft;
  const double trayRight = s.trayRight;

  const double layoutNow = LayoutLeftInRoot(startButton, root);
  const double rootShift = clusterLeft - layoutNow;
  DriveClusterChildren(state, clusterLeft, clusterRight, rootShift, emitTrace);
  const double pillLocalOffset = pl - rootShift;
  g_probeRootShift.store(rootShift);
  g_probeClusterLeft.store(clusterLeft);
  const double trayLayoutNow = LayoutLeftInRoot(grid, root);
  const double trayOffsetNow = trayLeft - trayLayoutNow;

  if (emitTrace && g_layoutTraceEnabled) {
    const double rawP = state.rigStartPending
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
               state.rigSegId, pl, pl + pw, pw, widgetLeft, widgetRight, clusterLeft,
               clusterRight, trayLeft, trayRight, trayRight, s.gap1,
               s.gap2, static_cast<long long>(nowMs), rawP, layoutNow, rootShift,
               trayLayoutNow, trayOffsetNow, r.widgetLeftmost ? 1 : 0, r.widgetPresent ? 1 : 0);
    AppendTextTrace(row);
  }

  if (auto rootVisual =
          winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::GetElementVisual(
              rootGridElement)) {
    rootVisual.StopAnimation(L"Offset");
    rootVisual.Offset({static_cast<float>(rootShift), rootVisual.Offset().y,
                       rootVisual.Offset().z});
  }
  const float clipHeight = state.pillShapeVisual.Size().y;
  // Size first, then the offset, both from this one frame's instant, so the compositor receives a
  // consistent width and position.
  state.pillGeometry.Size({static_cast<float>(pw), clipHeight});
  state.pillShapeVisual.Size({static_cast<float>(pw), clipHeight});
  state.pillBorderGeometry.Size({static_cast<float>(pw - state.pillBorderThickness),
                                 clipHeight - state.pillBorderThickness});
  state.pillGeometry.Offset({static_cast<float>(pillLocalOffset), state.pillGeometry.Offset().y});
  state.pillShapeVisual.Offset({static_cast<float>(pillLocalOffset),
                                state.pillShapeVisual.Offset().y, 0.0f});
  if (emitTrace && g_layoutTraceEnabled) {
    const double rawPNow = state.rigStartPending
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
      if (auto hostVisual =
              winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::GetElementVisual(
                  host)) {
        hostOffset = static_cast<double>(hostVisual.Offset().x);
      }
    }
    if (auto panelVisual =
            winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::GetElementVisual(panel)) {
      panelVisual.StopAnimation(L"Offset");
      panelVisual.Offset({static_cast<float>(widgetLeft - rootShift - hostOffset),
                          panelVisual.Offset().y, panelVisual.Offset().z});
    }
  }
  if (auto gridVisual =
          winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::GetElementVisual(grid)) {
    gridVisual.StopAnimation(L"Offset");
    gridVisual.Offset({static_cast<float>(trayOffsetNow), gridVisual.Offset().y,
                       gridVisual.Offset().z});
  }
  // Keep the tray host's input Translation.x synchronized with the live RootGrid shift so pointer
  // hit-testing and TransformToVisual stay locked to the painted tray throughout every slide.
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

// Synchronous layout-pass compensation: when the shell re-arranges the cluster (app open/close) or
// resizes the system tray (mic / IME / location icon), compensate RootGrid + Pill + Widget + Tray
// inside the exact same layout pass before DWM presents, then queue an immediate ApplyStyle to arm
// the smooth 250 ms slide. When nothing shifted, writes nothing (preserving R26 idle/hover quiet).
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
  const double clusterLeft = s.clusterLeft;
  const double trayLeft = s.trayLeft;
  const double layoutNow = LayoutLeftInRoot(startButton, root);
  const double trayLayoutNow = LayoutLeftInRoot(grid, root);
  const double desiredRootShift = clusterLeft - layoutNow;
  const double desiredTrayOff = trayLeft - trayLayoutNow;

  double curRootShift = desiredRootShift;
  double curTrayOff = desiredTrayOff;
  if (auto rootVisual =
          winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::GetElementVisual(
              rootGridElement)) {
    curRootShift = static_cast<double>(rootVisual.Offset().x);
  }
  if (auto gridVisual =
          winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::GetElementVisual(grid)) {
    curTrayOff = static_cast<double>(gridVisual.Offset().x);
  }
  const double dRoot = desiredRootShift - curRootShift;
  const double dTray = desiredTrayOff - curTrayOff;
  const bool clusterShifted = std::abs(dRoot) > 0.5;
  const bool trayShifted = std::abs(dTray) > 0.5;

  double liveTrayW = static_cast<double>(grid.ActualWidth());
  if (auto trayFrame = state.slideTrayFrame.get()) {
    const double frameW = static_cast<double>(trayFrame.ActualWidth());
    if (frameW > liveTrayW) liveTrayW = frameW;
  }
  const double targetTrayW = state.rigPending ? state.rigPendTrayWidth : state.rigToTrayWidth;
  const bool trayWidthChanged = liveTrayW > 1.0 && std::abs(liveTrayW - targetTrayW) >= 0.5;

  if (clusterShifted || trayShifted) {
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
                       winrt::Windows::UI::Xaml::SizeChangedEventArgs const& args) {
  if (g_unloading || g_backgroundWorkersTerminal.load()) return;
  const auto prev = args.PreviousSize();
  const auto cur = args.NewSize();
  if (std::abs(static_cast<double>(cur.Width) - static_cast<double>(prev.Width)) < 0.5) return;
  if (g_layoutTraceEnabled) {
    wchar_t row[192];
    swprintf_s(row, L"tray-size: prevW=%.2f newW=%.2f", static_cast<double>(prev.Width),
               static_cast<double>(cur.Width));
    AppendTextTrace(row);
  }
  for (auto& entry : g_taskbarStates) {
    ReassertHorizontalCarriersOnLayoutPass(entry.second, entry.first, L"tray-size");
  }
}

// The single writer. One displayed frame: evaluate the clock, derive the three sections by the R22
// packing rule, write every carrier once, absolutely. The only layout values read are the slots that
// position the XAML elements (ActualOffset chain); nothing is fed back as time.
void DriveRigFrame(TaskbarState& state, int64_t nowMs) {
  if (!state.rigActive || !state.pillGeometry || state.rigDurMs <= 0) {
    return;
  }
  if (state.rigStartPending) {
    state.rigStartMs = nowMs;
    state.rigStartPending = false;
  }
  state.rigLastRenderMs = nowMs;

  LogLayoutProbe(0);
  if (g_layoutTraceEnabled) {
    if (auto queue = winrt::Windows::System::DispatcherQueue::GetForCurrentThread()) {
      queue.TryEnqueue([] { LogLayoutProbe(2); });
    }
  }

  const RigSample r = EvalRig(state, nowMs);
  if (!WriteHorizontalCarriers(state, r, true, nowMs)) return;

  if (nowMs - state.rigStartMs >= state.rigDurMs) {
    // Segment finished. The frame above already landed on the endpoint; nothing more is written for
    // it. If a newer model arrived while it ran, that model starts its own segment from here.
    state.rigActive = false;
    state.rigLastRenderMs = 0;
    if (state.rigPending) {
      state.rigPending = false;
      const bool orderChanged = state.rigPendWidgetLeftmost != state.rigToWidgetLeftmost ||
                                state.rigPendWidgetPresent != state.rigToWidgetPresent;
      if (orderChanged ||
          std::abs(state.rigPendLeft - state.rigToLeft) >= 1.0 ||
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
        wchar_t row[288];
        swprintf_s(row,
                   L"rig-arm: seg=%d armed=1 run=0 dLeft=%.2f dWidth=%.2f hold=%d skip=%d "
                   L"fromL=%.2f fromW=%.2f wlm=%d wp=%d",
                   state.rigSegId, state.rigToLeft - state.rigFromLeft,
                   state.rigToWidth - state.rigFromWidth, state.rigHoldApplies, state.rigSkipApplies,
                   state.rigFromLeft, state.rigFromWidth,
                   state.rigToWidgetLeftmost ? 1 : 0, state.rigToWidgetPresent ? 1 : 0);
        AppendTextTrace(row);
      }
    }
  }
}

// Frame-accurate driver: the rig advances once per displayed frame, before the compositor builds
// the frame, so its writes land on the frame that shows them. Unbound as soon as no state is
// active, so a settled dock costs nothing (R17).
void OnRenderingTick(winrt::Windows::Foundation::IInspectable const&,
                     winrt::Windows::Foundation::IInspectable const& args) {
  int64_t now = NowMs();
  if (auto renderArgs = args.try_as<winrt::Windows::UI::Xaml::Media::RenderingEventArgs>()) {
    const auto renderingTime = renderArgs.RenderingTime();
    if (!g_renderBaseValid) {
      g_renderBaseMs = now;
      g_renderBaseTime = renderingTime;
      g_renderBaseValid = true;
    } else {
      now = g_renderBaseMs + (renderingTime - g_renderBaseTime).count() / 10000;
    }
  }
  bool anyActive = false;
  for (auto& entry : g_taskbarStates) {
    ReassertVerticalCarriers(entry.second, L"render");
    DriveRigFrame(entry.second, now);
    if (entry.second.rigActive) {
      anyActive = true;
    }
  }
  if (!anyActive) StopRenderTicker();
}

// ---- card 48 phase A: frame-sequencing probe (read-only) --------------------------------------
// The same layout value is sampled from three moments of one displayed frame: inside the
// CompositionTarget::Rendering callback (src=0), inside LayoutUpdated (src=1) and from a dispatcher
// task posted by the Rendering callback (src=2, i.e. after that frame was built). Nothing here feeds
// a position; it only answers which layout value the compositor drew with on the frames where the
// shell re-lays the cluster out.
winrt::weak_ref<FrameworkElement> g_probeRoot{};
winrt::weak_ref<FrameworkElement> g_probeStart{};
std::atomic<int> g_probeSeq{0};
std::atomic<double> g_probeRootShift{0.0};
std::atomic<double> g_probeClusterLeft{0.0};
winrt::event_token g_layoutUpdatedToken{};
bool g_layoutUpdatedAttached{false};

void LogLayoutProbe(int source) {
  if (!g_layoutTraceEnabled) return;
  auto root = g_probeRoot.get();
  auto startButton = g_probeStart.get();
  if (!root || !startButton) return;
  const double layout = LayoutLeftInRoot(startButton, root);
  const double sbOffset = static_cast<double>(startButton.ActualOffset().x);
  const double ttv = static_cast<double>(
      startButton.TransformToVisual(root).TransformPoint(winrt::Windows::Foundation::Point{0.0f, 0.0f}).X);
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

// R27 startup re-assertion: the shell's first layout can push the vertical carriers back to its
// native slots after ApplyStyle has written the measured targets, and the compositor presents that
// layout for ~2 frames before the next debounced apply. This helper is called from the existing
// LayoutUpdated handler (same layout pass) and from the startup Rendering ticks; it never moves
// anything unless a carrier actually deviates from its measured target by more than 0.5 dip, and
// then writes that carrier's Y absolutely (X/Z untouched).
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
  // The very first ApplyStyle can run before the shell's final startup layout has placed every
  // ancestor; its measured targets are transient. Recompute the same formulas from the live tree
  // on every callback, so the re-assertion always writes what is correct for the layout on screen.
  const double livePillHeight = static_cast<double>(state.pillShapeVisual.Size().y);
  const double liveClusterHeight = static_cast<double>(startButton.ActualHeight());
  const double liveWidgetHeight = static_cast<double>(panelElement.ActualHeight());
  const double liveTrayHeight = static_cast<double>(gridElement.ActualHeight());
  if (livePillHeight <= 0.5 || liveClusterHeight <= 0.5 || liveWidgetHeight <= 0.5 ||
      liveTrayHeight <= 0.5) {
    return;
  }
  winrt::Windows::UI::Composition::Visual panelVisual{nullptr};
  winrt::Windows::UI::Composition::Visual repeaterVisual{nullptr};
  panelVisual =
      winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::GetElementVisual(panelElement);
  repeaterVisual = winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::GetElementVisual(
      repeaterElement);
  if (!panelVisual || !repeaterVisual) return;
  const double repeaterOwnNow = static_cast<double>(repeaterVisual.Offset().y);
  const double widgetOwnNow = static_cast<double>(panelVisual.Offset().y);
  const double livePillTop =
      CompositionOffsetYInRoot(backgroundFill, rootElement) +
      static_cast<double>(state.pillShapeVisual.Offset().y) +
      static_cast<double>(state.pillGeometry.Offset().y);
  const double livePillCenter = livePillTop + livePillHeight / 2.0;
  const double startCompSum = CompositionOffsetYInRoot(startButton, rootElement);
  const double widgetCompSum = CompositionOffsetYInRoot(panelElement, rootElement);
  const double clusterOther = startCompSum - repeaterOwnNow;
  const double liveRepeaterTarget = livePillCenter - liveClusterHeight / 2.0 - clusterOther;
  const double widgetOther = widgetCompSum - widgetOwnNow - repeaterOwnNow;
  const double liveWidgetTarget =
      livePillCenter - liveWidgetHeight / 2.0 - widgetOther - liveRepeaterTarget;
  const double liveGridTarget = livePillCenter - liveTrayHeight / 2.0;
  const double trayCompSum = CompositionOffsetYInRoot(gridElement, rootElement);
  const double trayRawDesired = trayCompSum - repeaterOwnNow + liveRepeaterTarget;
  const double liveHostTarget = -trayRawDesired;
  if (!std::isfinite(liveRepeaterTarget) || !std::isfinite(liveWidgetTarget) ||
      !std::isfinite(liveGridTarget) || !std::isfinite(liveHostTarget)) {
    return;
  }
  state.vAlignTargetRepeaterY = liveRepeaterTarget;
  state.vAlignTargetWidgetY = liveWidgetTarget;
  state.vAlignTargetTrayGridY = liveGridTarget;
  state.vAlignTargetTrayHostY = liveHostTarget;

  double widgetY = widgetOwnNow, repeaterY = repeaterOwnNow, gridY = 0.0, hostY = 0.0;
  bool widgetBad = std::abs(widgetY - state.vAlignTargetWidgetY) > 0.5;
  bool repeaterBad = std::abs(repeaterY - state.vAlignTargetRepeaterY) > 0.5;
  gridY = static_cast<double>(TrayRenderShiftY(gridElement));
  bool gridBad = std::abs(gridY - state.vAlignTargetTrayGridY) > 0.5;
  hostY = static_cast<double>(hostElement.Translation().y);
  bool hostBad = std::abs(hostY - state.vAlignTargetTrayHostY) > 0.5;
  if (!widgetBad && !repeaterBad && !gridBad && !hostBad) return;

  const double beforeWidget = widgetY, beforeRepeater = repeaterY, beforeGrid = gridY,
               beforeHost = hostY;
  if (widgetBad && panelVisual) {
    const auto cur = panelVisual.Offset();
    panelVisual.StopAnimation(L"Offset");
    panelVisual.Offset(
        {cur.x, static_cast<float>(state.vAlignTargetWidgetY), cur.z});
    widgetY = static_cast<double>(panelVisual.Offset().y);
  }
  if (repeaterBad && repeaterVisual) {
    const auto cur = repeaterVisual.Offset();
    repeaterVisual.StopAnimation(L"Offset");
    repeaterVisual.Offset(
        {cur.x, static_cast<float>(state.vAlignTargetRepeaterY), cur.z});
    repeaterY = static_cast<double>(repeaterVisual.Offset().y);
  }
  if (gridBad && gridElement) {
    auto transform = gridElement.RenderTransform();
    auto translate = transform ? transform.try_as<Media::TranslateTransform>() : nullptr;
    if (translate) {
      translate.Y(static_cast<float>(state.vAlignTargetTrayGridY));
    } else {
      ApplyTrayRenderShift(state, gridElement, static_cast<float>(TrayRenderShiftX(gridElement)),
                           static_cast<float>(state.vAlignTargetTrayGridY));
    }
    gridY = static_cast<double>(TrayRenderShiftY(gridElement));
  }
  if (hostBad && hostElement) {
    auto value = hostElement.Translation();
    value.y = static_cast<float>(state.vAlignTargetTrayHostY);
    hostElement.Translation(value);
    hostY = static_cast<double>(hostElement.Translation().y);
  }
  if (g_layoutTraceEnabled) {
    wchar_t line[640];
    swprintf_s(line,
               L"v-align-reassert: source=%s seg=%d before=[widget=%.2f repeater=%.2f "
               L"gridRTY=%.2f hostTY=%.2f] targets=[%.2f,%.2f,%.2f,%.2f] after=[%.2f,%.2f,"
               L"%.2f,%.2f] wrote=%d%d%d%d",
               source, state.rigSegId, beforeWidget, beforeRepeater, beforeGrid, beforeHost,
               state.vAlignTargetWidgetY, state.vAlignTargetRepeaterY,
               state.vAlignTargetTrayGridY, state.vAlignTargetTrayHostY, widgetY, repeaterY,
               gridY, hostY, widgetBad ? 1 : 0, repeaterBad ? 1 : 0, gridBad ? 1 : 0,
               hostBad ? 1 : 0);
    AppendTextTrace(line);
  }
}

void OnRootLayoutUpdated(winrt::Windows::Foundation::IInspectable const&,
                         winrt::Windows::Foundation::IInspectable const&) {
  LogLayoutProbe(1);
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
      if (auto root = g_probeRoot.get()) {
        if (g_layoutUpdatedToken) root.LayoutUpdated(g_layoutUpdatedToken);
      }
      g_layoutUpdatedToken = {};
      g_layoutUpdatedAttached = false;
      AppendTextTrace(L"unload-clean: root.LayoutUpdated unsubscribed");
    } catch (winrt::hresult_error const& e) {
      wchar_t line[224];
      swprintf_s(line, L"unload-clean: root.LayoutUpdated detach hr=0x%08X no-throw continue",
                 static_cast<unsigned>(e.code().value));
      AppendTextTrace(line);
    } catch (...) {
      AppendTextTrace(L"unload-clean: root.LayoutUpdated detach exception no-throw continue");
    }
    g_layoutUpdatedToken = {};
    g_layoutUpdatedAttached = false;
  }
  g_probeRoot = {};
  g_probeStart = {};
}

void EnsureRenderTicker() {
  if (g_renderTickerAttached) return;
  g_renderBaseValid = false;
  g_renderToken = winrt::Windows::UI::Xaml::Media::CompositionTarget::Rendering(
      winrt::Windows::Foundation::EventHandler<winrt::Windows::Foundation::IInspectable>(
          &OnRenderingTick));
  g_renderTickerAttached = true;
}

void StopRenderTicker() {
  if (!g_renderTickerAttached) return;
  try {
    if (g_renderToken) {
      winrt::Windows::UI::Xaml::Media::CompositionTarget::Rendering(g_renderToken);
    }
    if (g_unloading) AppendTextTrace(L"unload-clean: CompositionTarget.Rendering unsubscribed");
  } catch (winrt::hresult_error const& e) {
    wchar_t line[224];
    swprintf_s(line, L"unload-clean: Rendering detach hr=0x%08X no-throw continue",
               static_cast<unsigned>(e.code().value));
    AppendTextTrace(line);
  } catch (...) {
    AppendTextTrace(L"unload-clean: Rendering detach exception no-throw continue");
  }
  g_renderToken = {};
  g_renderTickerAttached = false;
  g_renderBaseValid = false;
}

// ---------------------------------------------------------------------------
// Width follow loop.
//
// While a program opens or closes the shell animates the cluster's layout itself. The dock has to
// stay glued to it: every frame the gap between the last cluster button and the tray arrow must
// stay TrayTaskGap. Waiting for the width to settle left the dock a whole button away until the next
// unrelated event, and applying only the settled value turned one change into two slides ~450 ms
// apart. So while the width moves, the mod re-measures and re-applies on a 15 ms dispatcher timer
// until the measured width has held still for kFollowSettleMs. Those passes are fast - no
// restyling, no flyout sync, no tracing - and the pill, cluster and tray are written directly
// instead of being animated, which is what keeps the dock frame-locked to the shell.
// ---------------------------------------------------------------------------
constexpr int kFollowTickMs = 15;
constexpr int kFollowSettleMs = 120;

winrt::Windows::System::DispatcherQueueTimer g_followTimer{nullptr};
winrt::event_token g_followTimerTickToken{};
bool g_followActive{false};
int64_t g_followLastChangeMs{0};
double g_followLastWidth{0.0};
winrt::weak_ref<FrameworkElement> g_followRoot;
std::wstring g_followMonitor;

bool ApplyStyle(FrameworkElement const& xamlRootContent, std::wstring monitorName,
                bool fast);

void EnsureFollowTimer() {
  if (g_followTimer) {
    g_followTimer.Start();
    return;
  }
  auto queue = winrt::Windows::System::DispatcherQueue::GetForCurrentThread();
  if (!queue) return;
  g_followTimer = queue.CreateTimer();
  g_followTimer.Interval(std::chrono::milliseconds(kFollowTickMs));
  g_followTimer.IsRepeating(true);
  g_followTimerTickToken = g_followTimer.Tick([](winrt::Windows::System::DispatcherQueueTimer const&,
                        winrt::Windows::Foundation::IInspectable const&) {
    if (!g_followActive) {
      if (g_followTimer) g_followTimer.Stop();
      return;
    }
    auto root = g_followRoot.get();
    if (!root) {
      g_followActive = false;
      if (g_followTimer) g_followTimer.Stop();
      return;
    }
    g_fastFollowApply = true;
    ApplyStyle(root, g_followMonitor, true);
    g_fastFollowApply = false;
    if (NowMs() - g_followLastChangeMs >= kFollowSettleMs) {
      // Settled: stop tracking and run one full pass (styling, tracing, animations) so the resting
      // state is the same as any other apply.
      g_followActive = false;
      if (g_followTimer) g_followTimer.Stop();
      // The debounced pass is not forced here (that flag is declared further down); the throttle
      // defers instead of dropping, so this request always ends in a full apply.
      ApplySettingsDebounced(10);
    }
  });
  g_followTimer.Start();
}

// Called by the follow passes with the width they measured.
void NoteFollowWidth(double width) {
  if (std::abs(width - g_followLastWidth) > 0.1) {
    g_followLastWidth = width;
    g_followLastChangeMs = NowMs();
  }
}

// ---------------------------------------------------------------------------
// Layout-boundary trace.
//
// The ink-based per-frame measurement cannot separate the frames where a program's button is
// collapsing: the "last cluster button" changes identity, so its ink is not comparable with the
// chevron's ink across buttons. This trace records layout edges instead - the last cluster child's
// right edge and the chevron's left edge, plus the two offsets that put them on screen - so the gap
// can be checked on every apply. It only runs while %TEMP%\windock-layout-trace exists, buffers the
// rows in memory, and writes the file once when the marker disappears, so the normal path never
// touches the disk.
// ---------------------------------------------------------------------------
struct LayoutTraceRow {
  long long nowMs;
  double clusterTailLayoutRight;
  double clusterTailPaintRight;
  double widgetLayoutX;
  double widgetVisualOffsetX;
  double widgetTargetX;
  double measuredClusterWidth;
  double modelDockWidth;
  double chevronLayoutLeft;
  double repeaterOffsetX;
  double trayShiftX;
  double pillLeft;
  double pillRight;
};
std::vector<LayoutTraceRow> g_layoutTraceRows;
bool g_layoutTraceEnabled{false};
constexpr size_t kLayoutTraceMaxRows = 40000;

std::wstring TempPathFor(PCWSTR name) {
  wchar_t dir[MAX_PATH]{};
  GetTempPathW(MAX_PATH, dir);
  return std::wstring(dir) + name;
}


void FlushLayoutTrace() {
  if (g_layoutTraceRows.empty()) return;
  std::string text;
  text.reserve(g_layoutTraceRows.size() * 72 + 96);
  text.append(
      "now_ms,cluster_tail_layout_right,cluster_tail_paint_right,widget_layout_x,"
      "widget_visual_x,widget_target_x,measured_cluster_width,"
      "model_dock_width,chevron_layout_left,repeater_offset_x,tray_shift_x,pill_left,pill_right\r\n");
  char line[160];
  for (auto const& row : g_layoutTraceRows) {
    snprintf(line, sizeof(line),
             "%lld,%.2f,%.2f,%.2f,%.2f,%.2f,%.2f,%.2f,%.2f,%.2f,%.2f,%.2f,%.2f\r\n", row.nowMs,
             row.clusterTailLayoutRight, row.clusterTailPaintRight, row.widgetLayoutX,
             row.widgetVisualOffsetX, row.widgetTargetX, row.measuredClusterWidth,
             row.modelDockWidth, row.chevronLayoutLeft, row.repeaterOffsetX, row.trayShiftX,
             row.pillLeft, row.pillRight);
    text.append(line);
  }
  g_layoutTraceRows.clear();
  HANDLE file = CreateFileW(TempPathFor(L"windock-layout-trace.csv").c_str(), GENERIC_WRITE, 0,
                            nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
  wchar_t status[160];
  if (file != INVALID_HANDLE_VALUE) {
    DWORD written = 0;
    const BOOL ok = WriteFile(file, text.data(), static_cast<DWORD>(text.size()), &written, nullptr);
    CloseHandle(file);
    swprintf_s(status, L"trace-flush: rows=%zu written=%lu ok=%d", g_layoutTraceRows.size() + 1,
               written, ok ? 1 : 0);
  } else {
    swprintf_s(status, L"trace-flush: CreateFileW failed err=%lu", GetLastError());
  }
  AppendTextTrace(status);
}

// Called once per apply (including the follow passes). Cheap when the trace is off: one
// GetFileAttributesW on a path in %TEMP%.
bool LayoutTraceMarker() {
  return GetFileAttributesW(TempPathFor(L"windock-layout-trace").c_str()) !=
         INVALID_FILE_ATTRIBUTES;
}

// Runs at the very top of every apply, before any early return: an apply that changes nothing bails
// out long before the trace point, so the "marker is gone, write the file now" check has to live
// ahead of the gates.
void CheckLayoutTraceMarker() {
  if (LayoutTraceMarker()) {
    g_layoutTraceEnabled = true;
    return;
  }
  if (g_layoutTraceEnabled) {
    g_layoutTraceEnabled = false;
    FlushLayoutTrace();
  }
}

void AppendLayoutTraceRow(double clusterTailLayoutRight, double clusterTailPaintRight,
                          double widgetLayoutX, double widgetVisualOffsetX, double widgetTargetX,
                          double measuredClusterWidth, double modelDockWidth,
                          double chevronLayoutLeft, double repeaterOffsetX, double trayShiftX,
                          double pillLeft, double pillRight) {
  if (g_layoutTraceRows.size() >= kLayoutTraceMaxRows) {
    return;
  }
  g_layoutTraceRows.push_back(LayoutTraceRow{static_cast<long long>(NowMs()),
                                             clusterTailLayoutRight, clusterTailPaintRight,
                                             widgetLayoutX, widgetVisualOffsetX, widgetTargetX,
                                             measuredClusterWidth, modelDockWidth,
                                             chevronLayoutLeft, repeaterOffsetX, trayShiftX,
                                             pillLeft, pillRight});
}

void RecordLayoutTrace(double clusterTailLayoutRight, double clusterTailPaintRight,
                       double widgetLayoutX, double widgetVisualOffsetX, double widgetTargetX,
                       double measuredClusterWidth, double modelDockWidth,
                       double chevronLayoutLeft, double repeaterOffsetX, double trayShiftX,
                       double pillLeft, double pillRight) {
  if (!LayoutTraceMarker()) {
    return;
  }
  g_layoutTraceEnabled = true;
  AppendLayoutTraceRow(clusterTailLayoutRight, clusterTailPaintRight, widgetLayoutX,
                       widgetVisualOffsetX, widgetTargetX, measuredClusterWidth, modelDockWidth,
                       chevronLayoutLeft, repeaterOffsetX, trayShiftX, pillLeft, pillRight);
}

void StartFollow(FrameworkElement const& root, std::wstring const& monitor, double width) {
  if (!root) return;
  g_followRoot = winrt::make_weak(root);
  g_followMonitor = monitor;
  g_followLastWidth = width;
  g_followLastChangeMs = NowMs();
  g_followActive = true;
  EnsureFollowTimer();
}


// The taskbar is rebuilt whenever the button set changes, and during that window the
// repeater's children have no size yet: CalculateValidChildrenWidth returns 0 and the
// caller used to give up, leaving the dock on its previous numbers (the "nothing
// changed" gate then compared 0 with 0 and never fired again). Retrying a few times
// lands the re-apply after the layout settles.
// The dock's right edge, published for the flyout positioning. The flyouts used to read
// this from the mod's settings storage, which lagged behind (the trace caught a flyout
// positioned from 1192 while the dock's right edge was already 1170.5).


// The same value through a named shared-memory section: the flyout is positioned by the mod
// instance inside ShellExperienceHost.exe, where ApplyStyle never runs and the in-memory
// value above stays -1. A %TEMP% file is invisible there (its TEMP is virtualised) and so is
// an arbitrary HKCU key, but a Local\\ section is a plain kernel object both processes in
// the session can map.
constexpr PCWSTR kDockEdgeSection = L"Local\\WinDockDockEdge";

void PublishDockRightEdge(int rightMostEdge) {
  static HANDLE mapping = nullptr;
  if (!mapping) {
    // The reader runs inside an AppContainer (ShellExperienceHost), and an AppContainer
    // token only passes an access check when the DACL names an app-container SID: the
    // default DACL grants the user only, so OpenFileMapping failed there. Grant read to
    // everyone plus the two app-container package SIDs.
    SECURITY_ATTRIBUTES sa{};
    sa.nLength = sizeof(sa);
    sa.bInheritHandle = FALSE;
    PSECURITY_DESCRIPTOR descriptor = nullptr;
    if (ConvertStringSecurityDescriptorToSecurityDescriptorW(
            // GRGW for everyone, read for the app-container package SIDs, and a low
            // mandatory label: an AppContainer runs at low integrity, and without the label
            // it cannot open a medium-integrity section no matter what the DACL says.
            L"D:(A;;GRGW;;;WD)(A;;GR;;;AC)(A;;GR;;;S-1-15-2-1)(A;;GR;;;S-1-15-2-2)"
            L"S:(ML;;NW;;;LW)",
            1 /* SDDL_REVISION_1, sddl.h may not be included */, &descriptor,
            nullptr)) {
      sa.lpSecurityDescriptor = descriptor;
    }
    mapping = CreateFileMappingW(INVALID_HANDLE_VALUE, &sa, PAGE_READWRITE, 0,
                                 sizeof(int), kDockEdgeSection);
    if (descriptor) {
      LocalFree(descriptor);
    }
  }
  if (!mapping) return;
  if (void* view = MapViewOfFile(mapping, FILE_MAP_WRITE, 0, 0, sizeof(int))) {
    memcpy(view, &rightMostEdge, sizeof(int));
    UnmapViewOfFile(view);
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

std::atomic<int> g_layoutRetryBudget{0};
// Diagnostic: how often the arrange hook runs, so the trace can say
// whether the cluster delta ever gets a chance to apply.
std::atomic<int> g_arrangeHookCalls{0};
constexpr int kLayoutRetryLimit = 5;

// The shell re-arranges the repeater after a settings change, and during that pass it can lay the
// cluster out across almost the whole taskbar (measured on 26200: 353 -> 966.5, held for ~0.5 s
// while the widget side is toggled). The dock is as wide as its contents, so a width like that made
// the pill animate to nearly full screen - the "huge pill" flash. A measurement that differs from
// the width in effect by more than this ratio is therefore treated as a re-layout and ignored until
// it has been steady for kUnstableSettleMs; a real change of that size simply lands that much later.
constexpr double kUnstableJumpRatio = 0.25;
constexpr int kUnstableSettleMs = 800;
// A program opening or closing animates its button's width, so the measured dock width walks
// through intermediate values (289 -> 265 -> 241.3 on one close). Applying those starts an extra
// slide: the dock has to wait until the width it measured has held still this long. Small enough
// that a normal open/close still feels immediate.
constexpr int kStableDockHoldMs = 60;

constexpr int kWidgetOverlapCorrection = -6;
// The widget panel sits a few pixels inside the button that hosts it.
// Was -8, which pulled the widget 8 px left of the cluster's start and produced a
// model gap of exactly 8 px. The requirement is that the cluster begins where the
// widget's content ends, so the correction is gone; the constant stays named for the
// record.
constexpr int kWidgetPanelNudge = 0;

struct DockSectionLayout {
  double width = 0;         // layout width used when packing the sections
  double visualWidth = 0;   // visual width; only the widget needs both
  double defaultStart = 0;  // left edge the shell uses without this mod
  double targetStart = 0;   // left edge this mod wants
  // Whose coordinate space the composition offset lives in. The widget is a
  // child of the taskbar repeater, so its offset is relative to the repeater's
  // and has to cancel the repeater's own offset.
  std::optional<DockSection> parent;
};

struct DockInputs {
  double rootWidth = 0;
  double clusterWidth = 0;       // repeater children except the widget
  // True when the widget is one of the repeater's children, so clusterWidth already counts it.
  // A leftmost widget becomes a repeater child; adding its width again made the dock far too wide.
  bool widgetInCluster = false;
  double trayContentWidth = 0;   // tray grid children
  // Taskbar.TaskListButtonPanel (ExperienceToggleButtonRootPanel) Width, measured
  // through ActualWidth. It is the width the weather content actually paints; the host
  // button is wider because of the panel's own right margin.
  double widgetLayoutWidth = 0;
  double widgetVisualWidth = 0;
  // Where the panel sits by default, measured through ActualOffset.
  double widgetDefaultStart = 0;
  // The first cluster child's layout offset, measured. The shell does not always centre
  // the cluster, so root/2 - cluster/2 left it 22 px off target.
  double clusterDefaultStart = 0;
  double showDesktopWidth = 0;
  bool widgetPresent = false;
  bool widgetLeftmost = false;
  // The system tray is one of the repeater's children on this shell
  // (TaskbarExtensionElement -> ContentPresenter -> SystemTrayFrame). It then moves with the
  // repeater's composition offset like the widget does, and its own offset has to cancel that.
  bool trayInRepeater = false;
  // The start button as its own dock section. The shell can pin it to the taskbar's left edge
  // (x=0), which detaches it from the cluster and, without a section of its own, draws it outside
  // the pill. Width and layout start are measured, like the widget's.
  bool startButtonSection = false;
  double startButtonWidth = 0;
  double startButtonDefaultStart = 0;
  int padding = 0;
  int trayGap = 0;
  // Diagnostic only: how far the first/last visible glyphs sit inside the widget panel and inside the
  // tray frame. Reported by the trace; never used for the dock's width or for where a section lands.
  double widgetInkInset = 0.0;
  double trayInkInset = 0.0;
};

struct DockLayout {
  // index -> section + geometry; an empty entry means "not in this dock"
  std::map<std::size_t, std::optional<std::pair<DockSection, DockSectionLayout>>> sections;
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

  // Keep gaps explicit in all orders so dockWidth == padding*2 + widget + cluster + trayWidth
  // (R21) without hiding widgetLayoutWidth inside trayGapWithWidget when WidgetLeftmost=0.
  const double gapBeforeCenter = in.widgetPresent ? static_cast<double>(in.trayGap) : 0.0;
  const double gapBeforeTray = static_cast<double>(in.trayGap);
  layout.trayGapWithWidget = gapBeforeTray;
  layout.trayWidth = in.trayContentWidth + gapBeforeCenter + gapBeforeTray;
  layout.dockWidth = in.clusterWidth + layout.trayWidth + layout.padding * 2.0 +
                     (in.widgetPresent ? static_cast<double>(in.widgetLayoutWidth) : 0.0);
  // The start button's section is part of the dock too. Its width was previously inside the
  // measured cluster span, so this keeps the total unchanged when the shell has not moved it.
  if (in.startButtonSection) {
    layout.dockWidth += in.startButtonWidth;
  }
  // Card 45: every section box ends up on the padding line; the ink inside a box keeps whatever
  // internal margin its template gives it, and that margin is reported by the `pad-eq` trace instead
  // of being folded into the model.
  if (!(layout.dockWidth > 0.0)) {
    // A measurement that overshoots the reserved width would invert the pill. Keep the section boxes
    // as the floor: they are measured, and one bad pass must not produce a negative geometry.
    layout.dockWidth = in.clusterWidth + layout.trayWidth;
  }
  layout.dockLeft = (in.rootWidth - layout.dockWidth) / 2.0;

  // Order inside the dock. Only the widget can change places; the tray is last.
  std::vector<DockSection> order;
  if (layout.widgetLeftmost) {
    order = {DockSection::Widget, DockSection::Taskbar, DockSection::Tray};
  } else if (in.widgetPresent) {
    order = {DockSection::Taskbar, DockSection::Widget, DockSection::Tray};
  } else {
    order = {DockSection::Taskbar, DockSection::Tray};
  }
  if (in.startButtonSection) {
    // The start button leads the cluster. With the widget leftmost it follows the widget instead,
    // because that setting owns the leading edge.
    order.insert(order.begin() + (layout.widgetLeftmost ? 1 : 0), DockSection::StartButton);
  }

  // The first content box's left edge: one padding inside the pill, measured from the pill's own
  // edge (the dock rectangle is what the geometry is drawn at, stroke included).
  const double contentLeft = layout.dockLeft + layout.padding + in.showDesktopWidth;

  DockSectionLayout taskbar;
  taskbar.width = in.clusterWidth;
  // Measured when available. The shell does not always centre the cluster - the tree
  // caught it laying the cluster out for one width and then 22 px away for another - so
  // deriving this from root/2 - cluster/2 left the cluster 22 px off target.
  taskbar.defaultStart = in.clusterDefaultStart > 0.0
                             ? in.clusterDefaultStart
                             : (in.rootWidth / 2.0) - (in.clusterWidth / 2.0);
  // Where the cluster starts: after the widget and its gap when the widget leads. The same rule as
  // dockWidth: the cluster width never contains the widget (its host class is skipped by the
  // measurement), so the reserved widget width + gap always pushes the cluster right.
  const double clusterTargetLeft =
      contentLeft + (layout.widgetLeftmost
                         ? static_cast<double>(in.widgetLayoutWidth) +
                               static_cast<double>(in.trayGap)
                         : 0.0) +
      (in.startButtonSection ? in.startButtonWidth : 0.0);
  taskbar.targetStart = clusterTargetLeft;

  DockSectionLayout tray;
  tray.width = layout.trayWidth;
  // The tray content is right aligned, so its own left edge is rootWidth - content.
  tray.defaultStart = in.rootWidth - in.trayContentWidth;
  // The tray is a repeater item, but its visible content lives behind a ContentPresenter and does
  // NOT inherit the repeater's composition offset. Measured: with the offset treated as relative to
  // the repeater (subtracting the cluster delta) the tray was drawn exactly one cluster delta to the
  // right of the dock's target - the clock ended past the pill and clicks landed one delta left of
  // the icons. The offset is therefore relative to the window, which puts the drawing on the model
  // target - and that is also where the pointer hits.
  // R21: the tray's right edge is the pill's right edge minus one padding. Its width is
  // trayContentWidth (measured), so the left edge follows from that; the reserved tray box is wider
  // because it also carries the gaps to the cluster.
  tray.targetStart =
      layout.dockLeft + layout.dockWidth - layout.padding - in.trayContentWidth;

  DockSectionLayout startButton;
  startButton.width = in.startButtonWidth;
  startButton.visualWidth = in.startButtonWidth;
  startButton.defaultStart = in.startButtonDefaultStart;
  // A plain repeater child: it carries the repeater's offset, so cancel it like the widget does.
  startButton.parent = DockSection::Taskbar;
  startButton.targetStart =
      (layout.widgetLeftmost
           ? contentLeft + static_cast<double>(in.widgetLayoutWidth) +
                 static_cast<double>(in.trayGap)
           : contentLeft);

  DockSectionLayout widget;
  widget.width = in.widgetLayoutWidth;
  widget.visualWidth = in.widgetVisualWidth;
  widget.defaultStart = in.widgetDefaultStart;
  widget.parent = DockSection::Taskbar;
  widget.targetStart =
      (layout.widgetLeftmost
           ? contentLeft
           : taskbar.targetStart + in.clusterWidth + static_cast<double>(in.trayGap)) +
      static_cast<double>(kWidgetPanelNudge);

  std::size_t index = 0;
  for (auto section : order) {
    switch (section) {
      case DockSection::StartButton:
        layout.sections[index++] = std::make_pair(section, startButton);
        break;
      case DockSection::Widget:
        layout.sections[index++] = std::make_pair(section, widget);
        break;
      case DockSection::Taskbar:
        layout.sections[index++] = std::make_pair(section, taskbar);
        break;
      case DockSection::Tray:
        layout.sections[index++] = std::make_pair(section, tray);
        break;
    }
  }
  return layout;
}

DockSectionLayout const* FindDockSection(DockLayout const& layout, DockSection wanted) {
  for (auto const& entry : layout.sections) {
    if (entry.second && entry.second->first == wanted) {
      return &entry.second->second;
    }
  }
  return nullptr;
}

// The composition offset for a section: how far it has to move from the position
// the shell gave it. Widgets live inside the repeater, so the parent's offset is
// subtracted first and the result is in the parent's coordinate space.
double DockSectionOffset(DockLayout const& layout, DockSection wanted) {
  auto* self = FindDockSection(layout, wanted);
  if (!self) {
    return 0.0;
  }
  const double parentOffset =
      self->parent ? DockSectionOffset(layout, *self->parent) : 0.0;
  return self->targetStart - parentOffset - self->defaultStart;
}

// ---------------------------------------------------------------------------
// Headless XAML tree dump.
//
// UWP Spy is an injected GUI tool; the mod already runs inside explorer.exe, so it
// can walk the same visual tree the tool shows, without injection or a window.
// Create %TEMP%\windock-dump-tree and the next ApplyStyle writes the whole taskbar
// subtree to the log, then deletes the marker so it happens exactly once.
// tools/xaml_tree.py parses the result.
// ---------------------------------------------------------------------------
std::wstring GetTempPathDir() {
  wchar_t path[MAX_PATH] = {};
  if (!GetTempPathW(MAX_PATH, path)) return L"";
  return path;
}

// A compact, always-on trace of what the mod did. The Windhawk log channel only
// flows while the GUI is connected, and the one-shot tree dump needs a marker, so
// neither can show a sequence; this file can.
void AppendApplyTrace(PCWSTR tag, double cluster, unsigned int childrenWidth,
                      double offsetTaskbar, double offsetTray, double offsetWidget,
                      double dockWidth, double dockLeft) {
  if (g_fastFollowApply) {
    return;
  }
  wchar_t line[512];
  swprintf_s(line,
             L"%lld %s: cluster=%.1f childrenWidth=%u offsets=%.1f,%.1f,%.1f "
             L"dock=%.1f dockLeft=%.1f arrangeHook=%d",
             NowMs(), tag, cluster, childrenWidth, offsetTaskbar, offsetTray,
             offsetWidget, dockWidth, dockLeft, g_arrangeHookCalls.load());
  // One writer for this file. This used to open it with dwShareMode = 0 and write synchronously,
  // while the async logger held the same file open - so every line written after the logger's first
  // one failed with ERROR_SHARING_VIOLATION and was dropped silently, which is why the apply
  // diagnostics vanished from the trace and made every layout question unanswerable.
  utils::log(L"%s", line).to(TraceFilePath());
}

// Diagnostic tint: create %TEMP%\windock-tint and the widget host is painted red and
// the first cluster button green, so a screenshot shows their exact hit rectangles and
// the gap between them can be measured by colour instead of guessed by brightness.
void ApplyDiagnosticTint(FrameworkElement widget, FrameworkElement clusterButton) {
  wchar_t markerPath[MAX_PATH] = {};
  if (!GetTempPathW(MAX_PATH, markerPath)) return;
  if (wcscat_s(markerPath, L"windock-tint") != 0) return;
  const bool wanted = GetFileAttributesW(markerPath) != INVALID_FILE_ATTRIBUTES;
  static bool applied = false;
  if (!wanted) {
    if (!applied) return;
    if (widget) widget.ClearValue(winrt::Windows::UI::Xaml::Controls::Control::BackgroundProperty());
    if (clusterButton) clusterButton.ClearValue(winrt::Windows::UI::Xaml::Controls::Control::BackgroundProperty());
    applied = false;
    return;
  }
  if (applied) return;
  auto paint = [](FrameworkElement element, winrt::Windows::UI::Color color) {
    if (!element) return;
    auto brush = winrt::Windows::UI::Xaml::Media::SolidColorBrush(color);
    // A taskbar button is a Control (Button), not a Panel: Background lives on Control.
    if (auto control = element.try_as<winrt::Windows::UI::Xaml::Controls::Control>()) {
      control.Background(brush);
      return;
    }
    if (auto panel = element.try_as<winrt::Windows::UI::Xaml::Controls::Panel>()) {
      panel.Background(brush);
    }
  };
  paint(widget, {0x80, 0xFF, 0x00, 0x00});
  paint(clusterButton, {0x80, 0x00, 0xFF, 0x00});
  applied = true;
}

void DumpXamlSubtree(DependencyObject const& node, int depth, int maxDepth,
                     std::wstring& sink) {
  if (!node || depth > maxDepth) return;
  int childCount = Media::VisualTreeHelper::GetChildrenCount(node);
  if (auto element = node.try_as<FrameworkElement>()) {
    auto offset = element.ActualOffset();
    // Width/Height are NaN when unset; log them as -1 so the parser can tell
    // "not set" apart from "set to zero".
    auto width = element.Width();
    auto height = element.Height();
    auto margin = element.Margin();
    auto padding = Thickness{-1.0, -1.0, -1.0, -1.0};
    if (auto control = element.try_as<winrt::Windows::UI::Xaml::Controls::Control>()) {
      padding = control.Padding();
    }
    wchar_t line[1024];
    // translation and the composition offset are what a moving layer shows up in; ActualOffset is
    // layout only and does not follow either of them
    auto translation = element.Translation();
    float visualX = 0.0f, visualY = 0.0f;
    if (auto visual = winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::
                          GetElementVisual(element)) {
      visualX = visual.Offset().x;
      visualY = visual.Offset().y;
    }
    swprintf_s(line, L"xaml: %d|%s|%s|x=%.2f|y=%.2f|w=%.2f|h=%.2f|setw=%.2f"
                     L"|seth=%.2f|margin=%.2f,%.2f,%.2f,%.2f|padding=%.2f,%.2f,"
                     L"%.2f,%.2f|children=%d|translation=%.2f,%.2f|visual=%.2f,%.2f\r\n",
               depth, winrt::get_class_name(node).c_str(), element.Name().c_str(),
               offset.x, offset.y, element.ActualWidth(), element.ActualHeight(),
               std::isnan(width) ? -1.0f : width,
               std::isnan(height) ? -1.0f : height, margin.Left, margin.Top,
               margin.Right, margin.Bottom, padding.Left, padding.Top,
               padding.Right, padding.Bottom, childCount, translation.x, translation.y,
               visualX, visualY);
    sink += line;
  } else {
    wchar_t line[512];
    swprintf_s(line, L"xaml: %d|%s||children=%d\r\n", depth,
               winrt::get_class_name(node).c_str(), childCount);
    sink += line;
  }
  for (int index = 0; index < childCount; ++index) {
    DumpXamlSubtree(Media::VisualTreeHelper::GetChild(node, index), depth + 1,
                    maxDepth, sink);
  }
}

// One-shot: list the tray's XAML elements. The buttons that open the notification centre and the
// control centre live here, and their names are what a click hook would need.
void TraceTraySubtree(FrameworkElement const& root, int depth = 0, int maxDepth = 4) {
  if (!root || depth > maxDepth) return;
  wchar_t line[320] = {};
  swprintf_s(line, L"tray-xaml: %d %s '%s'", depth, winrt::get_class_name(root).c_str(),
             root.Name().c_str());
  AppendTextTrace(line);
  int childCount =
      winrt::Windows::UI::Xaml::Media::VisualTreeHelper::GetChildrenCount(root);
  for (int i = 0; i < childCount; i++) {
    if (auto child = winrt::Windows::UI::Xaml::Media::VisualTreeHelper::GetChild(root, i)
                         .try_as<FrameworkElement>()) {
      TraceTraySubtree(child, depth + 1, maxDepth);
    }
  }
}

void TraceTraySubtree(FrameworkElement const& root, int depth, int maxDepth);
void DumpXamlTreeIfRequested(FrameworkElement const& root,
                             std::wstring const& header, bool late = false,
                             bool forced = false);

// The tree can only be dumped from the XAML thread, and the interesting moment is *after* the shell
// re-arranges. Two one-shot timers give the transition sample (~80 ms) and the stable sample
// (+1.5 s) without running anything on the hook path: both are armed only when the marker file
// exists and they stop themselves.
winrt::Windows::System::DispatcherQueueTimer g_delayedDumpTimer{nullptr};
winrt::Windows::System::DispatcherQueueTimer g_transitionDumpTimer{nullptr};
winrt::event_token g_delayedDumpTickToken{};
winrt::event_token g_transitionDumpTickToken{};
int g_dumpSequence = 0;
bool g_dumpFileOpen = false;

void DeleteDumpMarker() {
  wchar_t markerPath[MAX_PATH] = {};
  if (!GetTempPathW(MAX_PATH, markerPath)) return;
  if (wcscat_s(markerPath, L"windock-dump-tree") != 0) return;
  DeleteFileW(markerPath);
}

void ScheduleDumpAfter(FrameworkElement const& root, int delayMs, std::wstring header,
                       bool deleteMarkerAfter) {
  if (!root) return;
  auto queue = winrt::Windows::System::DispatcherQueue::GetForCurrentThread();
  if (!queue) {
    Wh_Log(L"delayed dump: no dispatcher queue on this thread");
    return;
  }
  winrt::Windows::System::DispatcherQueueTimer* slot =
      deleteMarkerAfter ? &g_delayedDumpTimer : &g_transitionDumpTimer;
  winrt::event_token* token =
      deleteMarkerAfter ? &g_delayedDumpTickToken : &g_transitionDumpTickToken;
  if (*slot) {
    (*slot).Stop();
    if (*token) (*slot).Tick(*token);
    *token = {};
    *slot = nullptr;
  }
  *slot = queue.CreateTimer();
  (*slot).Interval(std::chrono::milliseconds(delayMs));
  (*slot).IsRepeating(false);
  *token = (*slot).Tick([root, header, deleteMarkerAfter](
                   winrt::Windows::System::DispatcherQueueTimer const&,
                   winrt::Windows::Foundation::IInspectable const&) {
    DumpXamlTreeIfRequested(root, header, true, true);
    if (deleteMarkerAfter) DeleteDumpMarker();
  });
  (*slot).Start();
}

void DumpXamlTreeIfRequested(FrameworkElement const& root,
                             std::wstring const& header, bool late, bool forced) {
  if (!root) return;
  wchar_t markerPath[MAX_PATH] = {};
  if (!GetTempPathW(MAX_PATH, markerPath)) return;
  if (wcscat_s(markerPath, L"windock-dump-tree") != 0) return;
  if (!forced && GetFileAttributesW(markerPath) == INVALID_FILE_ATTRIBUTES) return;
  // The apply-driven samples are the transition series; the two timed samples below are armed from
  // the first one and delete the marker when they are done.
  if (!late) {
    const bool firstSample = (g_dumpSequence == 0);
    ++g_dumpSequence;
    (void)firstSample;
  }

  // Write to %TEMP% rather than relying on the Windhawk log channel: the log only
  // flows while the Windhawk GUI is connected, so a headless run would lose it.
  wchar_t dumpPath[MAX_PATH] = {};
  if (!GetTempPathW(MAX_PATH, dumpPath)) return;
  if (wcscat_s(dumpPath, late ? L"windock-xaml-dump-late.txt"
                             : L"windock-xaml-dump.txt") != 0)
    return;

  std::wstring sink = header;
  {
    wchar_t seq[128];
    swprintf_s(seq, L"sample: %d\r\n", g_dumpSequence);
    sink += seq;
  }
  sink += L"xaml-dump: begin\r\n";
  try {
    DumpXamlSubtree(root, 0, 40, sink);
  } catch (winrt::hresult_error const& error) {
    wchar_t line[128];
    swprintf_s(line, L"xaml-dump: aborted hresult=0x%08X\r\n",
               (unsigned)error.code());
    sink += line;
  }
  sink += L"xaml-dump: end\r\n";

  HANDLE file = CreateFileW(dumpPath, FILE_APPEND_DATA, 0, nullptr,
                            g_dumpFileOpen ? OPEN_ALWAYS : CREATE_ALWAYS,
                            FILE_ATTRIBUTE_NORMAL, nullptr);
  g_dumpFileOpen = true;
  if (file == INVALID_HANDLE_VALUE) {
    Wh_Log(L"xaml-dump: cannot open %s", dumpPath);
    return;
  }
  int bytes = WideCharToMultiByte(CP_UTF8, 0, sink.c_str(), (int)sink.size(),
                                  nullptr, 0, nullptr, nullptr);
  std::string utf8(static_cast<size_t>(bytes), '\0');
  WideCharToMultiByte(CP_UTF8, 0, sink.c_str(), (int)sink.size(), utf8.data(),
                      bytes, nullptr, nullptr);
  DWORD written = 0;
  WriteFile(file, utf8.data(), (DWORD)utf8.size(), &written, nullptr);
  CloseHandle(file);
  Wh_Log(L"xaml-dump: wrote %u bytes to %s", (unsigned)written, dumpPath);
  if (!late) {
    // One-off diagnostic pair for card 24: the transition sample (~80 ms after the first apply that
    // sees the marker) and the stable sample. Both run on the dispatcher queue, once, and the
    // marker is removed when they are done.
    ScheduleDumpAfter(root, 80, L"transition+80ms: 1\r\n", false);
    ScheduleDumpAfter(root, 1500, L"stable+1500ms: 1\r\n", true);
  }
}

// Set by Wh_ModSettingsChanged so the next ApplyStyle runs even if the throttle would skip it.
std::atomic<bool> g_forceApplyOnce{false};
std::atomic<bool> g_forceTraceApply{false};

bool ApplyStyle(FrameworkElement const& xamlRootContent, std::wstring monitorName,
                bool fast) {
  if (g_unloading || g_backgroundWorkersTerminal.load()) return false;
  if (!xamlRootContent) {
    AppendTextTrace(L"bail: xamlRootContent is null");
    return false;
  }
  CheckLayoutTraceMarker();
  auto& state = g_taskbarStates[monitorName];
  g_lastXamlRootContent = winrt::make_weak(xamlRootContent);
  Wh_Log(L"ApplyStyle for monitor: %s", monitorName.c_str());
  g_scheduled_low_priority_update = false;
  auto now = std::chrono::steady_clock::now();
  // A settings change must not be swallowed by this throttle: without the bypass, toggling a switch
  // right after any other apply left the taskbar on its old layout until an unrelated event (opening
  // a window, hovering the tray) produced an apply more than 200 ms later.
  // A settings change sets g_invalidateDimensions; that must also bypass the throttle, because the
  // change arrives on a thread without a DispatcherQueue, gets debounced, and the debounced pass
  // used to be swallowed here. Coupling the two means the first pass after a change always runs.
  const bool forcedByDiagnostic = g_forceTraceApply.exchange(false);
  const bool forced =
      fast || g_invalidateDimensions || g_forceApplyOnce.exchange(false) || forcedByDiagnostic;
  if (!fast && !forced && !g_unloading &&
      now - state.lastApplyStyleTime < std::chrono::milliseconds(200)) {
    // Defer instead of dropping. A dropped request left the dock on the width it had before a
    // program opened or closed until some unrelated event produced an apply more than 200 ms
    // later - the cluster and the tray stayed one button apart in the meantime. The deferred pass
    // is forced so it cannot be throttled again.
    const auto remaining = std::chrono::duration_cast<std::chrono::milliseconds>(
                               std::chrono::milliseconds(200) -
                               (now - state.lastApplyStyleTime))
                               .count();
    {
      wchar_t line[128];
      swprintf_s(line, L"bail: throttle, retry in %lld ms",
                 static_cast<long long>(remaining) + 10);
      AppendTextTrace(line);
    }
    g_forceApplyOnce = true;
    ApplySettingsDebounced(static_cast<int>(remaining) + 10);
    return true;
  }
  if (!fast) {
    state.lastApplyStyleTime = now;
  }
  if (!xamlRootContent) return false;
  auto taskFrame = FindChildByClassName(xamlRootContent, L"Taskbar.TaskbarFrame");
  // On this shell the XAML root content *is* the taskbar frame (its only child is RootGrid), so the
  // child lookup above finds nothing and every apply bailed with "no TaskbarFrame" - the dock never
  // drew at all. The upstream widget-margin helper already documents this shape
  // ("on newer builds, the XAML root content is the taskbar frame itself"), so handle both.
  if (!taskFrame &&
      winrt::get_class_name(xamlRootContent) == L"Taskbar.TaskbarFrame") {
    taskFrame = xamlRootContent;
    static std::atomic<bool> s_frameAsContentLogged{false};
    if (!s_frameAsContentLogged.exchange(true)) {
      AppendTextTrace(L"taskbar-frame: root content is the frame itself");
    }
  }
  if (!taskFrame) {
    // Some shell builds hand the root content as the frame itself instead of a parent that
    // contains it, and then this lookup fails for every apply. Record what was actually passed in
    // (class names of the content and its first children) the first few times, so the recovery can
    // be written against the real tree instead of a guess.
    static std::atomic<int> s_noTaskbarFrameLogged{0};
    if (s_noTaskbarFrameLogged.fetch_add(1) < 3) {
      const int contentChildren =
          Media::VisualTreeHelper::GetChildrenCount(xamlRootContent);
      wchar_t detail[512];
      swprintf_s(detail, L"no-taskbar-frame: content=%s children=%d",
                 winrt::get_class_name(xamlRootContent).c_str(), contentChildren);
      AppendTextTrace(detail);
      for (int i = 0; i < 5 && i < contentChildren; i++) {
        auto child = Media::VisualTreeHelper::GetChild(xamlRootContent, i)
                         .try_as<FrameworkElement>();
        if (!child) continue;
        swprintf_s(detail, L"  content-child[%d]=%s name=%s", i,
                   winrt::get_class_name(child).c_str(), child.Name().c_str());
        AppendTextTrace(detail);
      }
    }
    AppendTextTrace(L"bail: no TaskbarFrame");
    return false;
  }
  auto rootGridTaskBar = FindChildByName(taskFrame, L"RootGrid");
  if (!rootGridTaskBar) {
    AppendTextTrace(L"bail: no RootGrid");
    return false;
  }
  auto taskbarFrameRepeater = FindChildByName(rootGridTaskBar, L"TaskbarFrameRepeater");
  if (!taskbarFrameRepeater) {
    AppendTextTrace(L"bail: no repeater");
    return false;
  }
  auto trayFrame = FindChildByClassName(xamlRootContent, L"SystemTray.SystemTrayFrame");
  if (!trayFrame) {
    // This shell keeps the tray inside the repeater rather than next to it
    // (TaskbarFrameRepeater -> TaskbarExtensionElement -> ContentPresenter -> SystemTrayFrame), and
    // FindChildByClassName only looks at direct children. Search the subtree before giving up:
    // without the tray the whole dock bails ("no trayFrame") and nothing is drawn.
    // Only while the mod is running: during unload the shell is tearing the tree down and walking it
    // there crashed explorer/shellhost inside this DLL (0xc0000005, three times on 2026-12-11).
    trayFrame = g_unloading ? nullptr
                            : FindDescendantByClassName(xamlRootContent,
                                                        L"SystemTray.SystemTrayFrame");
    if (trayFrame) {
      static std::atomic<bool> s_trayBelowRootLogged{false};
      if (!s_trayBelowRootLogged.exchange(true)) {
        AppendTextTrace(L"tray-frame: found below the root content");
      }
    }
  }
  if (!trayFrame) {
    // FindChildByClassName only looks at direct children. When the root content is the frame
    // itself the tray is not one of its children, so record what the tree actually looks like
    // (three levels, first misses only) instead of guessing where the tray went.
    static std::atomic<int> s_noTrayFrameLogged{0};
    if (s_noTrayFrameLogged.fetch_add(1) < 2) {
      std::function<void(FrameworkElement, int)> walk = [&walk](FrameworkElement element,
                                                               int depth) {
        if (depth > 6 || !element) return;
        const int count = Media::VisualTreeHelper::GetChildrenCount(element);
        for (int i = 0; i < count && i < 10; i++) {
          auto child =
              Media::VisualTreeHelper::GetChild(element, i).try_as<FrameworkElement>();
          if (!child) continue;
          wchar_t line[256];
          swprintf_s(line, L"  tree[%d] %s name=%s", depth,
                     winrt::get_class_name(child).c_str(), child.Name().c_str());
          AppendTextTrace(line);
          walk(child, depth + 1);
        }
      };
      walk(xamlRootContent, 0);
    }
    AppendTextTrace(L"bail: no trayFrame");
    return false;
  }
  // On this shell the tray is a repeater item, so it travels with the repeater's composition
  // offset and must be kept out of the measured cluster span.
  const bool trayInRepeater =
      !g_unloading && IsDescendantOf(trayFrame, taskbarFrameRepeater);
  if (trayInRepeater) {
    static std::atomic<bool> s_trayInRepeaterLogged{false};
    if (!s_trayInRepeaterLogged.exchange(true)) {
      AppendTextTrace(L"tray-frame: inside the repeater");
    }
  }
  // The repeater item that hosts the tray (TaskbarExtensionElement on this shell). Its XAML
  // Translation is where the tray's displacement has to live: it moves the layout the pointer
  // input is routed by, not just the pixels.
  FrameworkElement trayHost = nullptr;
  if (trayInRepeater && !g_unloading) {
    for (FrameworkElement node = trayFrame; node;) {
      auto parent =
          Media::VisualTreeHelper::GetParent(node).try_as<FrameworkElement>();
      if (!parent) break;
      if (parent == taskbarFrameRepeater) {
        trayHost = node;
        break;
      }
      node = parent;
    }
    if (trayHost) {
      static std::atomic<bool> s_trayHostLogged{false};
      if (!s_trayHostLogged.exchange(true)) {
        wchar_t line[192];
        swprintf_s(line, L"tray-host: %s layoutLeft=%.1f",
                   winrt::get_class_name(trayHost).c_str(),
                   static_cast<float>(LayoutLeftInRoot(trayHost, xamlRootContent)));
        AppendTextTrace(line);
      }
    }
  }
  auto systemTrayFrameGrid = FindChildByName(trayFrame, L"SystemTrayFrameGrid");
  if constexpr (kUseTrayTapCorrelation) {
    if (systemTrayFrameGrid && !g_unloading && !g_trayButtonsHooked.exchange(true)) {
    // The two tray buttons that open the flyouts, by their XAML names. Recording the intent at
    // tap time is the one signal that cannot be fooled by a similar-looking popup.
    AppendTextTrace(L"tray-hook: attaching tap handlers");
    if (auto notificationButton =
            FindChildByName(systemTrayFrameGrid, L"NotificationCenterButton")) {
      AppendTextTrace(L"tray-hook: NotificationCenterButton found");
      notificationButton.Tapped([](winrt::Windows::Foundation::IInspectable const&,
                                   winrt::Windows::UI::Xaml::Input::TappedRoutedEventArgs const&) {
        g_expectedFlyoutKind = 1;
        g_expectedFlyoutAtMs = NowMs();
        AppendTextTrace(L"tray-tap: notification centre button");
      });
    }
      if (auto controlButton = FindChildByName(systemTrayFrameGrid, L"ControlCenterButton")) {
        AppendTextTrace(L"tray-hook: ControlCenterButton found");
        controlButton.Tapped([](winrt::Windows::Foundation::IInspectable const&,
                                winrt::Windows::UI::Xaml::Input::TappedRoutedEventArgs const&) {
          g_expectedFlyoutKind = 2;
          g_expectedFlyoutAtMs = NowMs();
          AppendTextTrace(L"tray-tap: control centre button");
        });
      }
    }
  }
  if (systemTrayFrameGrid) {
    wchar_t markerPath[MAX_PATH] = {};
    if (GetTempPathW(MAX_PATH, markerPath) &&
        wcscat_s(markerPath, L"windock-tray-xaml") == 0 &&
        GetFileAttributesW(markerPath) != INVALID_FILE_ATTRIBUTES) {
      DeleteFileW(markerPath);
      TraceTraySubtree(systemTrayFrameGrid);
    }
  }
  if (!systemTrayFrameGrid) {
    Wh_Log(L"Failed to find SystemTrayFrameGrid in trayFrame");
    return false;
  }
  auto showDesktopButton = FindChildByName(systemTrayFrameGrid, L"ShowDesktopStack");
  if (!showDesktopButton) {
    Wh_Log(L"Failed to find ShowDesktopStack in systemTrayFrameGrid");
    return false;
  }
  auto taskbarBackground = FindChildByClassName(rootGridTaskBar, L"Taskbar.TaskbarBackground");
  if (!taskbarBackground) {
    Wh_Log(L"Failed to find Taskbar.TaskbarBackground in rootGridTaskBar");
    return false;
  }
  auto backgroundFillParent = FindChildByClassName(taskbarBackground, L"Windows.UI.Xaml.Controls.Grid");
  if (!backgroundFillParent) {
    Wh_Log(L"Failed to find backgroundFillParent in taskbarBackground");
    return false;
  }
  auto backgroundFillChild = FindChildByName(backgroundFillParent, L"BackgroundFill");
  if (!backgroundFillChild) {
    Wh_Log(L"Failed to find BackgroundFill in backgroundFillParent");
    return false;
  }
  auto notificationAreaIcons = FindChildByName(systemTrayFrameGrid, L"NotificationAreaIcons");
  if (!notificationAreaIcons) {
    Wh_Log(L"Failed to find NotificationAreaIcons in systemTrayFrameGrid");
    return false;
  }
  auto itemsPresenter = FindChildByClassName(notificationAreaIcons, L"Windows.UI.Xaml.Controls.ItemsPresenter");
  if (!itemsPresenter) {
    Wh_Log(L"Failed to find ItemsPresenter in notificationAreaIcons");
    return false;
  }
  auto stackPanel = FindChildByClassName(itemsPresenter, L"Windows.UI.Xaml.Controls.StackPanel");
  if (!stackPanel) {
    Wh_Log(L"Failed to find StackPanel in itemsPresenter");
    return false;
  }
  bool widgetPresent = IsTaskbarWidgetsEnabled();
  auto widgetElement = widgetPresent ? FindChildByClassName(taskbarFrameRepeater, L"Taskbar.AugmentedEntryPointButton") : nullptr;
  auto widgetMainView = widgetElement ? FindChildByName(widgetElement, L"ExperienceToggleButtonRootPanel") : widgetElement;
  widgetPresent = widgetPresent && widgetMainView != nullptr;
  auto widgetElementWidth = widgetPresent && widgetMainView ? widgetMainView.ActualWidth() : 0;
  // The button that hosts the widget is taller than the inner panel: its hover
  // rectangle spans the whole button. Centre on that, not on the inner panel.
  auto widgetElementHeight = widgetElement ? widgetElement.ActualHeight() : 0;
  if (widgetPresent && widgetElementWidth <= 0) {
    Wh_Log(L"Error: widgetPresent && widgetElementWidth<=0");
    return false;
  }
  auto widgetElementInnerChild = widgetPresent ? FindChildByClassName(widgetElement, L"Taskbar.TaskListButtonPanel") : nullptr;
  auto widgetElementVisibleWidth = widgetElementInnerChild ? widgetElementInnerChild.ActualWidth() : 0;
  auto widgetElementVisibleHeight = widgetElementInnerChild ? widgetElementInnerChild.ActualHeight() : 0;
  {
    FrameworkElement firstClusterButton = nullptr;
    EnumRepeaterChildElements(taskbarFrameRepeater, [&](FrameworkElement child) {
      if (!child || (widgetElement && child == widgetElement)) return false;
      firstClusterButton = child;
      return true;
    });
    ApplyDiagnosticTint(widgetElement, firstClusterButton);
  }
  if (widgetElementInnerChild && widgetElementVisibleWidth <= 0) {
    Wh_Log(L"Error: widgetElementInnerChild && widgetElementVisibleWidth<=0");
    return false;
  }
  if (widgetElementInnerChild && widgetElementVisibleHeight <= 0) {
    Wh_Log(L"Error: widgetElementInnerChild && widgetElementVisibleHeight<=0");
    return false;
  }
  auto overflowButton = FindChildByClassName(taskbarFrameRepeater, L"Taskbar.OverflowToggleButton");
  bool isOverflowing = overflowButton != nullptr && !IsWeirdFrameworkElement(overflowButton);
  double rootWidth = xamlRootContent.ActualWidth();
  state.lastRootWidth = static_cast<float>(rootWidth);
  if (!g_unloading && rootWidth < 100) {
    Wh_Log(L"root width is too small");
    return false;
  }
  // The start button: the leftmost repeater child that is neither the widget nor the tray. When
  // the shell pins it to the taskbar's left edge it is detached from the cluster (a huge gap after
  // it), and drawing it as part of the cluster put it outside the pill. Measure it so the model can
  // give it a section of its own.
  FrameworkElement startButtonElement = nullptr;
  double startButtonStart = 0.0;
  double startButtonWidth = 0.0;
  double secondClusterChildStart = 0.0;
  if (!g_unloading) {
    struct ClusterChild {
      FrameworkElement element;
      double left;
      double width;
    };
    std::vector<ClusterChild> members;
    EnumRepeaterChildElements(taskbarFrameRepeater, [&](FrameworkElement child) {
      if (!child || (widgetElement && child == widgetElement)) return false;
      if (trayFrame && IsDescendantOf(trayFrame, child)) return false;
      const double left = static_cast<double>(child.ActualOffset().x);
      const double width = static_cast<double>(child.ActualWidth());
      if (width <= 0) return false;
      members.push_back({child, left, width});
      return false;
    });
    std::sort(members.begin(), members.end(),
              [](ClusterChild const& a, ClusterChild const& b) { return a.left < b.left; });
    if (!members.empty()) {
      startButtonElement = members[0].element;
      startButtonStart = members[0].left;
      startButtonWidth = members[0].width;
      if (members.size() > 1) {
        secondClusterChildStart = members[1].left;
      }
    }
  }
  const double startButtonGap = secondClusterChildStart > 0.0
                                    ? secondClusterChildStart - (startButtonStart + startButtonWidth)
                                    : 0.0;
  const bool startButtonDetached =
      secondClusterChildStart > 0.0 && startButtonGap > startButtonWidth * 0.5;
  // The section is used when the shell has detached the button, or when the setting asks for it so
  // the path can be exercised on a machine where the shell leaves the button alone.
  const bool startButtonSection =
      startButtonElement && (startButtonDetached || g_settings.userDefinedPinStartButtonLeft);
  if (startButtonSection) {
    AppendApplyTrace(L"start-section", startButtonDetached ? 1.0 : 0.0,
                     static_cast<unsigned>(startButtonStart), startButtonWidth,
                     secondClusterChildStart, startButtonGap, 0.0, 0.0);
  }
  int childrenCountTaskbar = 0;
  FrameworkElement clusterTailElement{nullptr};
  double childrenWidthTaskbarDbl = CalculateValidChildrenWidth(
      taskbarFrameRepeater, childrenCountTaskbar, state, trayInRepeater ? trayFrame : nullptr,
      startButtonSection ? startButtonElement : nullptr, !fast, &clusterTailElement);
  // The shell keeps nudging the measured width by two or three dips after the slide has started, and
  // adopting those made the pill turn around at the end (727 -> 729). Changes under four dips are
  // treated as that jitter: the target holds, so the slide stays monotonic and never overshoots.
  if (state.lastMeasuredClusterWidth > 10.0 &&
      std::abs(childrenWidthTaskbarDbl - state.lastMeasuredClusterWidth) < kDockSizeHoldDip) {
    childrenWidthTaskbarDbl = state.lastMeasuredClusterWidth;
  }
  state.lastMeasuredClusterWidth = childrenWidthTaskbarDbl;
  // The shell animates the cluster's paint through composition while its layout values stand still,
  // so the tray is placed from the painted right edge. TransformToVisual to the root folds in the
  // composition offsets and XAML transforms, which is what the user sees.
  double clusterTailPaintRight = 0.0;
  if (clusterTailElement) {
    const auto tailBounds = clusterTailElement.TransformToVisual(xamlRootContent)
                                .TransformBounds(winrt::Windows::Foundation::Rect(
                                    0.0f, 0.0f,
                                    static_cast<float>(clusterTailElement.ActualWidth()),
                                    static_cast<float>(clusterTailElement.ActualHeight())));
    clusterTailPaintRight = tailBounds.X + tailBounds.Width;
  }
  if (!g_unloading && childrenWidthTaskbarDbl <= 0) {
    const int attempt = g_layoutRetryBudget.fetch_add(1) + 1;
    if (attempt <= kLayoutRetryLimit) {
      ApplySettingsDebounced(250);
    }
    Wh_Log(L"Error: childrenWidthTaskbarDbl <= 0 (retry %d/%d)", attempt,
           kLayoutRetryLimit);
    return false;
  }
  g_layoutRetryBudget = 0;
  signed int rightMostEdgeTaskbar = static_cast<signed int>((rootWidth / 2.0) + (childrenWidthTaskbarDbl / 2.0));
  unsigned int childrenWidthTaskbar = static_cast<unsigned int>(childrenWidthTaskbarDbl);
  if (!g_unloading && childrenCountTaskbar < 1) {
    Wh_Log(L"Error: childrenCountTaskbar < 1");
    return false;
  }
  if (!g_unloading && childrenWidthTaskbar <= 10) {
    Wh_Log(L"Error: childrenWidthTaskbar <= 10");
    return false;
  }
  if (!g_unloading && rightMostEdgeTaskbar < 0) {
    Wh_Log(L"Error: rightMostEdgeTaskbar < 0");
    return false;
  }
  bool rightMostEdgeChangedTaskbar = (state.lastTaskbarData.rightMostEdge != rightMostEdgeTaskbar);
  if (!isOverflowing && (rightMostEdgeChangedTaskbar || state.lastTaskbarData.rightMostEdge == 0.0)) {
    state.lastTaskbarData.childrenCount = childrenCountTaskbar;
    state.lastTaskbarData.rightMostEdge = rightMostEdgeTaskbar;
    state.lastTaskbarData.childrenWidth = childrenWidthTaskbar;
  }
  trayFrame.Clip(nullptr);
  // The 25H2 shell bottom-aligns the fixed-height tray frame (UWP Spy reports
  // VerticalAlignment 2 = Bottom with Height 50) inside the taller dock, which is
  // what makes the notification area look vertically off. The older shell centered
  // it - the main branch of this fork relies on that - so restore centering.
  EnsureTrayFrameCentered(trayFrame);
  EnsureTraySizeHandlers(trayFrame, systemTrayFrameGrid);
  if (trayFrame.GetValue(FrameworkElement::HorizontalAlignmentProperty()).as<winrt::Windows::Foundation::IReference<HorizontalAlignment>>().Value() == HorizontalAlignment::Center) {
    trayFrame.SetValue(FrameworkElement::HorizontalAlignmentProperty(), winrt::box_value(HorizontalAlignment::Right));
  }
  int childrenCountTray = 0;
  double trayFrameWidthDbl = CalculateValidChildrenWidth(systemTrayFrameGrid, childrenCountTray,
                                                        state, nullptr, nullptr, !fast);
  // The grid walk misses whatever the shell keeps outside it - on 26200 that is the clock, and the
  // reserved tray width came out ~107 logical pixels short, which pushed the tray out of the dock.
  // The frame's own width is the authoritative bound, so take whichever is larger.
  if (!g_unloading && trayFrame) {
    const double frameWidth = static_cast<double>(trayFrame.ActualWidth());
    if (frameWidth > trayFrameWidthDbl + 1.0) {
      AppendApplyTrace(L"tray-fallback", trayFrameWidthDbl, 0, frameWidth, 0.0, 0.0, 0.0, 0.0);
      trayFrameWidthDbl = frameWidth;
    }
  }
  if (!g_unloading && trayFrameWidthDbl <= 0) {
    Wh_Log(L"Error: trayFrameWidthDbl <= 0");
    return false;
  }
  if (!g_unloading && childrenCountTray <= 0) {
    Wh_Log(L"Error: childrenCountTray <= 0");
    return false;
  }
  DockInputs inputs;
  inputs.rootWidth = rootWidth;
  inputs.clusterWidth = childrenWidthTaskbarDbl;
  inputs.trayContentWidth = trayFrameWidthDbl;
  // The widget occupies its button, not the inner panel: the hover rectangle spans
  // the whole button (216 px on the reference machine) while the inner panel is
  // only 152 px wide. Using the inner width made the dock and the tray gap too
  // small by that difference.
  // A leftmost widget becomes a child of the repeater, so the cluster measurement already includes
  // it. Asking the visual tree settles that instead of assuming it from the setting.
  if (widgetElement && taskbarFrameRepeater) {
    inputs.widgetInCluster =
        winrt::Windows::UI::Xaml::Media::VisualTreeHelper::GetParent(widgetElement) ==
        taskbarFrameRepeater;
  }
  inputs.widgetLayoutWidth = widgetElementVisibleWidth;
  // Same quantity as widgetVisual.Size().x, read before the visual is created.
  inputs.widgetVisualWidth = widgetElementVisibleWidth;
  // Card 45 rev11: the ink insets. Both are measured on the tree, never written as constants, so a
  // different theme or DPI follows the shell instead of the numbers of this machine.
  {
    // Card 45 rev11: the ink insets, both from ActualOffset chains. TransformToVisual across these
    // subtrees returns non-finite values on this shell (the tray frame reported 1.#INF), and the
    // offset chain is what the layout itself uses, so it is both safer and closer to the truth.
    const double panelWidth =
        static_cast<double>(widgetMainView ? widgetMainView.ActualWidth() : 0.0);
    double widgetInk = std::numeric_limits<double>::quiet_NaN();
    if (widgetMainView) {
      // The weather card's content sits in a centred grid inside the panel; its inset is the sum of
      // the offsets down that chain (measured 13 dip: 10 + 3 inside a 152 dip panel).
      FrameworkElement content = FindChildByName(widgetMainView, L"WholeItemsPanel");
      if (!content) content = FindChildByName(widgetMainView, L"AugmentedEntryPointContentGrid");
      if (content) widgetInk = LayoutLeftOf(content, widgetMainView);
      if (!std::isfinite(widgetInk) || widgetInk < 0.5) {
        const InkExtent fallback = MeasureInkExtent(widgetMainView);
        if (std::isfinite(fallback.left)) widgetInk = fallback.left;
      }
    }
    if (std::isfinite(widgetInk) && widgetInk > 0.0) {
      inputs.widgetInkInset = std::clamp(widgetInk, 0.0, panelWidth > 0.0 ? panelWidth : widgetInk);
    }
    FrameworkElement trayInkRoot = trayFrame ? trayFrame : systemTrayFrameGrid;
    const double trayWidth = static_cast<double>(trayInkRoot ? trayInkRoot.ActualWidth() : 0.0);
    double trayInk = std::numeric_limits<double>::quiet_NaN();
    if (trayInkRoot) {
      for (PCWSTR name : {L"DateInnerTextBlock", L"TimeInnerTextBlock"}) {
        auto clockText = FindChildByName(trayInkRoot, name);
        if (!clockText) continue;
        const double clockWidth = static_cast<double>(clockText.ActualWidth());
        if (clockWidth < 1.0) continue;
        const double right = LayoutLeftOf(clockText, trayInkRoot) + clockWidth;
        const double inset = trayWidth - right;
        if (!std::isfinite(trayInk) || inset < trayInk) trayInk = inset;  // the rightmost wins
      }
      if (!std::isfinite(trayInk) || trayInk < 0.5) {
        const InkExtent fallback = MeasureInkExtent(trayInkRoot);
        if (std::isfinite(fallback.right) && fallback.right > 0.0) {
          trayInk = trayWidth - fallback.right;
        }
      }
    }
    if (std::isfinite(trayInk) && trayInk > 0.0) {
      inputs.trayInkInset = std::clamp(trayInk, 0.0, trayWidth > 0.0 ? trayWidth : trayInk);
    }
    // Diagnostic only. These two numbers used to shape the dock (the pill was shortened by their sum
    // and the widget was pulled left by one of them), which made the visible padding depend on the
    // widget's and the clock's content width. The dock is now exactly padding * 2 + the three section
    // boxes, so the insets are measured and reported but never fed back into the layout.
    if (g_layoutTraceEnabled) {
      wchar_t row[256];
      swprintf_s(row, L"inset: widgetRaw=%.2f widget=%.2f trayRaw=%.2f tray=%.2f panelW=%.2f frameW=%.2f",
                 widgetInk, inputs.widgetInkInset, trayInk, inputs.trayInkInset, panelWidth,
                 trayWidth);
      AppendTextTrace(row);
    }
  }
  // The panel's position inside the repeater, read from the layout tree.
  // ActualOffset is not usable here: the host button reports its animated offset
  // (0 or 44 depending on when it is sampled), so summing offsets made the widget
  // land 44 px off whenever the sample caught the other value. TransformToVisual
  // ignores animation offsets and returns the layout position the model needs.
  // Where the panel sits in the layout, with our own composition offset removed.
  //
  // Two sources were tried and both failed: ActualOffset alone reports the host
  // button's offset, which alternates between 0 and 44 depending on when it is
  // sampled (a tree dump caught both values), so the widget was placed 44 px off at
  // random; TransformToVisual alone folds in the composition offset we applied
  // ourselves, which fed the measurement back into the next calculation.
  //
  // Subtracting the applied offset from the transform gives the layout position
  // itself, so the formula below lands the panel on its target no matter what the
  // shell did to the button in between.
  double widgetDefaultStart = 0.0;
  {
    // The host's Margin is deliberately NOT added: the settled trace showed the widget
    // landing 44 px left of its target when it was, i.e. the composition offset is
    // applied on top of the panel's layout position (6) and the host's margin does not
    // move that base. Adding it over-corrected and produced the wide gap.
    const double hostX =
        widgetElement ? static_cast<double>(widgetElement.ActualOffset().x) : 0.0;
    const double panelX =
        widgetElementInnerChild
            ? static_cast<double>(widgetElementInnerChild.ActualOffset().x)
            : 0.0;
    double slideNow = 0.0;
    if (widgetMainView) {
      if (auto visualNow = winrt::Windows::UI::Xaml::Hosting::
              ElementCompositionPreview::GetElementVisual(widgetMainView)) {
        slideNow = static_cast<double>(visualNow.Offset().x);
      }
    }
    const bool slideIdle =
        std::abs(g_lastAppliedOffsets[2]) < 1e8 &&
        std::abs(slideNow - g_lastAppliedOffsets[2]) <= 0.5;
    const bool structureChanged =
        state.widgetDefaultStartKey != static_cast<double>(childrenWidthTaskbar);
    // Only the shell's own layout is a valid sample. The host's offset is 0 until the
    // shell arranges the repeater (which happens after this call), so caching that 0
    // would bake in a 44 px error - that is exactly what put the widget on top of the
    // start button. Until a stable sample is available, use the live value for this
    // apply and keep the cache unset.
    // Sample live every apply. Caching was tried and is wrong here: the host's offset
    // is 0 in the steady state of this build but the shell sets 44 while the widget
    // animates in, and a cache sampled in the other state bakes in a 44 px error that
    // puts the widget on top of the start button. Using the live value makes the
    // formula correct at the moment it is applied; if the shell moves the host
    // afterwards, the next apply corrects it.
    (void)structureChanged;
    (void)slideIdle;
    state.widgetDefaultStart = hostX + panelX;
    state.widgetDefaultStartKey = static_cast<double>(childrenWidthTaskbar);
    widgetDefaultStart = state.widgetDefaultStart;
    AppendApplyTrace(L"widget-measure", widgetDefaultStart, (unsigned)hostX,
                     panelX, slideNow, g_lastAppliedOffsets[2], slideIdle ? 1.0 : 0.0,
                     0.0);
  }
  // The shell does not always centre the cluster: the tree caught it laying the cluster
  // out for one width and then 22 px away for another, so root/2 - cluster/2 was 22 px
  // off. The first cluster child's layout offset is exact for whatever it decided.
  {
    double measuredClusterStart = 0.0;
    EnumRepeaterChildElements(taskbarFrameRepeater, [&](FrameworkElement child) {
      if (!child || (widgetElement && child == widgetElement)) return false;
      if (trayFrame && IsDescendantOf(trayFrame, child)) return false;
      if (startButtonSection && child == startButtonElement) return false;
      measuredClusterStart = static_cast<double>(child.ActualOffset().x);
      return true;
    });
    inputs.clusterDefaultStart = measuredClusterStart;
  }
  inputs.widgetDefaultStart = widgetDefaultStart;
  inputs.showDesktopWidth =
      g_settings.userDefinedIgnoreShowDesktopButton ? showDesktopButton.ActualWidth() : 0.0;
  inputs.widgetPresent = widgetPresent;
  inputs.widgetLeftmost = g_settings.userDefinedWidgetLeftmost;
  inputs.trayInRepeater = trayInRepeater;
  inputs.startButtonSection = startButtonSection;
  inputs.startButtonWidth = startButtonWidth;
  inputs.startButtonDefaultStart = startButtonStart;
  inputs.padding = g_settings.userDefinedTaskbarBackgroundHorizontalPadding;
  inputs.trayGap = g_settings.userDefinedTrayTaskGap;

  // Readiness: refuse to place anything from half-arranged data. This replaces
  // the old tolerance gate, which compared a root-space position against a
  // composition offset and therefore never fired.
  const bool inputsReady = inputs.rootWidth >= 100 && inputs.clusterWidth > 10 &&
                           inputs.trayContentWidth > 0 && inputs.padding >= 0 &&
                           (!inputs.widgetPresent ||
                            (inputs.widgetLayoutWidth > 0 && inputs.widgetVisualWidth > 0));
  if (!g_unloading && !inputsReady) {
    Wh_Log(L"layout not ready: root=%.1f cluster=%.1f tray=%.1f widget=%d/%.1f/%.1f",
           inputs.rootWidth, inputs.clusterWidth, inputs.trayContentWidth,
           inputs.widgetPresent ? 1 : 0, inputs.widgetLayoutWidth,
           inputs.widgetVisualWidth);
    return false;
  }

  DockLayout layout = ComputeDockLayout(inputs);
  // Every number the layout was built from, in the trace rather than only in Wh_Log (which needs
  // the Windhawk GUI to be attached before it goes anywhere). The fields are positional:
  //   model:      cluster=clusterWidth   childrenWidth=widgetInCluster (0/1)
  //               offsets=widgetLayoutWidth,widgetVisualWidth,widgetDefaultStart
  //               dock=dockWidth   dockLeft=trayGap
  //   model-tray: cluster=trayContentWidth   childrenWidth=trayWidth
  //               offsets=trayGapWithWidget,clusterDefaultStart,dockLeft
  //               dock=dockWidth   dockLeft=padding
  AppendApplyTrace(L"model", inputs.clusterWidth, inputs.widgetInCluster ? 1u : 0u,
                   inputs.widgetLayoutWidth, inputs.widgetVisualWidth,
                   inputs.widgetDefaultStart, layout.dockWidth,
                   static_cast<double>(inputs.trayGap));
  AppendApplyTrace(L"model-tray", inputs.trayContentWidth, (unsigned)layout.trayWidth,
                   layout.trayGapWithWidget, inputs.clusterDefaultStart, layout.dockLeft,
                   layout.dockWidth, static_cast<double>(layout.padding));

  // While the shell animates the cluster's width (a program opening or closing) the dock follows it
  // frame by frame instead of waiting for the final value: leader ruling on card #21 is that the
  // gap between the last cluster button and the tray arrow must hold on every frame, even though the
  // total motion then lasts as long as the shell's own animation. The follow loop below re-measures
  // and re-applies every 15 ms until the width stops moving; the full passes only start it.
  // The dock tracks the shell's width every 15 ms inside the transition window. The width itself is
  // the sum of the button widths, so the target is monotonic and cannot overshoot; what the dense
  // trace showed is that animating the tray separately from the shell's own button animation leaves
  // the cluster-to-tray gap swinging between -43 and +64 dip, which the user rejects. Writing the
  // absolute values on every pass of the window keeps both edges on the same measurement.
  // The dock moves as one eased slide: the pill's size and offset, the cluster's offset and the
  // tray's transform all follow the same kDockSlideMs cubic ease-out from the same start, the way
  // reference/ilo.wh.cpp drives its pieces (11812-11836, 22362-22391). Nothing is written per pass,
  // so no separate timeline can drift away from the others.
  const bool direct = fast;

  // Refuse to chase a width the shell is still moving. A settings change that re-creates the widget
  // host (WidgetLeftmost above all) makes the shell lay the cluster out across almost the whole
  // taskbar for a few passes - measured 353 -> 966.5 on 26200, held for about half a second - and
  // the dock is exactly as wide as its contents, so applying that built a nearly full-width pill.
  // A dock width that jumps by more than kUnstableJumpRatio therefore has to hold for
  // kUnstableSettleMs before it is applied, and another apply is requested meanwhile. Small changes
  // (a button appearing, a different gap) still go through immediately, and a re-apply of the width
  // already in effect is never delayed - that is what puts the sections back after the shell wipes
  // their offsets.
  {
    const double appliedDock = static_cast<double>(state.lastTargetWidth);
    const bool dockJumps =
        !g_unloading && !g_settings.userDefinedFullWidthTaskbarBackground && appliedDock > 0.0 &&
        std::abs(layout.dockWidth - appliedDock) > appliedDock * kUnstableJumpRatio;
    if (dockJumps) {
      const auto now = std::chrono::steady_clock::now();
      if (state.pendingDockWidth <= 0.0 ||
          std::abs(layout.dockWidth - state.pendingDockWidth) > 0.5) {
        state.pendingDockWidth = layout.dockWidth;
        state.pendingDockSince = now;
      }
      const auto waited = std::chrono::duration_cast<std::chrono::milliseconds>(
          now - state.pendingDockSince);
      if (waited.count() < kUnstableSettleMs) {
        AppendTextTrace(L"bail: dock width still settling");
        ApplySettingsDebounced(200);
        return false;
      }
    }
    state.pendingDockWidth = 0.0;
  }
  const double offsetTaskbar = DockSectionOffset(layout, DockSection::Taskbar);
  // Publish this apply's dock right edge and re-assert the flyout before the "nothing
  // changed" gate can return. The gate skips most applies, and the flyout is positioned from
  // the value published here: publishing it later meant the flyout used the previous apply's
  // edge, which is why it kept landing 22 px past the dock.
  g_dockRightEdgeForFlyout =
      static_cast<int>((inputs.rootWidth - layout.dockWidth) / 2.0 + layout.dockWidth);
  if constexpr (kEnableFlyoutAlignment) {
    // Serve that value to the sandboxed flyout hosts; idempotent.
    StartDockEdgePipeServer();
    StartFlyoutWorker();
  }
  PublishDockRightEdge(g_dockRightEdgeForFlyout.load());
  if (!g_unloading) {
    // The shell positions its flyouts from ShellExperienceHost.exe, so this instance never
    // sees the window through its own SetWindowPos hook: it has to go and find it. Moving
    // another process's window is allowed, and this instance is the one that knows the
    // dock's right edge.
    if (!g_notificationCenterWnd) {
      g_notificationCenterWnd = FindNotificationCenterWindow();
    }
    if (!g_controlCenterWnd) {
      g_controlCenterWnd = FindControlCenterWindow();
    }
    {
      wchar_t markerPath[MAX_PATH] = {};
      if (GetTempPathW(MAX_PATH, markerPath) &&
          wcscat_s(markerPath, L"windock-seh-windows") == 0 &&
          GetFileAttributesW(markerPath) != INVALID_FILE_ATTRIBUTES) {
        DeleteFileW(markerPath);
        TraceShellExperienceHostWindows();
      }
    }
    // One line per apply with everything that decides the outcome: handle present, where the
    // window is now, and where it should go. Pairing separate lines was guesswork because the
    // applies interleave.
    RECT flyoutRect{};
    const bool haveFlyout = g_notificationCenterWnd != nullptr;
    if (haveFlyout) {
      GetWindowRect(g_notificationCenterWnd, &flyoutRect);
    }
    const double flyoutWidth = haveFlyout ? (flyoutRect.right - flyoutRect.left) : 0.0;
    const double flyoutTargetX =
        haveFlyout ? (g_dockRightEdgeForFlyout.load() * 2.0 - flyoutWidth) : 0.0;
    AppendApplyTrace(L"flyout-state", g_dockRightEdgeForFlyout.load(),
                     (unsigned)(haveFlyout ? flyoutRect.left : 0), flyoutTargetX,
                     haveFlyout && IsWindowVisible(g_notificationCenterWnd) ? 1.0 : 0.0,
                     flyoutWidth, 0.0, 0.0);
    if (g_notificationCenterWnd && IsWindowVisible(g_notificationCenterWnd)) {
      SyncNotificationCenterWindowPosition(false);
    }
    if (g_controlCenterWnd && IsWindowVisible(g_controlCenterWnd)) {
      SyncControlCenterWindowPosition(false);
    }
  }
  {
    // One line, one call: if these three numbers do not agree with each other, the
    // layout the offset came from is not the layout that gets logged.
    auto* tb = FindDockSection(layout, DockSection::Taskbar);
    AppendApplyTrace(L"delta-check", inputs.clusterWidth,
                     tb ? (unsigned)tb->defaultStart : 0, offsetTaskbar,
                     tb ? tb->targetStart : 0.0, tb ? tb->width : 0.0, 0.0, 0.0);
  }
  const double offsetTray = DockSectionOffset(layout, DockSection::Tray);
  const double offsetWidget = DockSectionOffset(layout, DockSection::Widget);
  if (auto* widgetSection = FindDockSection(layout, DockSection::Widget)) {
    state.widgetTargetAbs = widgetSection->targetStart;
  }
  const double offsetStartButton = DockSectionOffset(layout, DockSection::StartButton);
  // The repeater's own composition offset does not survive the shell's arrange, so
  // the cluster is moved through the arrange hook instead. Publish the delta there.
  g_taskbarClusterDeltaX = offsetTaskbar;
  g_taskbarClusterDeltaValid = true;
  float showDesktopButtonWidth = static_cast<float>(inputs.showDesktopWidth);
  bool widgetLeftmost = layout.widgetLeftmost;
  // True when the widget changes sides of the cluster in this apply. Its slide would then have to
  // pass over the app buttons, and the widget is painted above them, so the move is replaced by a
  // jump plus a fade (see the animation block below).
  const bool widgetSwappedSides =
      state.lastAppliedWidgetLeftmost >= 0 &&
      state.lastAppliedWidgetLeftmost != (widgetLeftmost ? 1 : 0);
  state.lastAppliedWidgetLeftmost = widgetLeftmost ? 1 : 0;
  int trayGapPlusExtras = static_cast<int>(layout.trayGapWithWidget);
  const unsigned int trayFrameWidth = static_cast<unsigned int>(layout.trayWidth);
  if (!g_unloading && childrenCountTray == 0) {
    Wh_Log(L"Error: childrenCountTray == 0");
    return false;
  }
  if (!g_unloading && trayFrameWidth <= 1) {
    Wh_Log(L"Error: trayFrameWidth <= 1");
    return false;
  }
  float newXOffsetTray = static_cast<float>(offsetTray);
  // tray animations
  auto systemTrayFrameGridVisual = winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::GetElementVisual(systemTrayFrameGrid);
  if (!systemTrayFrameGridVisual) {
    Wh_Log(L"Error: !SystemTrayFrameGridVisual");
    return false;
  }
  auto originalOffset = systemTrayFrameGridVisual.Offset();
  if (state.initOffsetX == -1) {
    state.initOffsetX = originalOffset.x;
  }
  auto taskbarFrameRepeaterVisual = winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::GetElementVisual(taskbarFrameRepeater);
  if (!taskbarFrameRepeaterVisual) {
    Wh_Log(L"Error: !taskbarFrameRepeaterVisual");
    return false;
  }
  RememberUiDispatcherQueue();
  RefreshCachedFlyoutSettings();
  {
    // Runs at the very top of ApplyStyle, before any early return: a diagnostic that sits
    // later in the function never fires when a guard or the "nothing changed" gate bails.
    wchar_t markerPath[MAX_PATH] = {};
    if (GetTempPathW(MAX_PATH, markerPath) &&
        wcscat_s(markerPath, L"windock-seh-windows") == 0 &&
        GetFileAttributesW(markerPath) != INVALID_FILE_ATTRIBUTES) {
      DeleteFileW(markerPath);
      TraceShellExperienceHostWindows();
    }
  }
  {
    // Entry sample: proves whether ApplyStyle ran and what the gate will compare.
    wchar_t markerPath[MAX_PATH] = {};
    if (GetTempPathW(MAX_PATH, markerPath) &&
        wcscat_s(markerPath, L"windock-dump-tree") == 0 &&
        GetFileAttributesW(markerPath) != INVALID_FILE_ATTRIBUTES) {
      wchar_t entry[512];
      swprintf_s(entry,
                 L"apply-entry: cluster=%.1f childrenWidth=%u lastChildrenWidth=%.1f"
                 L" lastOffsets=%.1f,%.1f,%.1f model=%.1f,%.1f,%.1f\r\n",
                 inputs.clusterWidth, childrenWidthTaskbar,
                 state.lastChildrenWidthTaskbar, g_lastAppliedOffsets[0],
                 g_lastAppliedOffsets[1], g_lastAppliedOffsets[2], offsetTaskbar,
                 offsetTray, offsetWidget);
      HANDLE entryFile = CreateFileW(
          (std::wstring(GetTempPathDir()) + L"windock-apply-entry.txt").c_str(),
          FILE_APPEND_DATA, 0, nullptr, OPEN_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);
      if (entryFile != INVALID_HANDLE_VALUE) {
        int bytes = WideCharToMultiByte(CP_UTF8, 0, entry, -1, nullptr, 0, nullptr,
                                        nullptr);
        std::string utf8(static_cast<size_t>(bytes), '\0');
        WideCharToMultiByte(CP_UTF8, 0, entry, -1, utf8.data(), bytes, nullptr,
                            nullptr);
        DWORD written = 0;
        WriteFile(entryFile, utf8.data(), (DWORD)utf8.size(), &written, nullptr);
        CloseHandle(entryFile);
      }
    }
  }
  float targetTaskFrameOffsetX = static_cast<float>(offsetTaskbar);
  // R25 single clock: the model is the rig's own endpoint record. Nothing else feeds the
  // comparison, and the visuals only have to match the endpoint the rig last wrote.
  const double nextWidth = static_cast<double>(g_settings.userDefinedFullWidthTaskbarBackground
                                                   ? rootWidth
                                                   : static_cast<double>(layout.dockWidth));
  const double nextLeft = static_cast<double>((rootWidth - nextWidth) / 2.0);
  const double nextPadding = layout.padding;
  const bool nextWidgetPresent = inputs.widgetPresent;
  const bool nextWidgetLeftmost = layout.widgetLeftmost;
  const double nextWidgetWidth = nextWidgetPresent ? inputs.widgetLayoutWidth : 0.0;
  const double nextWidgetGap = nextWidgetPresent ? static_cast<double>(inputs.trayGap) : 0.0;
  const double nextClusterWidth = inputs.clusterWidth;
  const double nextClusterGap = static_cast<double>(inputs.trayGap);
  const double nextTrayWidth = inputs.trayContentWidth;
  const RigSample nextSample{nextLeft, nextWidth, nextPadding, nextWidgetWidth, nextWidgetGap,
                             nextClusterWidth, nextClusterGap, nextTrayWidth,
                             nextWidgetLeftmost, nextWidgetPresent};
  const RigSections nextSec = ComputeRigSections(nextSample);
  const bool modelUnchanged =
      state.rigSegId > 0 &&
      state.rigToWidgetLeftmost == nextWidgetLeftmost &&
      state.rigToWidgetPresent == nextWidgetPresent &&
      std::abs(state.rigToLeft - nextLeft) <= 0.5 &&
      std::abs(state.rigToWidth - nextWidth) <= 0.5 &&
      std::abs(state.rigToPadding - nextPadding) <= 0.5 &&
      std::abs(state.rigToWidgetWidth - nextWidgetWidth) <= 0.5 &&
      std::abs(state.rigToWidgetGap - nextWidgetGap) <= 0.5 &&
      std::abs(state.rigToClusterWidth - nextClusterWidth) <= 0.5 &&
      std::abs(state.rigToClusterGap - nextClusterGap) <= 0.5 &&
      std::abs(state.rigToTrayWidth - nextTrayWidth) <= 0.5 &&
      childrenWidthTaskbar == state.lastChildrenWidthTaskbar &&
      trayFrameWidth == state.lastTrayFrameWidth;
  auto rootGridVisualNow =
      rootGridTaskBar
          ? winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::GetElementVisual(
                rootGridTaskBar)
          : nullptr;
  const double clusterLeftEnd = nextSec.clusterLeft;
  const double layoutAtGate =
      startButtonElement ? LayoutLeftInRoot(startButtonElement, xamlRootContent)
                         : std::numeric_limits<double>::quiet_NaN();
  state.hitRgnHwnd = FindTaskbarWndForMonitor(monitorName);
  // R27: vertical targets measured from the live tree on every apply. The pill paints at the top
  // of the taskbar frame; the sections' native slot is the shell's repeater inset. Each carrier is
  // solved from the measured pill rect and the section's own measured height / offsets - never
  // from a shared constant.
  bool vTargetsValid = false;
  double vRootTopDip = 0.0;
  double vDpiScale = 1.0;
  double vPillHeight = 0.0;
  double vPillLocalTop = 0.0;
  double vPillCenterGeo = 0.0;
  double vPillCenterReport = 0.0;
  double vDesiredRepeaterY = 0.0;
  double vDesiredWidgetY = 0.0;
  double vDesiredTrayGridY = 0.0;
  double vDesiredTrayHostY = 0.0;
  double vRepeaterOwnYNow = 0.0;
  double vWidgetOwnYNow = 0.0;
  double vTrayGridYNow = 0.0;
  double vTrayHostYNow = 0.0;
  double vMeasuredTrayLayoutY = 0.0;
  {
    RECT taskbarRect{};
    HWND taskbarWnd = FindCurrentProcessTaskbarWnd();
    const bool haveRect =
        taskbarWnd && GetWindowRect(taskbarWnd, &taskbarRect) &&
        taskbarRect.right > taskbarRect.left && rootWidth > 0.0;
    const double scale =
        haveRect ? static_cast<double>(taskbarRect.right - taskbarRect.left) / rootWidth : 0.0;
    const double vTargetHeightRaw =
        (!g_settings.userDefinedFullWidthTaskbarBackground ? g_settings.userDefinedTaskbarHeight
                                                           : xamlRootContent.ActualHeight());
    const double vClipHeightFallback =
        static_cast<double>(vTargetHeightRaw) +
        (g_settings.userDefinedFlatTaskbarBottomCorners
             ? static_cast<double>(vTargetHeightRaw) -
                   static_cast<double>(g_settings.userDefinedTaskbarCornerRadius)
             : 0.0);
    const double measuredPillHeight =
        state.pillShapeVisual ? static_cast<double>(state.pillShapeVisual.Size().y) : 0.0;
    double measuredPillShapeOffsetY = 0.0;
    double measuredPillGeometryOffsetY = 0.0;
    if (state.pillShapeVisual) measuredPillShapeOffsetY = state.pillShapeVisual.Offset().y;
    if (state.pillGeometry) measuredPillGeometryOffsetY = state.pillGeometry.Offset().y;
    const double backgroundFillCompY =
        (backgroundFillChild && xamlRootContent)
            ? CompositionOffsetYInRoot(backgroundFillChild, xamlRootContent)
            : 0.0;
    const double clusterHeight =
        startButtonElement ? static_cast<double>(startButtonElement.ActualHeight()) : 0.0;
    const double widgetHeight =
        (widgetPresent && widgetMainView) ? static_cast<double>(widgetMainView.ActualHeight()) : 0.0;
    const double trayHeight =
        systemTrayFrameGrid ? static_cast<double>(systemTrayFrameGrid.ActualHeight()) : 0.0;
    vRepeaterOwnYNow = taskbarFrameRepeaterVisual
                           ? static_cast<double>(taskbarFrameRepeaterVisual.Offset().y)
                           : 0.0;
    const double repeaterActualY =
        taskbarFrameRepeater ? static_cast<double>(taskbarFrameRepeater.ActualOffset().y) : 0.0;
    winrt::Windows::UI::Composition::Visual panelVisualNow{nullptr};
    if (widgetPresent && widgetMainView) {
      panelVisualNow =
          winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::GetElementVisual(
              widgetMainView);
    }
    if (panelVisualNow) vWidgetOwnYNow = static_cast<double>(panelVisualNow.Offset().y);
    vTrayGridYNow = systemTrayFrameGrid ? static_cast<double>(TrayRenderShiftY(systemTrayFrameGrid)) : 0.0;
    vTrayHostYNow = trayHost ? static_cast<double>(trayHost.Translation().y) : 0.0;
    vMeasuredTrayLayoutY =
        (systemTrayFrameGrid && xamlRootContent)
            ? LayoutTopInRoot(systemTrayFrameGrid, xamlRootContent)
            : 0.0;
    if (haveRect && scale > 0.01 && backgroundFillChild && systemTrayFrameGrid &&
        startButtonElement && widgetPresent && widgetMainView) {
      vDpiScale = scale;
      vRootTopDip = static_cast<double>(taskbarRect.top) / scale;
      vPillHeight = measuredPillHeight > 0.5 ? measuredPillHeight : vClipHeightFallback;
      vPillLocalTop = backgroundFillCompY + measuredPillShapeOffsetY + measuredPillGeometryOffsetY;
      vPillCenterGeo = vPillLocalTop + vPillHeight / 2.0;
      // Painted pixels are half-open in geometry, the evidence convention counts the centre of
      // the last lit pixel row; report that centre so the trace matches the pixel arm at 2x DPI
      // (50 dip = 100 px rows -> geometric 923.00, reported 922.75).
      vPillCenterReport =
          vRootTopDip + vPillLocalTop + (vPillHeight - 1.0 / vDpiScale) / 2.0;
      PublishDockGapReservation(taskbarWnd, vDpiScale, vRootTopDip + vPillLocalTop,
                                vRootTopDip + vPillLocalTop + vPillHeight);
      // Cluster / repeater: keep the start button's own animated offset and the ancestors above the
      // repeater, swap only the repeater's composition Y so the start button rect is centred on
      // the pill.
      if ((clusterHeight > 0.5 && trayHeight > 0.5 && widgetHeight > 0.5)) {
        const double startCompSum =
            CompositionOffsetYInRoot(startButtonElement, xamlRootContent);
        const double clusterOther = startCompSum - vRepeaterOwnYNow;
        vDesiredRepeaterY = vPillCenterGeo - clusterHeight / 2.0 - clusterOther;
        // Widget: its panel's own Offset.y is relative to the host and the (new) repeater offset.
        const double widgetCompSum =
            CompositionOffsetYInRoot(widgetMainView, xamlRootContent);
        const double widgetOther = widgetCompSum - vWidgetOwnYNow - vRepeaterOwnYNow;
        vDesiredWidgetY =
            vPillCenterGeo - widgetHeight / 2.0 - widgetOther - vDesiredRepeaterY;
        // Tray paint follows grid.RenderTransform.Y from the frame origin (detached surface ignores
        // the repeater offset and host Translation); input additionally gets host Translation.y.
        // Put the painted rect on the pill centre, and make the XAML transform land on the same
        // top: layout + hostY + gridRTY == hostY == -layout.
        vDesiredTrayGridY = vPillCenterGeo - trayHeight / 2.0;
        // Raw XAML tray layout follows the repeater's displayed Y. Cancel that raw top on the
        // host so input rect = raw + hostY + gridRTY lands on the painted top (gridRTY).
        const double trayCompSum =
            CompositionOffsetYInRoot(systemTrayFrameGrid, xamlRootContent);
        const double trayRawDesired = trayCompSum - vRepeaterOwnYNow + vDesiredRepeaterY;
        vDesiredTrayHostY = -trayRawDesired;
        vTargetsValid = std::isfinite(vDesiredRepeaterY) && std::isfinite(vDesiredWidgetY) &&
                        std::isfinite(vDesiredTrayGridY) && std::isfinite(vDesiredTrayHostY) &&
                        std::isfinite(vPillCenterReport);
      }
    }
  }
  if (!g_unloading && vTargetsValid) {
    state.vAlignValid = true;
    state.vAlignTargetRepeaterY = vDesiredRepeaterY;
    state.vAlignTargetWidgetY = vDesiredWidgetY;
    state.vAlignTargetTrayGridY = vDesiredTrayGridY;
    state.vAlignTargetTrayHostY = vDesiredTrayHostY;
  } else if (g_unloading) {
    state.vAlignValid = false;
  }
  auto EmitVAlignGate = [&]() {
    if (g_unloading) return;
    auto pinch = [](double value) { return std::isfinite(value) ? value : 0.0; };
    const bool haveMeasurements =
        vTargetsValid && state.pillShapeVisual && backgroundFillChild && widgetPresent &&
        widgetMainView && startButtonElement && systemTrayFrameGrid && xamlRootContent;
    double widgetCenterY = std::numeric_limits<double>::quiet_NaN();
    double clusterCenterY = std::numeric_limits<double>::quiet_NaN();
    double trayCenterY = std::numeric_limits<double>::quiet_NaN();
    double pillCenterY = std::numeric_limits<double>::quiet_NaN();
    double widgetWrittenY = std::numeric_limits<double>::quiet_NaN();
    double repeaterWrittenY = std::numeric_limits<double>::quiet_NaN();
    double trayGridWrittenY = std::numeric_limits<double>::quiet_NaN();
    double trayHostWrittenY = std::numeric_limits<double>::quiet_NaN();
    if (haveMeasurements) {
      const auto panelVisualRead =
          winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::GetElementVisual(
              widgetMainView);
      const double pillHeightNow =
          state.pillShapeVisual ? static_cast<double>(state.pillShapeVisual.Size().y) : 0.0;
      const double pillTopNow =
          CompositionOffsetYInRoot(backgroundFillChild, xamlRootContent) +
          (state.pillShapeVisual ? static_cast<double>(state.pillShapeVisual.Offset().y) : 0.0) +
          (state.pillGeometry ? static_cast<double>(state.pillGeometry.Offset().y) : 0.0);
      pillCenterY = vRootTopDip + pillTopNow + (pillHeightNow - 1.0 / vDpiScale) / 2.0;
      widgetCenterY = vRootTopDip +
                      CompositionOffsetYInRoot(widgetMainView, xamlRootContent) +
                      static_cast<double>(widgetMainView.ActualHeight()) / 2.0;
      clusterCenterY = vRootTopDip +
                       CompositionOffsetYInRoot(startButtonElement, xamlRootContent) +
                       static_cast<double>(startButtonElement.ActualHeight()) / 2.0;
      const double trayHostRead = trayHost ? trayHost.Translation().y : 0.0;
      trayCenterY = vRootTopDip + CompositionOffsetYInRoot(systemTrayFrameGrid, xamlRootContent) +
                    static_cast<double>(trayHostRead) +
                    static_cast<double>(TrayRenderShiftY(systemTrayFrameGrid)) +
                    static_cast<double>(systemTrayFrameGrid.ActualHeight()) / 2.0;
      widgetWrittenY = panelVisualRead ? static_cast<double>(panelVisualRead.Offset().y) : 0.0;
      repeaterWrittenY = taskbarFrameRepeaterVisual
                             ? static_cast<double>(taskbarFrameRepeaterVisual.Offset().y)
                             : 0.0;
      trayGridWrittenY = static_cast<double>(TrayRenderShiftY(systemTrayFrameGrid));
      trayHostWrittenY = static_cast<double>(trayHostRead);
    }
    const double dW = std::abs(widgetCenterY - pillCenterY);
    const double dC = std::abs(clusterCenterY - pillCenterY);
    const double dT = std::abs(trayCenterY - pillCenterY);
    const double dX = std::max({widgetCenterY, clusterCenterY, trayCenterY}) -
                      std::min({widgetCenterY, clusterCenterY, trayCenterY});
    const bool vOk = haveMeasurements && std::isfinite(dW) && std::isfinite(dC) &&
                     std::isfinite(dT) && std::isfinite(dX) && dW <= 1.0 && dC <= 1.0 &&
                     dT <= 1.0 && dX <= 1.0;
    // R27 gate vocabulary is strictly OK|FAIL. The first startup segment runs before the shell's
    // first presented layout, so a base-value OK there is not yet proven by pixels; classify that
    // unproven transient as FAIL (never OK) and attach the measured carriers plus the reason.
    // A real measured over-limit failure also stays FAIL. No third result word is emitted.
    const bool vUnproven =
        state.rigSegId == 1 && state.rigStartMs > 0 && (NowMs() - state.rigStartMs) < 300;
    const bool vPass = vOk && !vUnproven;
    wchar_t vrow[448];
    if (haveMeasurements) {
      swprintf_s(vrow,
                 L"v-align: widget=%.2f cluster=%.2f tray=%.2f pill=%.2f dW=%.2f dC=%.2f "
                 L"dT=%.2f dX=%.2f result=%s",
                 widgetCenterY, clusterCenterY, trayCenterY, pillCenterY, dW, dC, dT, dX,
                 vPass ? L"OK" : L"FAIL");
    } else {
      swprintf_s(vrow,
                 L"v-align: widget=%.2f cluster=%.2f tray=%.2f pill=%.2f dW=%.2f dC=%.2f "
                 L"dT=%.2f dX=%.2f result=FAIL",
                 pinch(widgetCenterY), pinch(clusterCenterY), pinch(trayCenterY),
                 pinch(pillCenterY), pinch(dW), pinch(dC), pinch(dT), pinch(dX));
    }
    if (!vPass) {
      wchar_t carriers[320];
      swprintf_s(carriers,
                 L" carriers: widgetOffsetY=%.2f repeaterOffsetY=%.2f trayGridRTY=%.2f "
                 L"trayHostTY=%.2f reason=%s",
                 pinch(widgetWrittenY), pinch(repeaterWrittenY), pinch(trayGridWrittenY),
                 pinch(trayHostWrittenY),
                 haveMeasurements && vOk ? L"startup-pre-present" : L"measured-over-limit");
      wcscat_s(vrow, carriers);
    }
    AppendTextTrace(vrow);
  };
  const double trayLeftEnd = nextSec.trayLeft;
  const double trayLayoutAtGate = LayoutLeftInRoot(systemTrayFrameGrid, xamlRootContent);
  const bool visualsHold =
      state.rigSegId > 0 &&
      (!rootGridVisualNow || !std::isfinite(layoutAtGate) ||
       std::abs(rootGridVisualNow.Offset().x -
                static_cast<float>(clusterLeftEnd - layoutAtGate)) <= 0.5f) &&
      (!std::isfinite(trayLayoutAtGate) ||
       std::abs(systemTrayFrameGridVisual.Offset().x -
                static_cast<float>(trayLeftEnd - trayLayoutAtGate)) <= 0.5f) &&
      std::abs(taskbarFrameRepeaterVisual.Offset().x) <= 0.5f;
  AppendApplyTrace(L"gate", modelUnchanged ? 1.0 : 0.0, visualsHold ? 1 : 0,
                   g_lastAppliedOffsets[0], g_lastAppliedOffsets[2], offsetTaskbar,
                   offsetWidget, 0.0);
  if (!forcedByDiagnostic && !g_invalidateDimensions && !g_unloading && modelUnchanged &&
      visualsHold) {
    // Y deviation is owned by the independent carrier helper; it never influences the gate above,
    // never arms/restarts a horizontal rig segment and never runs the full ApplyStyle path.
    ReassertVerticalCarriers(state, L"gate-early");
    if (backgroundFillChild && xamlRootContent) {
      state.pillLocalTopDip =
          CompositionOffsetYInRoot(backgroundFillChild, xamlRootContent) +
          (state.pillShapeVisual ? static_cast<double>(state.pillShapeVisual.Offset().y) : 0.0) +
          (state.pillGeometry ? static_cast<double>(state.pillGeometry.Offset().y) : 0.0);
    }
    UpdateTaskbarHitRegion(
        state, state.rigToLeft, state.rigToWidth,
        g_settings.userDefinedFullWidthTaskbarBackground || isOverflowing);
    EmitVAlignGate();
    return true;
  }
  if (childrenWidthTaskbar < 1) {
    state.lastChildrenWidthTaskbar = 1;
  } else {
    state.lastChildrenWidthTaskbar = static_cast<unsigned int>(childrenWidthTaskbar);
  }
  if (trayFrameWidth < 1) {
    state.lastTrayFrameWidth = 1;
  } else {
    state.lastTrayFrameWidth = static_cast<unsigned int>(trayFrameWidth);
  }
  Wh_Log(L"layout: root=%.1f cluster=%.1f trayContent=%.1f widget=%d/%.1f/%.1f "
         L"| trayGap=%.1f trayWidth=%.1f dock=%.1f dockLeft=%.1f "
         L"| offsets taskbar=%.1f tray=%.1f widget=%.1f",
         layout.rootWidth, inputs.clusterWidth, inputs.trayContentWidth,
         inputs.widgetPresent ? 1 : 0, inputs.widgetLayoutWidth,
         inputs.widgetVisualWidth, layout.trayGapWithWidget, layout.trayWidth,
         layout.dockWidth, layout.dockLeft, offsetTaskbar, offsetTray,
         offsetWidget);
  if (auto* widgetSection = FindDockSection(layout, DockSection::Widget)) {
    {
    // The dump file is self-contained: the layout numbers go in it as well, because
    // the Windhawk log channel only carries them while the GUI is connected.
    auto* widgetLayout = FindDockSection(layout, DockSection::Widget);
    auto* taskbarLayout = FindDockSection(layout, DockSection::Taskbar);
    auto* trayLayout = FindDockSection(layout, DockSection::Tray);
    wchar_t header[1024];
    swprintf_s(
        header,
        L"layout: root=%.1f cluster=%.1f trayContent=%.1f widget=%d/%.1f/%.1f | "
        L"trayGap=%.1f trayWidth=%.1f dock=%.1f dockLeft=%.1f | "
        L"offsets taskbar=%.1f tray=%.1f widget=%.1f\r\n"
        L"section widget: start=%.1f default=%.1f target=%.1f\r\n"
        L"section taskbar: start=%.1f default=%.1f target=%.1f\r\n"
        L"section tray: start=%.1f default=%.1f target=%.1f\r\n",
        inputs.rootWidth, inputs.clusterWidth, inputs.trayContentWidth,
        inputs.widgetPresent ? 1 : 0, inputs.widgetLayoutWidth,
        inputs.widgetVisualWidth, layout.trayGapWithWidget, layout.trayWidth,
        layout.dockWidth, layout.dockLeft, offsetTaskbar, offsetTray, offsetWidget,
        widgetLayout ? widgetLayout->width : 0.0,
        widgetLayout ? widgetLayout->defaultStart : 0.0,
        widgetLayout ? widgetLayout->targetStart : 0.0,
        taskbarLayout ? taskbarLayout->width : 0.0,
        taskbarLayout ? taskbarLayout->defaultStart : 0.0,
        taskbarLayout ? taskbarLayout->targetStart : 0.0,
        trayLayout ? trayLayout->width : 0.0,
        trayLayout ? trayLayout->defaultStart : 0.0,
        trayLayout ? trayLayout->targetStart : 0.0);
    DumpXamlTreeIfRequested(taskbarFrameRepeater, header);
  }
  Wh_Log(L"section widget: start=%.1f default=%.1f target=%.1f parent=taskbar",
           widgetSection->width, widgetSection->defaultStart,
           widgetSection->targetStart);
  }
  if (auto* taskbarSection = FindDockSection(layout, DockSection::Taskbar)) {
    Wh_Log(L"section taskbar: start=%.1f default=%.1f target=%.1f",
           taskbarSection->width, taskbarSection->defaultStart,
           taskbarSection->targetStart);
  }
  if (auto* traySection = FindDockSection(layout, DockSection::Tray)) {
    Wh_Log(L"section tray: start=%.1f default=%.1f target=%.1f",
           traySection->width, traySection->defaultStart, traySection->targetStart);
  }
  signed int userDefinedTaskbarOffsetY = (g_settings.userDefinedFlatTaskbarBottomCorners || g_settings.userDefinedFullWidthTaskbarBackground) ? 0 : g_settings.userDefinedTaskbarOffsetY;
  float targetWidth =
      g_unloading ? rootWidth : static_cast<float>(layout.dockWidth);
  if (targetWidth < 1) {
    Wh_Log(L"Error: targetWidth<1");
    return false;
  }
  state.lastStartButtonXCalculated = (rootWidth - targetWidth) / 2.0f;
  auto heightValue = (g_settings.userDefinedTaskbarHeight + abs(userDefinedTaskbarOffsetY < 0 ? (userDefinedTaskbarOffsetY * 2) : 0));
  if (heightValue < g_settings.userDefinedTaskbarHeight / 2) {
    Wh_Log(L"Error: heightValue<g_settings.userDefinedTaskbarHeight/2");
    return false;
  }
  if (g_invalidateDimensions) {
    g_invalidateDimensions = false;
    if (g_settings.userDefinedTaskbarHeight <= 0) {
      Wh_Log(L"Invalid size detected! Panel Height");
      return false;
    }
    if (heightValue <= 0) {
      Wh_Log(L"Invalid size detected! Panel Height");
      return false;
    }
    // Restore the shell's actual native dimensions, not a possibly transient startup value
    // captured after the upstream icon-height hook has already written its custom height.
    const double nativeTaskbarHeight =
        g_originalTaskbarHeight > 0 ? static_cast<double>(g_originalTaskbarHeight) : 48.0;
    RecordUndo(L"native.trayFrame.Height", [trayFrame, nativeTaskbarHeight] {
      wchar_t line[200];
      swprintf_s(line, L"undo-restore-detail: trayFrame.Height -> native %.2f",
                 nativeTaskbarHeight);
      AppendTextTrace(line);
      trayFrame.Height(nativeTaskbarHeight);
    });
    RecordUndo(L"native.trayFrame.MaxHeight", [trayFrame] {
      trayFrame.ClearValue(winrt::Windows::UI::Xaml::FrameworkElement::MaxHeightProperty());
    });
    RecordUndo(L"native.taskFrame.Height", [taskFrame, nativeTaskbarHeight] {
      wchar_t line[200];
      swprintf_s(line, L"undo-restore-detail: taskFrame.Height -> native %.2f",
                 nativeTaskbarHeight);
      AppendTextTrace(line);
      taskFrame.Height(nativeTaskbarHeight);
    });
    RecordUndo(L"native.taskFrame.MaxHeight", [taskFrame] {
      taskFrame.ClearValue(winrt::Windows::UI::Xaml::FrameworkElement::MaxHeightProperty());
    });
    RecordUndo(L"native.repeater.Height", [taskbarFrameRepeater] {
      taskbarFrameRepeater.ClearValue(winrt::Windows::UI::Xaml::FrameworkElement::HeightProperty());
    });
    RecordUndo(L"native.repeater.MaxHeight", [taskbarFrameRepeater] {
      taskbarFrameRepeater.ClearValue(winrt::Windows::UI::Xaml::FrameworkElement::MaxHeightProperty());
    });
    RecordUndo(L"native.repeater.Width", [taskbarFrameRepeater] {
      taskbarFrameRepeater.ClearValue(winrt::Windows::UI::Xaml::FrameworkElement::WidthProperty());
    });
    RecordUndo(L"native.repeater.MaxWidth", [taskbarFrameRepeater] {
      taskbarFrameRepeater.ClearValue(winrt::Windows::UI::Xaml::FrameworkElement::MaxWidthProperty());
    });
    trayFrame.Height(g_settings.userDefinedTaskbarHeight);
    trayFrame.MaxHeight(g_settings.userDefinedTaskbarHeight);
    taskFrame.Height(heightValue);
    taskFrame.MaxHeight(heightValue);
    taskbarFrameRepeater.Height(g_settings.userDefinedTaskbarHeight);
    taskbarFrameRepeater.MaxHeight(g_settings.userDefinedTaskbarHeight);
    taskbarFrameRepeater.Width(rootWidth);
    taskbarFrameRepeater.MaxWidth(rootWidth);
  }
  auto widgetVisual = winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::GetElementVisual(widgetMainView);
  auto [widgetVisual_w, widgetVisual_h] = widgetVisual.Size();
  if (!g_unloading && widgetPresent && widgetMainView && widgetVisual && vTargetsValid) {
    RecordVisualOffsetVectorOnce(L"v-align.widget.panel.offset", widgetVisual, L"widget.panel");
    const auto panelOffsetNow = widgetVisual.Offset();
    const float panelDesiredY = static_cast<float>(vDesiredWidgetY);
    if (std::abs(panelOffsetNow.y - panelDesiredY) > 0.001f) {
      widgetVisual.StopAnimation(L"Offset");
      widgetVisual.Offset({panelOffsetNow.x, panelDesiredY, panelOffsetNow.z});
    }
  }
  if (widgetLeftmost) {
    state.lastStartButtonXCalculated -= widgetVisual_w;
  }
  const float pillScreenLeft = static_cast<float>((rootWidth - static_cast<double>(targetWidth)) / 2.0);
  float newClusterT = static_cast<float>(offsetTaskbar);
  double clusterLayoutNow = std::numeric_limits<double>::quiet_NaN();
  if (startButtonElement) {
    clusterLayoutNow = LayoutLeftInRoot(startButtonElement, xamlRootContent);
  }
  const int64_t segmentStart = NowMs();
  float newWidgetT = static_cast<float>(offsetWidget);
  float newHostT = state.nativeTrayTranslationX - newClusterT;
  float newShiftT = state.appliedTrayRenderShiftX;
  // Card 45 rev5, upstream 9433-9478: RootGrid owns the task area's horizontal motion. The repeater
  // only moves its own child container, while the shell animates every child inside it, so a
  // repeater carrier cannot keep the cluster together with the pill - the reference never touches
  // it. X is cleared once here (a previous build may have left an animation on it) and its native Y
  // is preserved; the whole task area is then shifted through rootGridTaskBarVisual.
  auto rootGridTaskBarVisual =
      winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::GetElementVisual(
          rootGridTaskBar);
  if (rootGridTaskBar) state.traceRootGrid = winrt::make_weak(rootGridTaskBar);
  if (widgetMainView) state.traceWidgetPanel = winrt::make_weak(widgetMainView);
  if (widgetElement) state.traceWidgetHost = winrt::make_weak(widgetElement);
  if (rootGridTaskBarVisual) {
    if (!g_unloading) {
      if (!state.repeaterNativeCaptured) {
        // Captured before the first clear: the RootGrid target has to reproduce the position the
        // repeater carrier produced, and this is the part of that position the repeater itself held.
        state.repeaterNativeX = taskbarFrameRepeaterVisual.Offset().x;
        state.repeaterNativeCaptured = true;
      }
      if (vTargetsValid && taskbarFrameRepeaterVisual) {
        // R27 cluster carrier: the repeater's composition Y is the vertical position of every
        // cluster child (start button + app buttons). Rewrite it absolutely from the measured
        // target; X stays cleared to zero so the horizontal RootGrid clock is untouched.
        RecordVisualOffsetVectorOnce(L"v-align.cluster.repeater.offset",
                                      taskbarFrameRepeaterVisual, L"cluster.repeater");
        const auto repeaterOffsetNow = taskbarFrameRepeaterVisual.Offset();
        const float repeaterDesiredY = static_cast<float>(vDesiredRepeaterY);
        if (std::abs(repeaterOffsetNow.x) > 0.5f ||
            std::abs(repeaterOffsetNow.y - repeaterDesiredY) > 0.001f) {
          taskbarFrameRepeaterVisual.StopAnimation(L"Offset");
          taskbarFrameRepeaterVisual.Offset(
              {0.0f, repeaterDesiredY, repeaterOffsetNow.z});
        }
      } else if (std::abs(taskbarFrameRepeaterVisual.Offset().x) > 0.5f) {
        const auto repeaterOffsetNow = taskbarFrameRepeaterVisual.Offset();
        taskbarFrameRepeaterVisual.StopAnimation(L"Offset");
        taskbarFrameRepeaterVisual.Offset(
            {0.0f, repeaterOffsetNow.y, repeaterOffsetNow.z});
      }
      RecordVisualOffsetOnce(L"rootgrid.offset", rootGridTaskBarVisual);
      // ---- the single clock: arm / merge / dead zone ------------------------------------------
      // Element refs first, so the very first frame the clock runs has everything it writes.
      state.slideRepeater = taskbarFrameRepeater;
      state.slideTrayFrame = trayFrame ? winrt::make_weak(trayFrame) : winrt::weak_ref<FrameworkElement>{};
      state.slideTrayGrid = systemTrayFrameGrid;
      state.slideTrayHost = trayHost ? winrt::make_weak(trayHost) : winrt::weak_ref<FrameworkElement>{};
      state.clusterWidgetButton =
          widgetElement ? winrt::make_weak(widgetElement) : winrt::weak_ref<FrameworkElement>{};
      state.clusterTrayFrame = winrt::make_weak(trayFrame);
      state.clusterExcludeButton = startButtonSection && startButtonElement
                                       ? winrt::make_weak(startButtonElement)
                                       : winrt::weak_ref<FrameworkElement>{};
      state.traceRoot = xamlRootContent ? winrt::make_weak(xamlRootContent) : winrt::weak_ref<FrameworkElement>{};
      state.traceStartButton = startButtonElement ? winrt::make_weak(startButtonElement) : winrt::weak_ref<FrameworkElement>{};
      state.traceWidgetPanel = widgetMainView ? winrt::make_weak(widgetMainView) : winrt::weak_ref<FrameworkElement>{};
      state.traceWidgetHost = widgetElement ? winrt::make_weak(widgetElement) : winrt::weak_ref<FrameworkElement>{};
      state.traceRootGrid = rootGridTaskBar ? winrt::make_weak(rootGridTaskBar) : winrt::weak_ref<FrameworkElement>{};
      state.traceBackgroundFill =
          backgroundFillChild ? winrt::make_weak(backgroundFillChild)
                              : winrt::weak_ref<FrameworkElement>{};
      EnsureLayoutProbe(xamlRootContent, startButtonElement);
      const bool rigRunning = state.rigActive && state.rigStartMs + state.rigDurMs > segmentStart;
      const double dLeftNow = std::abs(nextLeft - state.rigToLeft);
      const double dWidthNow = std::abs(nextWidth - state.rigToWidth);
      const bool rigEverArmed = state.rigSegId > 0;
      const bool orderChanged =
          rigEverArmed && (state.rigToWidgetLeftmost != nextWidgetLeftmost ||
                           state.rigToWidgetPresent != nextWidgetPresent);
      bool rigArmed = false;
      if (rigRunning) {
        // Merge: a model change that arrives mid-segment is only recorded. The running segment is
        // never restarted; it hands over to the recorded model when it lands.
        state.rigPending = true;
        state.rigPendLeft = nextLeft;
        state.rigPendWidth = nextWidth;
        state.rigPendPadding = nextPadding;
        state.rigPendWidgetWidth = nextWidgetWidth;
        state.rigPendWidgetGap = nextWidgetGap;
        state.rigPendClusterWidth = nextClusterWidth;
        state.rigPendClusterGap = nextClusterGap;
        state.rigPendTrayWidth = nextTrayWidth;
        state.rigPendWidgetLeftmost = nextWidgetLeftmost;
        state.rigPendWidgetPresent = nextWidgetPresent;
        ++state.rigHoldApplies;
      } else if (!rigEverArmed || orderChanged || dLeftNow >= 1.0 || dWidthNow >= 1.0 || !visualsHold) {
        // Dead zone: a model that moved less than 1 dip in pill left AND width is not a new
        // segment and writes nothing. A visual the shell reset (visualsHold false) or a widget
        // side swap (orderChanged) is rewritten immediately.
        rigArmed = true;
        RigSample from;
        if (rigEverArmed) {
          from = EvalRig(state, segmentStart);
          from.widgetLeftmost = nextWidgetLeftmost;
          from.widgetPresent = nextWidgetPresent;
        } else {
          from = nextSample;
        }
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
        state.rigToPadding = nextPadding;
        state.rigToWidgetWidth = nextWidgetWidth;
        state.rigToWidgetGap = nextWidgetGap;
        state.rigToClusterWidth = nextClusterWidth;
        state.rigToClusterGap = nextClusterGap;
        state.rigToTrayWidth = nextTrayWidth;
        state.rigToWidgetLeftmost = nextWidgetLeftmost;
        state.rigToWidgetPresent = nextWidgetPresent;
        // No per-carrier compositor animations exist: the Rendering callback is the only writer.
        if (rootGridTaskBarVisual) rootGridTaskBarVisual.StopAnimation(L"Offset");
        if (widgetVisual) widgetVisual.StopAnimation(L"Offset");
        systemTrayFrameGridVisual.StopAnimation(L"Offset");
        // Write frame 0 at rawP = 0 without consuming rigStartPending, so the first Rendering tick
        // stamps rigStartMs on the RenderingTime clock (keeping `now` strictly monotonic).
        WriteHorizontalCarriers(state, from, false, segmentStart);
        EnsureRenderTicker();
      } else {
        ++state.rigSkipApplies;
      }
      {
        wchar_t row[320];
        swprintf_s(row,
                   L"rig-arm: seg=%d armed=%d run=%d dLeft=%.2f dWidth=%.2f hold=%d skip=%d "
                   L"fromL=%.2f fromW=%.2f toL=%.2f toW=%.2f wlm=%d wp=%d",
                   state.rigSegId, rigArmed ? 1 : 0, rigRunning ? 1 : 0, dLeftNow, dWidthNow,
                   state.rigHoldApplies, state.rigSkipApplies, state.rigFromLeft,
                   state.rigFromWidth, state.rigToLeft, state.rigToWidth,
                   nextWidgetLeftmost ? 1 : 0, nextWidgetPresent ? 1 : 0);
        AppendTextTrace(row);
      }
    } else {
      rootGridTaskBarVisual.StopAnimation(L"Offset");
      rootGridTaskBarVisual.Offset({0.0f, 0.0f, rootGridTaskBarVisual.Offset().z});
      taskbarFrameRepeaterVisual.StopAnimation(L"Offset");
      taskbarFrameRepeaterVisual.Offset(
          {0.0f, 0.0f, taskbarFrameRepeaterVisual.Offset().z});
    }
  }
  bool movingInwards = originalOffset.x > newXOffsetTray;
  auto taskbarVisual = winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::GetElementVisual(taskbarFrameRepeater);
  auto trayVisualCompositor = systemTrayFrameGridVisual.Compositor();
  if (trayVisualCompositor) {
    if (!g_unloading) {
      RecordVisualOffsetOnce(L"tray.offset", systemTrayFrameGridVisual);
      // Neither the grid's own offset nor the repeater's translation is re-applied to the tray: the
      // layout and the repeater already place it, and adding their Y to the visual offset put the
      // tray icons one row BELOW the app buttons. The paint surface is the other half of the story:
      // it is detached from the layout the hit rectangles use and omits the inset the repeater adds
      // to the cluster (measured 6 dip here, the repeater's own offset), which painted the tray
      // glyphs exactly that much higher than the app buttons while UIA reported both centres at
      // 1858 px. That inset belongs on the grid's RenderTransform, which the paint follows; the host
      // Translation keeps routing pointer input through the same transform, so paint and input stay
      // together, and only Y is written here (the slide writes X alone).
      float trayOffsetY = 0.0f;
      bool trayMoved = false;
      // The inset the paint surface omits: the repeater sits `inset` dip below the frame that
      // contains it, and the tray's paint starts from the frame, so the glyphs land that much higher
      // than the app buttons. The bound must be the measured frame/repeater difference - it used to
      // be |TaskbarOffsetY|, which is zero for anyone who never set a vertical offset, and that
      // clamped the whole correction away (measured: tray icons 6.5 dip high).
      double measuredInset = static_cast<double>(taskbarFrameRepeater.ActualOffset().y);
      double insetLimit = static_cast<double>(taskFrame ? taskFrame.ActualHeight() : 0.0) -
                          static_cast<double>(taskbarFrameRepeater.ActualHeight());
      if (!(insetLimit > 0.0)) {
        insetLimit = measuredInset > 0.0 ? measuredInset : 0.0;
      }
      // The shell rebuilds the tray subtree while it settles and the repeater's own Y reads 0 at that
      // point; the inset is then still the gap between the frame and the repeater, which is measured
      // on the same two elements. Without this fallback the correction silently dropped to zero and
      // the tray painted one inset too high after every rebuild (measured 6.5 dip, user-visible).
      if (measuredInset <= 0.5 && insetLimit > 0.5) {
        measuredInset = insetLimit / 2.0;
      }
      const float paintInset = static_cast<float>(std::clamp(measuredInset, 0.0, insetLimit));
      if (paintInset > 0.5f) trayOffsetY = paintInset;
      state.trayPaintedInset = paintInset;
      // R27: the tray paint follows only grid.RenderTransform.Y (the detached surface omits the
      // repeater inset). Its target is the measured pill centre minus the measured tray height,
      // expressed from the frame origin; the host Translation keeps the input counterweight.
      const float trayGridDesiredY = vTargetsValid ? static_cast<float>(vDesiredTrayGridY) : 0.0f;
      if (trayInRepeater && trayHost) {
        // The tray is a repeater item laid out flush against the taskbar's right edge. This shell
        // draws the tray from a paint surface that follows the grid's own RenderTransform but not
        // the repeater's composition offset, while pointer input follows layout, that composition
        // offset, Translation and the RenderTransform. So the displacement is split the way the
        // shell needs it: the host Translation cancels the repeater offset for input, and the grid
        // RenderTransform carries the visible shift for both.
        // The paint follows the grid's own composition offset on this shell (the tray is not a
        // repeater item), so that offset is the carrier the tween moves; the host Translation keeps
        // cancelling the cluster's offset for pointer input.
        // The tray's paint surface ignores the RootGrid's composition offset (measured: subtracting
        // the RootGrid shift put the tray exactly that much to the right - 46 dip, the value of the
        // shift itself - while pointer input does not follow composition offsets at all). So the
        // grid's own offset carries the whole displacement, in the model's own space, exactly as it
        // did before the RootGrid carrier existed.
        newShiftT = static_cast<float>(offsetTray);
        newHostT = static_cast<float>(state.nativeTrayTranslationX - static_cast<float>(offsetTaskbar));
        state.slideTrayHost = trayHost;
        state.slideTrayGrid = systemTrayFrameGrid;
        // Vertical displacement on the transform the paint follows; X stays 0 because the
        // composition offset above carries the horizontal displacement.
        ApplyTrayRenderShift(state, systemTrayFrameGrid, 0.0f, trayGridDesiredY);
      }
      // Re-asserted outside the guard above: the shell rebuilds this subtree (and a fresh explorer
      // starts with an identity transform), so the write is recomputed here from the live tree on
      // every apply instead of being trusted from the stored value.
      {
        double insetNow = static_cast<double>(taskbarFrameRepeater.ActualOffset().y);
        const double limitNow = std::max(
            0.0, static_cast<double>(taskFrame ? taskFrame.ActualHeight() : 0.0) -
                     static_cast<double>(taskbarFrameRepeater.ActualHeight()));
        if (insetNow <= 0.5 && limitNow > 0.5) {
          insetNow = limitNow / 2.0;
        }
        const float insetF = static_cast<float>(std::clamp(insetNow, 0.0, limitNow > 0.0 ? limitNow : insetNow));
        state.trayPaintedInset = insetF;
        if (std::abs(TrayRenderShiftY(systemTrayFrameGrid) - trayGridDesiredY) > 0.01f) {
          ApplyTrayRenderShift(state, systemTrayFrameGrid, TrayRenderShiftX(systemTrayFrameGrid),
                               trayGridDesiredY);
          if (g_layoutTraceEnabled) {
            wchar_t row[224];
            swprintf_s(row, L"trayY-assert: inset=%.2f gridTargetY=%.2f gridRTY=%.2f",
                       static_cast<double>(insetF), static_cast<double>(trayGridDesiredY),
                       static_cast<double>(TrayRenderShiftY(systemTrayFrameGrid)));
            AppendTextTrace(row);
          }
        }
      }
      // The tray's painted carrier gets the same animation as the cluster, armed in this apply
      // (reference/ilo.wh.cpp:22387-22391). X rides on the composition offset; Y is the vertical
      // displacement, which the paint surface reads from the grid's RenderTransform. The host
      // Translation takes the opposite value so pointer input keeps landing on the painted icons.
      // The shell rebuilds this subtree while it settles and comes back with an identity transform,
      // so the write is re-asserted on every apply whenever the transform no longer matches.
      if (std::abs(TrayRenderShiftY(systemTrayFrameGrid) - trayGridDesiredY) > 0.01f) {
        ApplyTrayRenderShift(state, systemTrayFrameGrid, TrayRenderShiftX(systemTrayFrameGrid),
                             trayGridDesiredY);
      }
      state.appliedTrayRenderShiftX = newShiftT;
      if (g_layoutTraceEnabled) {
        wchar_t row[256];
        wchar_t rowY[320];
        const double hostTY = trayHost ? static_cast<double>(trayHost.Translation().y) : 0.0;
        const double frameOffY = systemTrayFrameGridVisual.Offset().y;
        swprintf_s(rowY,
                   L"trayY: measuredInset=%.2f paintInset=%.2f gridRTY=%.2f hostTY=%.2f "
                   L"hostTranslation.y=%.2f frameOffY=%.2f",
                   measuredInset, static_cast<double>(state.trayPaintedInset),
                   static_cast<double>(TrayRenderShiftY(systemTrayFrameGrid)),
                   static_cast<double>(-state.trayPaintedInset), hostTY, frameOffY);
        AppendTextTrace(row);
      }
      // Called on every apply: the host Translation is what carries the tray's vertical inset on this
      // shell, and the shell rebuilds the host while it settles. The write itself is skipped inside
      // when both components already match, so the normal path stays read-only.
      if (trayHost) {
        const float desiredHostY = vTargetsValid ? static_cast<float>(vDesiredTrayHostY)
                                                 : -state.trayPaintedInset;
        const float desiredHostX =
            (state.rigSegId > 0 && state.pillGeometry && rootGridTaskBarVisual)
                ? static_cast<float>(state.nativeTrayTranslationX -
                                     rootGridTaskBarVisual.Offset().x)
                : newHostT;
        ApplyTrayHostTranslation(state, trayHost, desiredHostX, desiredHostY);
      }
    } else {
      systemTrayFrameGridVisual.Offset({0.0f, 0.0f, 0.0f});
      // The tray element itself is deliberately not touched here. Writing to it from the unload path
      // crashed explorer inside Windows.UI.Xaml.dll (0xc0000005) once: by the time the mod unloads,
      // the shell may already have destroyed the tray frame. The undo log restores the host
      // Translation and the visual offsets on the XAML thread instead.
    }
  }
  if (widgetPresent && widgetMainView && widgetSwappedSides && !g_unloading) {
    if (auto widgetVisualSwap =
            winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::GetElementVisual(
                widgetMainView)) {
      if (auto compositorWidget = widgetVisualSwap.Compositor()) {
        auto widgetFade = compositorWidget.CreateScalarKeyFrameAnimation();
        widgetFade.Duration(std::chrono::milliseconds(kDockSlideMs));
        widgetFade.InsertKeyFrame(0.0f, 0.0f);
        widgetFade.InsertKeyFrame(1.0f, 1.0f);
        widgetVisualSwap.StartAnimation(L"Opacity", widgetFade);
      }
    }
  }
  if (startButtonSection && startButtonElement) {
    // The start button's own section. It is a plain repeater child, so the repeater's offset moves
    // it too and its own offset has to cancel that (same formula as the widget's), which keeps the
    // button inside the pill even when the shell has pinned it to the taskbar's left edge.
    if (auto startButtonVisual =
            winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::GetElementVisual(
                startButtonElement)) {
      if (!g_unloading) {
        // The start button is a repeater child: the rig's RootGrid shift already carries it, so its
        // own offset is a static correction, never a second animation on the same carrier.
        RecordVisualOffsetVectorOnce(L"startButton.offset", startButtonVisual, L"start.button");
        startButtonVisual.StopAnimation(L"Offset");
        startButtonVisual.Offset({static_cast<float>(offsetStartButton),
                                  startButtonVisual.Offset().y, startButtonVisual.Offset().z});
      } else {
        startButtonVisual.Offset({0.0f, 0.0f, 0.0f});
      }
    }
  }

  // Record the targets that were just animated to. The "nothing changed" gate above
  // compares against these, so a repeated ApplyStyle with the same numbers no longer
  // restarts the slide - the gate had never been written to, which made every call
  // re-animate from the current mid-flight position.
  g_lastAppliedOffsets[0] = offsetTaskbar;
  g_lastAppliedOffsets[1] = offsetTray;
  g_lastAppliedOffsets[2] = offsetWidget;

  AppendApplyTrace(L"applied", inputs.clusterWidth, childrenWidthTaskbar,
                   offsetTaskbar, offsetTray, offsetWidget, layout.dockWidth,
                   layout.dockLeft);
  // Diagnostic: the computed numbers did not match what is on screen, so dump the
  // measured geometry of every repeater child and the offsets actually applied.
  // Remove this block once the layout is understood.
  {
    int childIndex = 0;
    EnumRepeaterChildElements(taskbarFrameRepeater,
                              [&childIndex](FrameworkElement child) {
                                auto className = winrt::get_class_name(child);
                                auto offset = child.ActualOffset();
                                Wh_Log(L"child[%d] %s x=%.1f y=%.1f w=%.1f h=%.1f",
                                       childIndex++, className.c_str(), offset.x,
                                       offset.y, child.ActualWidth(),
                                       child.ActualHeight());
                                return false;
                              });
    Wh_Log(L"applied: repeater=%.1f widget=%.1f tray=%.1f targetWidth=%.1f "
           L"repeaterSlot=%.1f widgetSlot=%.1f",
           taskbarFrameRepeaterVisual.Offset().x, widgetVisual.Offset().x,
           systemTrayFrameGridVisual.Offset().x, targetWidth,
           taskbarFrameRepeaterVisual.Offset().x -
               (widgetLeftmost ? widgetVisual_w : 0.0f),
           widgetVisual.Offset().x);
  }
  if (state.lastTargetWidth <= 10) {
    state.lastTargetWidth = static_cast<float>(rootWidth);
    if (!g_unloading && state.lastTargetWidth <= 0) {
      Wh_Log(L"Error: g_unloading && state.lastTargetWidth <= 0");
      return false;
    }
  }
  const float targetWidthRect = !g_settings.userDefinedFullWidthTaskbarBackground ? targetWidth : static_cast<float>(rootWidth);
  float bgTargetOffsetX = 0.0f;
  float bgTargetWidth = targetWidthRect;
  if (!g_unloading && targetWidthRect <= 0) {
    Wh_Log(L"Error: targetWidthRect<=0");
    return false;
  }
  int rightMostEdgeTray = static_cast<int>((rootWidth - targetWidth) / 2 + targetWidth);
  g_dockRightEdgeForFlyout = rightMostEdgeTray;
  PublishDockRightEdge(rightMostEdgeTray);
  if (state.lastRightMostEdgeTray != rightMostEdgeTray) {
    state.lastRightMostEdgeTray = rightMostEdgeTray;
    Wh_SetIntValue((L"lastRightMostEdgeTray_" + monitorName).c_str(), rightMostEdgeTray);
    // The flyouts anchor on this value. If one is open while the dock changes width, it
    // keeps the old anchor and ends up hanging past the dock's right edge - which is
    // exactly what an open notification centre did when the cluster went from 353 to 309.
    if (!g_unloading && g_notificationCenterWnd) {
      SyncNotificationCenterWindowPosition(false);
    }
    if (!g_unloading && g_controlCenterWnd) {
      SyncControlCenterWindowPosition(false);
    }
  }
  float leftMostEdgeTray = rightMostEdgeTray - trayFrameWidth;
  if (leftMostEdgeTray != state.lastLeftMostEdgeTray) {
    state.lastLeftMostEdgeTray = leftMostEdgeTray;
    Wh_SetIntValue((L"lastLeftMostEdgeTray_" + monitorName).c_str(), static_cast<int>(leftMostEdgeTray));
  }
  const auto targetHeightPrelim = (!g_settings.userDefinedFullWidthTaskbarBackground ? g_settings.userDefinedTaskbarHeight : xamlRootContent.ActualHeight());
  if (!g_unloading && targetHeightPrelim <= 0) {
    Wh_Log(L"Error: targetHeightPrelim<=0");
    return false;
  }
  const auto clipHeight = static_cast<float>(targetHeightPrelim + ((g_settings.userDefinedFlatTaskbarBottomCorners) ? (targetHeightPrelim - g_settings.userDefinedTaskbarCornerRadius) : 0.0f));
  if (!g_unloading && clipHeight <= 0) {
    Wh_Log(L"Error: clipHeight<=0");
    return false;
  }
  ProcessStackPanelChildren(stackPanel, clipHeight);
  ChangeControlCenterIconSize(systemTrayFrameGrid);
  auto trayOverflowArrowNotifyIconStack = FindChildByName(systemTrayFrameGrid, L"NotifyIconStack");
  if (trayOverflowArrowNotifyIconStack) {
    SetDividerForElement(trayOverflowArrowNotifyIconStack, clipHeight, g_settings.userDefinedTrayAreaDivider, true);
  } else {
    SetDividerForElement(stackPanel, clipHeight, g_settings.userDefinedTrayAreaDivider, true);
  }
  //  if (widgetPresent && widgetElementInnerChild) {
  //    SetDividerForElement(widgetElementInnerChild, clipHeight, widgetPresent && g_settings.userDefinedTrayAreaDivider, true);
  //  }
  if (!taskbarBackground) return false;
  auto taskbarStroke = FindChildByName(backgroundFillParent, L"BackgroundStroke");
  if (taskbarStroke) {
    SetOnce<double>(UndoKey(winrt::get_abi(taskbarStroke), L"Opacity"), g_unloading ? 1.0 : 0.0,
                  [taskbarStroke] { return taskbarStroke.Opacity(); },
                  [taskbarStroke](double v) { taskbarStroke.Opacity(v); });
  }
  auto screenEdgeStroke = FindChildByName(rootGridTaskBar, L"ScreenEdgeStroke");
  if (screenEdgeStroke) {
    SetOnce<double>(UndoKey(winrt::get_abi(screenEdgeStroke), L"Opacity"), g_unloading ? 1.0 : 0.0,
                  [screenEdgeStroke] { return screenEdgeStroke.Opacity(); },
                  [screenEdgeStroke](double v) { screenEdgeStroke.Opacity(v); });
  }
  auto userDefinedTaskbarBackgroundLuminosity = std::to_wstring(g_settings.userDefinedTaskbarBackgroundLuminosity / 100.0f);
  auto userDefinedTaskbarBackgroundOpacity = std::to_wstring(g_settings.userDefinedTaskbarBackgroundOpacity / 100.0f);
  auto userDefinedTaskbarBackgroundTint = std::to_wstring(g_settings.userDefinedTaskbarBackgroundTint / 100.0f);
  if (g_settings.userDefinedCustomizeTaskbarBackground) {
    if (auto fillRectangle = backgroundFillChild.try_as<winrt::Windows::UI::Xaml::Shapes::Rectangle>()) {
      const std::wstring brushKey = UndoKey(winrt::get_abi(backgroundFillChild), L"FillBrush");
      if (g_undoKeys.insert(brushKey).second) {
        auto originalBrush = fillRectangle.Fill();
        g_undoLog.emplace_back(brushKey, [fillRectangle, originalBrush] { fillRectangle.Fill(originalBrush); });
      }
    }
    SetElementPropertyFromString(backgroundFillChild, L"Windows.UI.Xaml.Shapes.Rectangle", L"Fill", L"<AcrylicBrush TintColor=\"{ThemeResource CardStrokeColorDefaultSolid}\" FallbackColor=\"{ThemeResource CardStrokeColorDefaultSolid}\" TintOpacity=\"" + userDefinedTaskbarBackgroundTint + L"\" TintLuminosityOpacity=\"" + userDefinedTaskbarBackgroundLuminosity + L"\" Opacity=\"" + userDefinedTaskbarBackgroundOpacity + L"\"/>", true);
//    For custom brush
//    auto compositor = winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::GetElementVisual(backgroundFillChild).Compositor();
//    float blurAmount = float(g_settings.userDefinedTaskbarBackgroundLuminosity);
//    winrt::Windows::Foundation::Numerics::float4 tint = {0,0,0,0};
//    auto blurBrush = winrt::make<XamlBlurBrush>(compositor, blurAmount, tint);
//    auto rectangle = backgroundFillChild.try_as<winrt::Windows::UI::Xaml::Shapes::Rectangle>();
//    if (rectangle){
//    rectangle.Fill(blurBrush);
//    }
  }
  // you can also try SystemAccentColor
  auto backgroundFillVisual = winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::GetElementVisual(backgroundFillChild);
  auto compositorTaskBackground = backgroundFillVisual.Compositor();
  // borders and corners
  if (!g_unloading) {
    if (backgroundFillVisual) {
      if (compositorTaskBackground) {
        const float cornerRadius = static_cast<float>(g_settings.userDefinedTaskbarCornerRadius);
        const float borderThickness =
            static_cast<float>(g_settings.userDefinedTaskbarBorderThickness);
        winrt::Windows::UI::Color borderColor = {
            g_settings.userDefinedTaskbarBorderOpacity,
            static_cast<BYTE>(g_settings.borderColorR),
            static_cast<BYTE>(g_settings.borderColorG),
            static_cast<BYTE>(g_settings.borderColorB)};
        // One set of geometry objects for the whole session. The compositor can only keep animating
        // the objects that are still the ones in the tree; recreating them on every pass (what the
        // previous design did, because it wrote the values by hand anyway) drops the animation on
        // the next apply. ilo keeps its backgroundResources alive for the same reason
        // (reference/ilo.wh.cpp:22621-22623).
        if (!state.pillShapeVisual || state.pillCornerRadius != cornerRadius ||
            state.pillBorderThickness != borderThickness) {
          state.pillGeometry = compositorTaskBackground.CreateRoundedRectangleGeometry();
          state.pillGeometry.CornerRadius({cornerRadius, cornerRadius});
          state.pillBorderGeometry = compositorTaskBackground.CreateRoundedRectangleGeometry();
          state.pillBorderGeometry.CornerRadius(
              {cornerRadius - borderThickness / 2.0f, cornerRadius - borderThickness / 2.0f});
          state.pillBorderGeometry.Offset({borderThickness / 2.0f, borderThickness / 2.0f});
          state.pillShapeVisual = compositorTaskBackground.CreateShapeVisual();
          auto borderShape = compositorTaskBackground.CreateSpriteShape(state.pillBorderGeometry);
          borderShape.StrokeBrush(compositorTaskBackground.CreateColorBrush(borderColor));
          borderShape.StrokeThickness(borderThickness);
          borderShape.FillBrush(nullptr);
          state.pillShapeVisual.Shapes().Append(borderShape);
          state.pillCornerRadius = cornerRadius;
          state.pillBorderThickness = borderThickness;
          const std::wstring childKey =
              UndoKey(winrt::get_abi(backgroundFillChild), L"childVisual");
          if (g_undoKeys.insert(childKey).second) {
            auto originalChild = winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::
                GetElementChildVisual(backgroundFillChild);
            g_undoLog.emplace_back(childKey, [backgroundFillChild, originalChild] {
              AppendTextTrace(L"undo-restore-detail: backgroundFill childVisual -> original object");
              winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::
                  SetElementChildVisual(backgroundFillChild, originalChild);
            });
          }
          winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::
              SetElementChildVisual(backgroundFillChild, state.pillShapeVisual);
        }
        const std::wstring clipKey = UndoKey(winrt::get_abi(backgroundFillVisual), L"clip");
        if (g_undoKeys.insert(clipKey).second) {
          auto originalClip = backgroundFillVisual.Clip();
          g_undoLog.emplace_back(clipKey, [backgroundFillVisual, originalClip] {
            AppendTextTrace(L"undo-restore-detail: backgroundFillVisual Clip -> original clip object");
            backgroundFillVisual.Clip(originalClip);
          });
        }
        backgroundFillVisual.Clip(compositorTaskBackground.CreateGeometricClip(state.pillGeometry));
        if (!g_settings.userDefinedFullWidthTaskbarBackground) {
          g_lastRoundedRect = state.pillGeometry;
          g_lastBackgroundShape = state.pillShapeVisual;
          g_lastTrayContentWidth = inputs.trayContentWidth;
          g_lastTrayWidthReserved = layout.trayWidth;
          // The geometry belongs to the single clock: DriveRigFrame writes it every displayed frame.
          // This apply only seeds a fill that has no size yet (fresh object after a shell rebuild);
          // it seeds it from the clock's value at this instant - never from the segment endpoint,
          // which would flash the pill to the end of the travel for one frame. Once the fill has a
          // size this block writes nothing at all.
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
            state.pillBorderGeometry.Size({static_cast<float>(placeWidth - borderThickness),
                                           clipHeight - borderThickness});
            state.pillShapeVisual.Offset({static_cast<float>(placeLocal), 0.0f, 0.0f});
            state.pillShapeVisual.Size({static_cast<float>(placeWidth), clipHeight});
            if (g_layoutTraceEnabled) {
              const double rawPSeed = state.rigSegId > 0 && state.rigDurMs > 0
                  ? std::clamp(static_cast<double>(NowMs() - state.rigStartMs) /
                                   static_cast<double>(state.rigDurMs), 0.0, 1.0)
                  : 0.0;
              wchar_t row[288];
              swprintf_s(row,
                         L"pillwrite: src=seed seg=%d rigActive=%d rawP=%.3f off=%.2f size=%.2f "
                         L"placeLeft=%.2f placeWidth=%.2f wall=%lld",
                         state.rigSegId, state.rigActive ? 1 : 0, rawPSeed, placeLocal, placeWidth,
                         placeLeft, placeWidth, static_cast<long long>(WallClockMs()));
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
          if (g_layoutTraceEnabled) {
            wchar_t row[240];
            swprintf_s(row,
                       L"pillwrite: src=fullwidth seg=%d rigActive=%d off=0.00 size=%.2f wall=%lld",
                       state.rigSegId, state.rigActive ? 1 : 0,
                       static_cast<double>(targetWidthRect), static_cast<long long>(WallClockMs()));
            AppendTextTrace(row);
          }
        }
      }
    }
  } else {
    if (backgroundFillVisual) {
      backgroundFillVisual.Clip(nullptr);
    }
    if (compositorTaskBackground) {
      RunOnce(L"background.childVisual", [backgroundFillChild, compositorTaskBackground] {
        winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::SetElementChildVisual(
            backgroundFillChild, compositorTaskBackground.CreateShapeVisual());
      },
      [backgroundFillChild] {
        winrt::Windows::UI::Xaml::Hosting::ElementCompositionPreview::SetElementChildVisual(
            backgroundFillChild, nullptr);
      });
    }
  }
  state.wasOverflowing = isOverflowing;
  state.lastTargetWidth = targetWidthRect;
  if (!g_unloading && backgroundFillChild && xamlRootContent) {
    state.pillLocalTopDip =
        CompositionOffsetYInRoot(backgroundFillChild, xamlRootContent) +
        (state.pillShapeVisual ? static_cast<double>(state.pillShapeVisual.Offset().y) : 0.0) +
        (state.pillGeometry ? static_cast<double>(state.pillGeometry.Offset().y) : 0.0);
    const double hitLeft = state.rigSegId > 0 ? state.rigToLeft : static_cast<double>(pillScreenLeft);
    const double hitWidth = state.rigSegId > 0 ? state.rigToWidth : static_cast<double>(targetWidthRect);
    UpdateTaskbarHitRegion(
        state, hitLeft, hitWidth,
        g_settings.userDefinedFullWidthTaskbarBackground || isOverflowing);
  }
  // Card 45 / R21: the pill's length is exactly the three measured section boxes plus the padding
  // twice (a detached start button is a fourth box), and the geometry this apply wrote must match
  // that sum. `painted` is the geometry read back from the compositor object, not the value that was
  // just written into it.
  {
    const double padEqWidget = inputs.widgetPresent ? inputs.widgetLayoutWidth : 0.0;
    const double padEqStart = inputs.startButtonSection ? inputs.startButtonWidth : 0.0;
    const double padEqSum = layout.padding * 2.0 + padEqWidget + inputs.clusterWidth +
                            layout.trayWidth + padEqStart;
    const double padEqPainted =
        state.pillGeometry ? static_cast<double>(state.pillGeometry.Size().x) : 0.0;
    wchar_t row[320];
    swprintf_s(row,
               L"pad-eq: pad=%d widget=%.2f cluster=%.2f tray=%.2f sum=%.2f dockWidth=%.2f "
               L"painted=%.2f start=%.2f paintedTarget=%.2f settled=%d",
               inputs.padding, padEqWidget, inputs.clusterWidth, layout.trayWidth, padEqSum,
               layout.dockWidth, padEqPainted, padEqStart,
               static_cast<double>(targetWidthRect), state.rigActive ? 0 : 1);
    AppendTextTrace(row);
  }
  // R22: the three sections' edges, all in ONE space (`root`, DIP) and all derived from the single
  // clock's own model - the numbers we write into the carriers. uwpspy is the independent check that
  // they are painted where this says.
  {
    // The segment's endpoint, not the current instant: this line is compared against uwpspy once a
    // segment has landed, and the endpoint is what the carriers are written to.
    RigSample r;
    if (state.rigSegId > 0) {
      r = RigSample{state.rigToLeft, state.rigToWidth, state.rigToPadding, state.rigToWidgetWidth,
                    state.rigToWidgetGap, state.rigToClusterWidth, state.rigToClusterGap,
                    state.rigToTrayWidth, state.rigToWidgetLeftmost, state.rigToWidgetPresent};
    } else {
      r = nextSample;
    }
    const RigSections s = ComputeRigSections(r);
    const bool overlap = (r.widgetPresent && s.gap1 < -0.5) || s.gap2 < -0.5;
    wchar_t row[384];
    swprintf_s(row,
               L"overlap: space=root widget=[%.2f,%.2f] cluster=[%.2f,%.2f] tray=[%.2f,%.2f] "
               L"gaps=%.2f,%.2f seg=%d wlm=%d result=%s",
               s.widgetLeft, s.widgetRight, s.clusterLeft, s.clusterRight, s.trayLeft,
               s.trayRight, s.gap1, s.gap2, state.rigSegId, r.widgetLeftmost ? 1 : 0,
               overlap ? L"OVERLAP" : L"OK");
    AppendTextTrace(row);
  }
  // R22 measured: the same three edges, but read from the drawn rects (TransformToVisual folds the
  // composition offsets), so an overlap that the model endpoint hides still fails the gate. One line
  // per apply; the target-value `overlap:` line above is kept unchanged for existing parsers.
  {
    auto rootEl = state.traceRoot.get();
    auto startEl = state.traceStartButton.get();
    auto panelEl = state.traceWidgetPanel.get();
    auto gridEl = state.slideTrayGrid.get();
    if (rootEl && startEl && gridEl && (!inputs.widgetPresent || panelEl)) {
      RigSample r;
      if (state.rigSegId > 0) {
        r = RigSample{state.rigToLeft, state.rigToWidth, state.rigToPadding,
                      state.rigToWidgetWidth, state.rigToWidgetGap, state.rigToClusterWidth,
                      state.rigToClusterGap, state.rigToTrayWidth, state.rigToWidgetLeftmost,
                      state.rigToWidgetPresent};
      } else {
        r = nextSample;
      }
      const RigSections s = ComputeRigSections(r);
      double widgetDrawnL = 0.0;
      double widgetW = 0.0;
      double startDrawnL = 0.0;
      double trayDrawnL = 0.0;
      try {
        auto ttvX = [&](FrameworkElement const& element) {
          return static_cast<double>(element.TransformToVisual(rootEl)
                                         .TransformPoint(
                                             winrt::Windows::Foundation::Point{0.0f, 0.0f})
                                         .X);
        };
        if (r.widgetPresent && panelEl) {
          widgetDrawnL = ttvX(panelEl);
          widgetW = static_cast<double>(panelEl.ActualWidth());
        }
        startDrawnL = ttvX(startEl);
        trayDrawnL = ttvX(gridEl);
      } catch (...) {
      }
      const double clusterDrawnR = startDrawnL + r.clusterWidth;
      const double trayDrawnR = trayDrawnL + r.trayWidth;
      double gap1 = 0.0;
      double gap2 = 0.0;
      if (r.widgetPresent && r.widgetLeftmost) {
        gap1 = startDrawnL - (widgetDrawnL + widgetW);
        gap2 = trayDrawnL - clusterDrawnR;
      } else if (r.widgetPresent) {
        gap1 = widgetDrawnL - clusterDrawnR;
        gap2 = trayDrawnL - (widgetDrawnL + widgetW);
      } else {
        gap1 = 0.0;
        gap2 = trayDrawnL - clusterDrawnR;
      }
      const bool overlapMeasured = (r.widgetPresent && gap1 < -0.5) || gap2 < -0.5;
      wchar_t row[448];
      swprintf_s(row,
                 L"overlap-measured: widget=[%.2f,%.2f] cluster=[%.2f,%.2f] tray=[%.2f,%.2f] "
                 L"gaps=%.2f,%.2f cl=%.2f dcl=%.2f dtr=%.2f wlm=%d result=%s",
                 widgetDrawnL, widgetDrawnL + widgetW, startDrawnL, clusterDrawnR, trayDrawnL,
                 trayDrawnR, gap1, gap2, s.clusterLeft, startDrawnL - s.clusterLeft,
                 trayDrawnL - s.trayLeft, r.widgetLeftmost ? 1 : 0,
                 overlapMeasured ? L"OVERLAP" : L"OK");
      AppendTextTrace(row);
    }
  }
  EmitVAlignGate();
  g_applyStyleSuccessCount++;
  if (!g_initTimingLogged.exchange(true)) {
    const int64_t firstStyledMs = NowMs();
    const int64_t initStart = g_initStartMs.load();
    const int64_t preloadMs = g_initPreloadMs.load();
    const int64_t hooksMs = g_initHooksDoneMs.load();
    const int64_t afterStart = g_afterInitStartMs.load();
    const int64_t tbIconMs = g_afterInitTbIconMs.load();
    const int64_t startBtnMs = g_afterInitStartBtnMs.load();
    wchar_t timing[320];
    swprintf_s(
        timing,
        L"init-timing: total=%lldms preload=%lldms hooks=%lldms after_gap=%lldms "
        L"tbicon=%lldms startbtn=%lldms first_style=%lldms",
        static_cast<long long>(initStart > 0 ? firstStyledMs - initStart : 0),
        static_cast<long long>(preloadMs),
        static_cast<long long>(hooksMs),
        static_cast<long long>(afterStart > 0 && initStart > 0 ? afterStart - initStart - preloadMs - hooksMs : 0),
        static_cast<long long>(tbIconMs),
        static_cast<long long>(startBtnMs),
        static_cast<long long>(afterStart > 0 ? firstStyledMs - afterStart : 0));
    AppendTextTrace(timing);
  }
  return true;
}
void ApplySettings(HWND hTaskbarWnd) {
  RunFromWindowThread(hTaskbarWnd, [](void* pParam) {
  ApplySettingsFromTaskbarThread(); }, 0);
}

// Diagnostic force-apply: the acceptance run needs one apply that carries the same model at a known
// instant, so the overlap line, the pixels and the live uwpspy read can be placed on one wall clock.
// Dropping %TEMP%\windock-force-apply asks for exactly one such apply; nothing about it changes
// geometry. The watcher only exists to notice the file - the apply itself still runs on the taskbar
// thread through the normal path.
std::atomic<bool> g_startupRetryStop{false};
std::atomic<HANDLE> g_startupRetryStopEvent{nullptr};
std::thread g_startupRetryThread;
std::atomic<bool> g_forceApplyWatcherStop{false};
std::atomic<HANDLE> g_forceApplyStopEvent{nullptr};
std::thread g_forceApplyWatcher;

bool ForceApplyMarkerExists() {
  return GetFileAttributesW(TempPathFor(L"windock-force-apply").c_str()) !=
         INVALID_FILE_ATTRIBUTES;
}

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
    while (!g_forceApplyWatcherStop.load()) {
      if (stopEvent) {
        WaitForSingleObject(stopEvent, 50);
      } else {
        Sleep(20);
      }
      if (g_forceApplyWatcherStop.load()) break;
      if (!ForceApplyMarkerExists()) continue;
      DeleteFileW(TempPathFor(L"windock-force-apply").c_str());
      g_forceApplyOnce = true;
      g_forceTraceApply = true;
      if (HWND wnd = FindCurrentProcessTaskbarWnd()) {
        ApplySettings(wnd);
      }
    }
  });
}

void SignalForceApplyWatcherStop() {
  g_forceApplyWatcherStop = true;
  if (HANDLE ev = g_forceApplyStopEvent.load(std::memory_order_acquire)) {
    SetEvent(ev);
  }
}

void JoinForceApplyWatcher() {
  SignalForceApplyWatcherStop();
  if (g_forceApplyWatcher.joinable()) {
    g_forceApplyWatcher.join();
  }
  if (HANDLE ev = g_forceApplyStopEvent.exchange(nullptr, std::memory_order_acq_rel)) {
    CloseHandle(ev);
  }
}

void StopForceApplyWatcher() {
  JoinForceApplyWatcher();
}

void SignalStartupRetryStop() {
  g_startupRetryStop = true;
  if (HANDLE ev = g_startupRetryStopEvent.load(std::memory_order_acquire)) {
    SetEvent(ev);
  }
}

void JoinStartupRetry() {
  SignalStartupRetryStop();
  if (g_startupRetryThread.joinable()) {
    g_startupRetryThread.join();
  }
  if (HANDLE ev = g_startupRetryStopEvent.exchange(nullptr, std::memory_order_acq_rel)) {
    CloseHandle(ev);
  }
}
void RefreshSettings() {
  g_invalidateDimensions = true;
  Wh_ModSettingsChangedTBIconSize();
  Wh_ModSettingsChangedStartButtonPosition();
  UpdateGlobalSettings();
}
// Last X the notification centre was moved to. Re-applying the same position re-enters this hook,
// and since the shell re-asserts its own position right afterwards the two sides used to ping-pong
// between the dock's edge and the screen's for as long as the flyout stayed open.
int g_lastAppliedNotificationCenterX = INT_MIN;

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
    state.lastTaskbarData.childrenCount = 0;
    state.lastTaskbarData.rightMostEdge = 0;
    state.lastTaskbarData.childrenWidth = 0;
    state.lastChildrenWidthTaskbar = 0;
    state.lastTrayFrameWidth = 0;
    state.lastTargetWidth = 0;
    state.initOffsetX = -1;
    state.wasOverflowing = false;
    state.lastStartButtonXCalculated = 0.0f;
    state.lastStartButtonXActual = 0.0f;
    state.lastRootWidth = 0.0f;
    state.lastTargetTaskFrameOffsetX = 0.0f;
    state.lastLeftMostEdgeTray = 0;
    state.lastRightMostEdgeTray = 0;
  }
}
bool g_PartialMode = false;
void Wh_ModSettingsChanged() {
  AppendTextTrace(L"settings: changed entry");
  if (g_PartialMode) {
    LoadSettingsStartButtonPosition();
    g_controlCenterRestorePending = !Wh_GetIntSetting(L"MoveFlyoutControlCenter");
    g_notificationCenterRestorePending = !Wh_GetIntSetting(L"MoveFlyoutNotificationCenter");
    SyncControlCenterWindowPosition(g_controlCenterRestorePending);
    SyncNotificationCenterWindowPosition(g_notificationCenterRestorePending);
    return;
  }
  Wh_Log(L"Settings Changed");
  ResetGlobalVars();
  RefreshSettings();
  // A settings change must take effect on its own. ApplyStyle skips work when the model looks
  // unchanged and the visuals already hold, and those caches survive a toggle - so the taskbar used
  // to keep its old layout until something else (opening a window, hovering the tray) forced a
  // re-apply. Invalidate every cache the gate consults; Wh_ModSettingsChangedStartButtonPosition()
  // above already dispatches ApplySettingsStartButtonPosition(hTaskbarWnd) on the taskbar thread.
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
bool IsExplorer() {
  wchar_t processPath[MAX_PATH];
  if (GetModuleFileName(NULL, processPath, MAX_PATH)) {
    const wchar_t* processName = wcsrchr(processPath, L'\\');
    if (processName && _wcsicmp(processName + 1, L"explorer.exe") == 0) {
      return true;
    }
  }
  return false;
}
using SetWindowPos_t = BOOL(WINAPI*)(HWND hWnd, HWND hWndInsertAfter, int X, int Y, int cx, int cy, UINT uFlags);
SetWindowPos_t SetWindowPos_Original = nullptr;
std::wstring GetProcessExeName(DWORD processId) {
  std::wstring result = L"<unknown>";
  HANDLE hProcess = OpenProcess(PROCESS_QUERY_LIMITED_INFORMATION, FALSE, processId);
  if (hProcess) {
    WCHAR path[MAX_PATH];
    DWORD size = ARRAYSIZE(path);
    if (QueryFullProcessImageNameW(hProcess, 0, path, &size)) {
      std::wstring fullPath = path;
      size_t pos = fullPath.find_last_of(L"\\/");
      result = (pos != std::wstring::npos) ? fullPath.substr(pos + 1) : fullPath;
    }
    CloseHandle(hProcess);
  }
  return result;
}
bool IsNotificationCenterWindow(HWND hWnd, const std::wstring& processFileName) {
  if (_wcsicmp(processFileName.c_str(), L"ShellExperienceHost.exe") != 0) {
    return false;
  }

  static const std::unordered_set<std::wstring> NotificationCenterStrings = {
      L"Benachrichtigungscenter",
      L"Bildirim Merkezi",
      L"Centar za obaveštenja",
      L"Centar za obavijesti",
      L"Centre de notificacions",
      L"Centre de notifications",
      L"Centro de Notificações",
      L"Centro de notificaciones",
      L"Centro de notificacións",
      L"Centro notifiche",
      L"Centru de notificare",
      L"Centrum oznámení",
      L"Centrum powiadomień",
      L"Ilmoituskeskus",
      L"Jakinarazpenen zentroa",
      L"Meddelandecenter",
      L"Meddelelsescenter",
      L"Meldingencentrum",
      L"Notification Center",
      L"Notification Centre",
      L"Paziņojumu centrs",
      L"Pranešimų centras",
      L"Pusat Pemberitahuan",
      L"Središče za obvestila",
      L"Teatiste keskus",
      L"Trung Tâm thông báo",
      L"Varslingssenter",
      L"Értesítési központ",
      L"Κέντρο ειδοποιήσεων",
      L"Центр сповіщень",
      L"Центр уведомлений",
      L"Център за известия",
      L"מרכז ההודעות",
      L"مركز الإعلام",
      L"ศูนย์การแจ้งเตือน",
      L"通知センター",
      L"通知中心",
      L"알림 센터",
  };

  WCHAR szWindowText[256];
  if (GetWindowText(hWnd, szWindowText, ARRAYSIZE(szWindowText)) == 0) {
    return false;
  }
  return NotificationCenterStrings.contains(szWindowText);
}
bool IsControlCenterWindowByTitle(HWND hWnd, const std::wstring& processFileName) {
  if (_wcsicmp(processFileName.c_str(), L"ShellExperienceHost.exe") != 0) {
    return false;
  }

  static const std::unordered_set<std::wstring> QuickSettingsStrings = {
      L"Brze postavke",
      L"Configuració ràpida",
      L"Configuración rápida",
      L"Configurações rápidas",
      L"Cài đặt nhanh",
      L"Definições rápidas",
      L"Ezarpen bizkorrak",
      L"Gyorsbeállítások",
      L"Hitre nastavitve",
      L"Hurtigindstillinger",
      L"Hurtiginnstillinger",
      L"Hızlı ayarlar",
      L"Impostazioni rapide",
      L"Kiirsätted",
      L"Paramètres rapides",
      L"Pengaturan cepat",
      L"Pika-asetukset",
      L"Quick settings",
      L"Rychlé nastavení",
      L"Rýchle nastavenia",
      L"Schnelleinstellungen",
      L"Setări rapide",
      L"Snabbinställningar",
      L"Snelle instellingen",
      L"Spartieji parametrai",
      L"Szybkie ustawienia",
      L"Ātrie iestatījumi",
      L"Γρήγορες ρυθμίσεις",
      L"Бързи настройки",
      L"Быстрые настройки",
      L"Швидкі налаштування",
      L"הגדרות מהירות",
      L"الإعدادات السريعة",
      L"การตั้งค่าด่วน",
      L"クイック設定",
      L"快速設定",
      L"快速设置",
      L"빠른 설정",
  };

  WCHAR szWindowText[256];
  if (GetWindowText(hWnd, szWindowText, ARRAYSIZE(szWindowText)) == 0) {
    return false;
  }
  return QuickSettingsStrings.contains(szWindowText);
}
bool IsLikelyDefaultRightAlignedFlyout(HWND hWnd, int left, int width) {
  if (width <= 0 || width > 950) {
    return false;
  }

  HMONITOR monitor = MonitorFromWindow(hWnd, MONITOR_DEFAULTTONEAREST);
  MONITORINFO monitorInfo{
      .cbSize = sizeof(MONITORINFO),
  };
  if (!GetMonitorInfo(monitor, &monitorInfo)) {
    return false;
  }

  UINT monitorDpiX = 96;
  UINT monitorDpiY = 96;
  GetDpiForMonitor(monitor, MDT_DEFAULT, &monitorDpiX, &monitorDpiY);
  int tolerance = std::max(40, static_cast<int>(80 * (monitorDpiX / 96.0f)));
  int defaultX = monitorInfo.rcMonitor.right - width;

  return abs(left - defaultX) <= tolerance;
}
bool IsLikelyTrayAlignedNotificationFlyout(HWND hWnd, int left, int width) {
  if (width <= 0 || width > 950) {
    return false;
  }

  HMONITOR monitor = MonitorFromWindow(hWnd, MONITOR_DEFAULTTONEAREST);
  MONITORINFO monitorInfo{
      .cbSize = sizeof(MONITORINFO),
  };
  if (!GetMonitorInfo(monitor, &monitorInfo)) {
    return false;
  }

  auto monitorName = GetMonitorName(monitor);
  int lastRecordedTrayRightMostEdgeForMonitor =
      Wh_GetIntValue((L"lastRightMostEdgeTray_" + monitorName).c_str(), -1);
  int lastRecordedTrayLeftMostEdgeForMonitor =
      Wh_GetIntValue((L"lastLeftMostEdgeTray_" + monitorName).c_str(), -1);
  if (lastRecordedTrayRightMostEdgeForMonitor <= 0) {
    return false;
  }

  UINT monitorDpiX = 96;
  UINT monitorDpiY = 96;
  GetDpiForMonitor(monitor, MDT_DEFAULT, &monitorDpiX, &monitorDpiY);
  float dpiScale = monitorDpiX / 96.0f;
  float trayCenter;
  if (lastRecordedTrayLeftMostEdgeForMonitor >= 0) {
    trayCenter = (static_cast<float>(lastRecordedTrayRightMostEdgeForMonitor) +
                 static_cast<float>(lastRecordedTrayLeftMostEdgeForMonitor)) /
                2.0f;
  } else {
    trayCenter = static_cast<float>(lastRecordedTrayRightMostEdgeForMonitor) -
                 (width / 2.0f);
  }
  int expectedX = static_cast<int>(trayCenter * dpiScale - (width / 2.0f));
  int tolerance = std::max(40, static_cast<int>(80 * (monitorDpiX / 96.0f)));

  return abs(left - expectedX) <= tolerance;
}
// ---------------------------------------------------------------------------
// XAML content test.
//
// Window class, title and size all fail somewhere: every XAML surface in ShellExperienceHost is
// the same class, the title is localised and sometimes the host's own name, and a size test only
// separates today's layouts. The shell names the roots of these surfaces in its XAML tree, and
// UI Automation exposes those names across the process boundary, so the identifier is the one
// signal that says what a window actually contains.
//
// Measured on this build:
//   notification centre  -> Group id='NotificationCenterGrid' name='通知'
//                           (plus ClearAllButtonControl / CalendarCenterGrid)
//   start menu           -> no such id
//   an app's jump list   -> no such id
// ---------------------------------------------------------------------------
// The header declares this CLSID but does not define it (that needs initguid.h, which would
// redefine every other GUID in this translation unit).
constexpr GUID kClsidCUIAutomation = {
    0xff48dba4, 0x60ef, 0x4201, {0xaa, 0x87, 0x54, 0x10, 0x3e, 0xef, 0x59, 0x4e}};

bool FlyoutHasAutomationId(HWND hWnd, PCWSTR automationId) {
  if (!hWnd || !automationId) return false;
  // A UI Automation query crosses into another process and can block for seconds; it belongs to
  // the worker, never to the XAML thread.
  if (OnUiThread()) return false;
  winrt::com_ptr<IUIAutomation> automation;
  if (FAILED(CoCreateInstance(kClsidCUIAutomation, nullptr, CLSCTX_INPROC_SERVER,
                              IID_PPV_ARGS(automation.put())))) {
    return false;
  }
  winrt::com_ptr<IUIAutomationElement> element;
  if (FAILED(automation->ElementFromHandle(hWnd, element.put())) || !element) {
    return false;
  }
  VARIANT value;
  VariantInit(&value);
  value.vt = VT_BSTR;
  value.bstrVal = SysAllocString(automationId);
  winrt::com_ptr<IUIAutomationCondition> condition;
  HRESULT created =
      automation->CreatePropertyCondition(UIA_AutomationIdPropertyId, value, condition.put());
  VariantClear(&value);
  if (FAILED(created) || !condition) {
    return false;
  }
  winrt::com_ptr<IUIAutomationElement> found;
  // FindFirst lives on the element in this header (uiautomationclient.h), not on the factory.
  if (FAILED(element->FindFirst(TreeScope_Descendants, condition.get(), found.put()))) {
    return false;
  }
  return found != nullptr;
}

bool IsNotificationCenterWindowCandidate(HWND hWnd,
                                         const std::wstring& processFileName,
                                         const std::wstring& windowClassName,
                                         int left,
                                         int width,
                                         int height) {
  if (_wcsicmp(processFileName.c_str(), L"ShellExperienceHost.exe") != 0) {
    return false;
  }

  if (_wcsicmp(windowClassName.c_str(), L"Windows.UI.Core.CoreWindow") != 0) {
    return false;
  }

  if constexpr (kUseAutomationClassification) {
    if (hWnd == g_classifiedNotificationCenter.load()) {
      return true;
    }
  }

  // A tray button that was just tapped says exactly which window is about to appear - but only if
  // it appears promptly, which is why this is compiled out by default (see kUseTrayTapCorrelation).
  if constexpr (kUseTrayTapCorrelation) {
    const int64_t tappedAt = g_expectedFlyoutAtMs.load();
    if (g_expectedFlyoutKind.load() == 1 && tappedAt > 0 && NowMs() - tappedAt < 1500) {
      return true;
    }
  }

  // XAML content next: the shell names the roots of these surfaces and UI Automation exposes
  // those names across processes, so the identifier is the one signal that says what the window
  // actually contains. Cached per handle because this runs on every positioning call.
  if constexpr (kUseAutomationClassification) {
    static HWND cachedHwnd = nullptr;
    static bool cachedResult = false;
    if (hWnd != cachedHwnd) {
      cachedHwnd = hWnd;
      cachedResult = FlyoutHasAutomationId(hWnd, L"NotificationCenterGrid");
    }
    if (cachedResult) {
      return true;
    }
  }

  if (IsNotificationCenterWindow(hWnd, processFileName) || g_notificationCenterWnd == hWnd) {
    return true;
  }

  // Measured signature of the notification centre on this build, from a dump of every
  // flyout host:
  //   ShellExperienceHost.exe + Windows.UI.Core.CoreWindow + visible + 720x1796
  // and what the same dump shows for the neighbours it must not be confused with:
  //   the start menu is 3072 wide, the hidden helpers are 1x1, the control centre is
  //   ShellHost.exe with its own ControlCenterWindow class.
  // The Win32 title is useless here: it is the host's display name, not the flyout's.
  // The class alone is far too broad: every XAML surface in ShellExperienceHost is a
  // Windows.UI.Core.CoreWindow. Measured on this build with the quick settings panel open:
  //
  //   ShellExperienceHost CoreWindow         720x1796 at 1664,0    '通知中心'       <- the flyout
  //   ShellExperienceHost CoreWindow         636x 644 at 1438,1152 '终端 跳转列表'  <- a jump list
  //   ShellHost           ControlCenterWindow 768x1796              '快速设置'       <- own class
  //
  // Both flyouts span the work area's height; a jump list is a short box. That is the test:
  // the *work area* height (screen minus taskbar) rather than a literal, plus a width bound
  // that keeps full-width surfaces (the 3072-wide start menu) out. The width lower bound stays
  // loose because the flyout animates its size while opening and a scan can land mid-animation.
  RECT workArea{};
  if (!SystemParametersInfoW(SPI_GETWORKAREA, 0, &workArea, 0)) {
    return false;
  }
  const int workHeight = workArea.bottom - workArea.top;
  const int screenWidth = GetSystemMetrics(SM_CXSCREEN);
  const bool spansWorkArea = workHeight > 0 && height >= workHeight * 95 / 100;
  const bool isColumn = width > 50 && (screenWidth <= 0 || width < screenWidth / 2);
  if (spansWorkArea && isColumn) {
    return true;
  }

  if (IsControlCenterWindowByTitle(hWnd, processFileName)) {
    return false;
  }

  return IsLikelyDefaultRightAlignedFlyout(hWnd, left, width) ||
         IsLikelyTrayAlignedNotificationFlyout(hWnd, left, width);
}
// Overload for the callers in the other dependency mod, which pass only the width. It measures
// the window itself so every caller gets the same full-height test.
bool IsNotificationCenterWindowCandidate(HWND hWnd, const std::wstring& processFileName,
                                         const std::wstring& windowClassName, int left,
                                         int width) {
  RECT rect{};
  if (!GetWindowRect(hWnd, &rect)) {
    return false;
  }
  return IsNotificationCenterWindowCandidate(hWnd, processFileName, windowClassName, left,
                                             width, rect.bottom - rect.top);
}

bool IsControlCenterWindowCandidate(HWND hWnd,
                                    const std::wstring& processFileName,
                                    const std::wstring& windowClassName,
                                    int width) {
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
    // Older builds host the panel here. Require the same shape as the notification centre so a
    // short CoreWindow popup (an app's jump list, measured 636x644) cannot be taken for it.
    RECT rect{};
    RECT workArea{};
    if (GetWindowRect(hWnd, &rect) &&
        SystemParametersInfoW(SPI_GETWORKAREA, 0, &workArea, 0)) {
      const int workHeight = workArea.bottom - workArea.top;
      const bool spansWorkArea =
          workHeight > 0 && (rect.bottom - rect.top) >= workHeight * 95 / 100;
      const int screenWidth = GetSystemMetrics(SM_CXSCREEN);
      const bool isColumn =
          width > 50 && (screenWidth <= 0 || width < screenWidth / 2);
      if (spansWorkArea && isColumn) {
        return true;
      }
    }
    return false;
  }

  return g_controlCenterWnd == hWnd;
}
// One-shot diagnostic: list the ShellExperienceHost CoreWindow windows with their titles
// and rectangles, so the flyout can be matched by what it actually reports instead of by a
// guess at its title.
void TraceShellExperienceHostWindows() {
  EnumWindows(
      [](HWND hwnd, LPARAM) -> BOOL {
        DWORD processId = 0;
        GetWindowThreadProcessId(hwnd, &processId);
        if (!processId) return TRUE;
        std::wstring processFileName = GetProcessExeName(processId);
        // All the hosts that can own a flyout, not just ShellExperienceHost: the control
        // centre already lives in ShellHost.exe with its own window class, so the
        // notification centre may too on this build.
        if (_wcsicmp(processFileName.c_str(), L"ShellExperienceHost.exe") != 0 &&
            _wcsicmp(processFileName.c_str(), L"ShellHost.exe") != 0 &&
            _wcsicmp(processFileName.c_str(), L"StartMenuExperienceHost.exe") != 0 &&
            _wcsicmp(processFileName.c_str(), L"explorer.exe") != 0 &&
            _wcsicmp(processFileName.c_str(), L"ShellApp.exe") != 0) {
          return TRUE;
        }
        WCHAR className[256] = {};
        GetClassName(hwnd, className, ARRAYSIZE(className));
        WCHAR title[256] = {};
        GetWindowText(hwnd, title, ARRAYSIZE(title));
        RECT rect{};
        GetWindowRect(hwnd, &rect);
        wchar_t line[512] = {};
        swprintf_s(line,
                   L"seh-window: proc=%s class=%s visible=%d title=\"%s\" rect=%ld,%ld %ldx%ld",
                   processFileName.c_str(), className, IsWindowVisible(hwnd) ? 1 : 0, title,
                   rect.left, rect.top, rect.right - rect.left, rect.bottom - rect.top);
        AppendTextTrace(line);
        return TRUE;
      },
      0);
}

HWND FindNotificationCenterWindow() {
  // The worker's verdict first: it costs one atomic read.
  if (HWND classified = g_classifiedNotificationCenter.load()) {
    if (IsWindow(classified)) {
      return classified;
    }
  }
  // Enumerating every top-level window and resolving each one's process name is far too expensive
  // for the XAML thread - that is what froze the taskbar. Only the worker may do it.
  if (OnUiThread()) {
    return nullptr;
  }
  // Ask the sandboxed host next: it knows the window's title, this process cannot read it.
  if (HWND reported = QueryReportedNotificationCenterHwnd()) {
    if (IsWindow(reported)) {
      return reported;
    }
  }
  HWND foundWindow = nullptr;
  EnumWindows(
      [](HWND hwnd, LPARAM lParam) -> BOOL {
        if (IsWindowVisible(hwnd) == FALSE) {
          return TRUE;
        }
        DWORD processId = 0;
        GetWindowThreadProcessId(hwnd, &processId);
        if (!processId) {
          return TRUE;
        }
        std::wstring processFileName = GetProcessExeName(processId);
        RECT rect{};
        if (!GetWindowRect(hwnd, &rect)) {
          return TRUE;
        }
        WCHAR className[256];
        if (GetClassName(hwnd, className, ARRAYSIZE(className)) == 0) {
          return TRUE;
        }
        std::wstring windowClassName(className);
        const bool accepted = IsNotificationCenterWindowCandidate(
            hwnd, processFileName, windowClassName, rect.left, rect.right - rect.left,
            rect.bottom - rect.top);
        {
          // Diagnostic: which windows this enumeration sees, and what it decides about
          // each. Without it, "found=0" says nothing about why.
          wchar_t markerPath[MAX_PATH] = {};
          if (GetTempPathW(MAX_PATH, markerPath) &&
              wcscat_s(markerPath, L"windock-seh-enum") == 0 &&
              GetFileAttributesW(markerPath) != INVALID_FILE_ATTRIBUTES) {
            // One shot: without deleting it the enumeration ran on every apply and flooded
            // the trace with hundreds of lines per second.
            DeleteFileW(markerPath);
            WCHAR title[256] = {};
            GetWindowText(hwnd, title, ARRAYSIZE(title));
            wchar_t line[512] = {};
            swprintf_s(line,
                       L"enum: proc=%s class=%s visible=%d title=\"%s\" rect=%ld,%ld %ldx%ld accepted=%d",
                       processFileName.c_str(), windowClassName.c_str(),
                       IsWindowVisible(hwnd) ? 1 : 0, title, rect.left, rect.top,
                       rect.right - rect.left, rect.bottom - rect.top, accepted ? 1 : 0);
            AppendTextTrace(line);
          }
        }
        if (!accepted) {
          return TRUE;
        }
        *reinterpret_cast<HWND*>(lParam) = hwnd;
        return FALSE;
      },
      reinterpret_cast<LPARAM>(&foundWindow));
  return foundWindow;
}
HWND FindControlCenterWindow() {
  if (OnUiThread()) {
    return nullptr;
  }
  HWND foundWindow = nullptr;
  EnumWindows(
      [](HWND hwnd, LPARAM lParam) -> BOOL {
        if (IsWindowVisible(hwnd) == FALSE) {
          return TRUE;
        }
        DWORD processId = 0;
        GetWindowThreadProcessId(hwnd, &processId);
        if (!processId) {
          return TRUE;
        }

        WCHAR className[256] = L"<unknown>";
        GetClassNameW(hwnd, className, ARRAYSIZE(className));
        std::wstring windowClassName = className;
        std::wstring processFileName = GetProcessExeName(processId);
        RECT rect{};
        if (!GetWindowRect(hwnd, &rect)) {
          return TRUE;
        }

        if (IsNotificationCenterWindowCandidate(
                hwnd, processFileName, windowClassName, rect.left,
                rect.right - rect.left, rect.bottom - rect.top)) {
          return TRUE;
        }

        if (!IsControlCenterWindowCandidate(
                hwnd, processFileName, windowClassName,
                rect.right - rect.left)) {
          return TRUE;
        }

        *reinterpret_cast<HWND*>(lParam) = hwnd;
        return FALSE;
      },
      reinterpret_cast<LPARAM>(&foundWindow));
  return foundWindow;
}
int GetDefaultFlyoutRightAlignedX(HWND hWnd, int width) {
  HMONITOR monitor = MonitorFromWindow(hWnd, MONITOR_DEFAULTTONEAREST);
  MONITORINFO monitorInfo{
      .cbSize = sizeof(MONITORINFO),
  };
  if (!GetMonitorInfo(monitor, &monitorInfo)) {
    return 0;
  }

  return monitorInfo.rcMonitor.right - width;
}
bool SyncNotificationCenterWindowPosition(bool restoreOriginal) {
  if ((!restoreOriginal && g_unloading) || !SetWindowPos_Original) {
    return false;
  }

  HWND hWnd = g_notificationCenterWnd;
  if (restoreOriginal) {
    if (!hWnd || !IsWindow(hWnd)) {
      g_notificationCenterWnd = nullptr;
      g_notificationCenterOriginalX = -1;
      g_notificationCenterRestorePending = false;
      return false;
    }
  } else if (!hWnd || !IsWindow(hWnd)) {
    hWnd = FindNotificationCenterWindow();
  }
  if (!hWnd) {
    return false;
  }

  RECT rect;
  if (!GetWindowRect(hWnd, &rect)) {
    return false;
  }

  if (restoreOriginal) {
    const int restoreX =
      GetDefaultFlyoutRightAlignedX(hWnd, rect.right - rect.left);
    if (rect.left != restoreX) {
      SetWindowPos_Original(hWnd, nullptr, restoreX, rect.top,
                            rect.right - rect.left, rect.bottom - rect.top,
                            SWP_NOZORDER | SWP_NOACTIVATE);
    }
    g_notificationCenterWnd = nullptr;
    g_notificationCenterOriginalX = -1;
    g_notificationCenterRestorePending = false;
    return true;
  }

  DWORD processId = 0;
  GetWindowThreadProcessId(hWnd, &processId);
  if (!processId) {
    return false;
  }

  std::wstring processFileName = GetProcessExeName(processId);
  WCHAR className[256] = L"<unknown>";
  GetClassNameW(hWnd, className, ARRAYSIZE(className));
  std::wstring windowClassName = className;
  if (IsControlCenterWindowCandidate(hWnd, processFileName, windowClassName,
                                     rect.right - rect.left)) {
    return false;
  }
  if (!IsNotificationCenterWindowCandidate(hWnd, processFileName, windowClassName,
                                           rect.left, rect.right - rect.left,
                                           rect.bottom - rect.top)) {
    return false;
  }

  if (g_notificationCenterWnd != hWnd || g_notificationCenterOriginalX < 0) {
    g_notificationCenterWnd = hWnd;
    g_notificationCenterOriginalX =
        GetDefaultFlyoutRightAlignedX(hWnd, rect.right - rect.left);
  }

  HMONITOR monitor = MonitorFromWindow(hWnd, MONITOR_DEFAULTTONEAREST);
  MONITORINFO monitorInfo{
      .cbSize = sizeof(MONITORINFO),
  };
  GetMonitorInfo(monitor, &monitorInfo);
  auto monitorName = GetMonitorName(monitor);
  int lastRecordedTrayRightMostEdgeForMonitor = Wh_GetIntValue((L"lastRightMostEdgeTray_" + monitorName).c_str(), -1);
  // Prefer the live value, then the cross-process one, then the stored one: this code
  // runs inside ShellExperienceHost.exe when the shell positions its own flyout, where
  // ApplyStyle never ran.
  if (g_dockRightEdgeForFlyout.load() <= 0) {
    // This instance never ran ApplyStyle, so it is the sandboxed one: ask the pipe for the
    // current edge before using anything cached. Doing it here, inside the positioning call,
    // is what removes the jump - the first arrange already knows the right value.
    const int fromPipe = QueryDockEdgeFromPipe();
    if (fromPipe > 0) {
      g_dockEdgeFromPeer = fromPipe;
      wchar_t line[160] = {};
      swprintf_s(line, L"pipe-hit: edge=%d pid=%lu", fromPipe, GetCurrentProcessId());
      AppendTextTrace(line);
    } else {
      wchar_t line[160] = {};
      swprintf_s(line, L"pipe-miss: pid=%lu", GetCurrentProcessId());
      AppendTextTrace(line);
    }
  }
  if (g_dockEdgeFromPeer.load() > 0) {
    lastRecordedTrayRightMostEdgeForMonitor = g_dockEdgeFromPeer.load();
  } else if (g_dockRightEdgeForFlyout.load() > 0) {
    lastRecordedTrayRightMostEdgeForMonitor = g_dockRightEdgeForFlyout.load();
  } else if (ReadPublishedDockRightEdge() > 0) {
    lastRecordedTrayRightMostEdgeForMonitor = ReadPublishedDockRightEdge();
  }
  if (lastRecordedTrayRightMostEdgeForMonitor <= 0) {
    Wh_Log(L"[SetWindowPos] No reference state for monitor %s", monitorName.c_str());
    return false;
  }

  UINT monitorDpiX = 96;
  UINT monitorDpiY = 96;
  GetDpiForMonitor(monitor, MDT_DEFAULT, &monitorDpiX, &monitorDpiY);
  float dpiScale = monitorDpiX / 96.0f;
  // No extra inset: the anchor is the dock's right edge, which is already inside the
  // screen. The old +12 pushed the flyout past the dock so it no longer lined up.
  int x = static_cast<int>(lastRecordedTrayRightMostEdgeForMonitor * dpiScale - (Wh_GetIntSetting(L"AlignFlyoutInner") ? (rect.right - rect.left) : ((rect.right - rect.left) / 2.0f)));
  // What the flyout was positioned from, so a misalignment can be traced to a stale
  // anchor instead of guessed at.
  AppendApplyTrace(L"flyout", static_cast<double>(lastRecordedTrayRightMostEdgeForMonitor),
                   static_cast<unsigned>(x), static_cast<double>(rect.left),
                   dpiScale, static_cast<double>(rect.right - rect.left),
                   static_cast<double>(GetCurrentProcessId()),
                   static_cast<double>(reinterpret_cast<uintptr_t>(hWnd)));
  if (x != rect.left) {
    SetWindowPos_Original(hWnd, nullptr, x, rect.top, rect.right - rect.left,
                          rect.bottom - rect.top,
                          SWP_NOZORDER | SWP_NOACTIVATE);
    Wh_Log(L"[SetWindowPos] New X %d", x);
  }
  return true;
}
bool SyncControlCenterWindowPosition(bool restoreOriginal) {
  if ((!restoreOriginal && g_unloading) || !SetWindowPos_Original) {
    return false;
  }

  HWND hWnd = g_controlCenterWnd;
  if (restoreOriginal) {
    if (!hWnd || g_controlCenterOriginalX < 0 || !IsWindow(hWnd)) {
      g_controlCenterWnd = nullptr;
      g_controlCenterOriginalX = -1;
      g_controlCenterRestorePending = false;
      return false;
    }
  } else if (!hWnd || !IsWindow(hWnd)) {
    hWnd = FindControlCenterWindow();
  }
  if (!hWnd) {
    return false;
  }

  RECT rect;
  if (!GetWindowRect(hWnd, &rect)) {
    return false;
  }

  if (restoreOriginal) {
    if (g_controlCenterOriginalX < 0) {
      return false;
    }
    if (rect.left != g_controlCenterOriginalX) {
      SetWindowPos_Original(hWnd, nullptr, g_controlCenterOriginalX, rect.top,
                            rect.right - rect.left, rect.bottom - rect.top,
                            SWP_NOZORDER | SWP_NOACTIVATE);
    }
    g_controlCenterWnd = nullptr;
    g_controlCenterOriginalX = -1;
    g_controlCenterRestorePending = false;
    return true;
  }

  if (Wh_GetIntSetting(L"MoveFlyoutControlCenter") == 0) {
    return false;
  }

  DWORD processId = 0;
  GetWindowThreadProcessId(hWnd, &processId);
  if (!processId) {
    return false;
  }

  WCHAR className[256] = L"<unknown>";
  GetClassNameW(hWnd, className, ARRAYSIZE(className));
  std::wstring windowClassName = className;
  std::wstring processFileName = GetProcessExeName(processId);
  if (IsNotificationCenterWindowCandidate(hWnd, processFileName, windowClassName,
                                          rect.left, rect.right - rect.left,
                                          rect.bottom - rect.top)) {
    return false;
  }
  if (!IsControlCenterWindowCandidate(hWnd, processFileName, windowClassName,
                                      rect.right - rect.left)) {
    return false;
  }

  if (g_controlCenterWnd != hWnd || g_controlCenterOriginalX < 0) {
    g_controlCenterWnd = hWnd;
    g_controlCenterOriginalX = rect.left;
  }

  HMONITOR monitor = MonitorFromWindow(hWnd, MONITOR_DEFAULTTONEAREST);
  auto monitorName = GetMonitorName(monitor);
  int lastRecordedTrayRightMostEdgeForMonitor =
      Wh_GetIntValue((L"lastRightMostEdgeTray_" + monitorName).c_str(), -1);
  if (lastRecordedTrayRightMostEdgeForMonitor <= 0) {
    Wh_Log(L"[SetWindowPos] No control center reference state for monitor %s",
           monitorName.c_str());
    return false;
  }

  UINT monitorDpiX = 96;
  UINT monitorDpiY = 96;
  GetDpiForMonitor(monitor, MDT_DEFAULT, &monitorDpiX, &monitorDpiY);
  float dpiScale = monitorDpiX / 96.0f;
  int x = static_cast<int>(lastRecordedTrayRightMostEdgeForMonitor * dpiScale -
                           (Wh_GetIntSetting(L"AlignFlyoutInner")
                                ? (rect.right - rect.left)
                                : ((rect.right - rect.left) / 2.0f)));
  if (x != rect.left) {
    SetWindowPos_Original(hWnd, nullptr, x, rect.top, rect.right - rect.left,
                          rect.bottom - rect.top,
                          SWP_NOZORDER | SWP_NOACTIVATE);
    Wh_Log(L"[SetWindowPos] Control center new X %d", x);
  }
  return true;
}
// MoveWindow is the other way the shell can place a window, and it is not covered by the
// SetWindowPos hook. Tracing it settles which API performs the first placement of the flyout -
// the one that decides whether the opening animation starts in the right place.
using MoveWindow_t = BOOL(WINAPI*)(HWND, int, int, int, int, BOOL);
MoveWindow_t MoveWindow_Original;
BOOL WINAPI MoveWindow_Hook(HWND hWnd, int X, int Y, int nWidth, int nHeight, BOOL bRepaint) {
  if (!MoveWindow_Original) return FALSE;
  DWORD processId = 0;
  if (hWnd && GetWindowThreadProcessId(hWnd, &processId)) {
    WCHAR className[256] = L"<unknown>";
    GetClassNameW(hWnd, className, ARRAYSIZE(className));
    if (_wcsicmp(className, L"Windows.UI.Core.CoreWindow") == 0) {
      std::wstring processFileName = GetProcessExeName(processId);
      if (_wcsicmp(processFileName.c_str(), L"ShellExperienceHost.exe") == 0 && nWidth > 50) {
        wchar_t line[200] = {};
        swprintf_s(line, L"movewindow: pid=%lu x=%d w=%d", processId, X, nWidth);
        AppendTextTrace(line);
      }
    }
  }
  return MoveWindow_Original(hWnd, X, Y, nWidth, nHeight, bRepaint);
}

// A DWM-cloaked window is one the shell has created but not shown yet. Moving it at that point
// interferes with the shell's own show sequence, which then fails to bring it up at all - the
// symptom being a notification centre that never appears. Positions are only adjusted for a
// window that is already on screen.
bool IsWindowCloaked(HWND hWnd) {
  DWORD cloaked = 0;
  if (SUCCEEDED(DwmGetWindowAttribute(hWnd, DWMWA_CLOAKED, &cloaked, sizeof(cloaked)))) {
    return cloaked != 0;
  }
  return false;
}

// The SetWindowPos hook runs for every window in the process, so it must not read settings on
// each call: these mirror the three values it needs and are refreshed when settings change.
std::atomic<bool> g_cachedMoveFlyoutControlCenter{true};
std::atomic<bool> g_cachedMoveFlyoutNotificationCenter{true};
std::atomic<bool> g_cachedAlignFlyoutInner{true};

void RefreshCachedFlyoutSettings() {
  g_cachedMoveFlyoutControlCenter = Wh_GetIntSetting(L"MoveFlyoutControlCenter") != 0;
  g_cachedMoveFlyoutNotificationCenter = Wh_GetIntSetting(L"MoveFlyoutNotificationCenter") != 0;
  g_cachedAlignFlyoutInner = Wh_GetIntSetting(L"AlignFlyoutInner") != 0;
}

BOOL WINAPI SetWindowPos_Hook(HWND hWnd, HWND hWndInsertAfter, int X, int Y, int cx, int cy, UINT uFlags) {
  // Fast path first. This hook sees every SetWindowPos in the process - menus, tooltips, the IME
  // window, every animation frame - so anything expensive here delays all of them. Class lookup is
  // local and cheap; only the two flyout classes are worth a process lookup, and the settings are
  // cached instead of read per call.
  if (!hWnd) {
    return SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags);
  }
  WCHAR className[256] = L"<unknown>";
  GetClassNameW(hWnd, className, ARRAYSIZE(className));
  const bool interestingClass =
      _wcsicmp(className, L"Windows.UI.Core.CoreWindow") == 0 ||
      _wcsicmp(className, L"ControlCenterWindow") == 0;
  if (!interestingClass) {
    return SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags);
  }
  DWORD processId = 0;
  if (!GetWindowThreadProcessId(hWnd, &processId)) {
    return SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags);
  }
  const bool userDefinedMoveFlyoutControlCenter = g_cachedMoveFlyoutControlCenter.load();
  const bool userDefinedMoveFlyoutNotificationCenter = g_cachedMoveFlyoutNotificationCenter.load();
  const bool alignFlyoutInner = g_cachedAlignFlyoutInner.load();
  std::wstring windowClassName = className;
  std::wstring processFileName = GetProcessExeName(processId);
  const int originalX = X;
  const bool isShellExperienceHostCoreWindow = _wcsicmp(processFileName.c_str(), L"ShellExperienceHost.exe") == 0 && _wcsicmp(windowClassName.c_str(), L"Windows.UI.Core.CoreWindow") == 0;
  RECT flyoutRectForMatch{};
  GetWindowRect(hWnd, &flyoutRectForMatch);
  const bool isNotificationCenter =
      isShellExperienceHostCoreWindow &&
      IsNotificationCenterWindowCandidate(hWnd, processFileName, windowClassName, X, cx,
                                          flyoutRectForMatch.bottom - flyoutRectForMatch.top);
  const bool isControlCenter = IsControlCenterWindowCandidate(hWnd, processFileName, windowClassName, cx);
  if constexpr (kUseAutomationClassification) {
    if (isNotificationCenter) {
      // Installed in the process that owns the window: a subclass cannot be installed from
      // outside. Once it is there, the explorer instance can hand this one the dock edge by
      // message before the window is arranged.
      EnsureFlyoutSubclassed(hWnd);
      // Tell the explorer instance what this window is. The verdict comes from the window's own
      // title, which only this process can read for its own XAML surfaces; the explorer side then
      // stops guessing from size and position.
      if (g_dockRightEdgeForFlyout.load() <= 0) {  // this is the sandboxed instance
        ReportFlyoutKind(hWnd, 1);
      }
    }
  }
  if (isNotificationCenter) {
    wchar_t line[200] = {};
    swprintf_s(line, L"setwindowpos: pid=%lu x=%d w=%d flags=0x%08X", processId, X, cx,
               uFlags);
    AppendTextTrace(line);
  }
  // The taskbar's jump lists are explorer-hosted XAML popups, positioned by the shell from the
  // button's *layout* position. The dock moves the cluster with a composition offset the shell
  // knows nothing about, so tracing what it asks for shows how far off it is.
  if (_wcsicmp(windowClassName.c_str(), L"Xaml_WindowedPopupClass") == 0) {
    wchar_t line[220] = {};
    swprintf_s(line, L"jumplist: pid=%lu x=%d y=%d w=%d h=%d flags=0x%08X", processId, X, Y,
               cx, cy, uFlags);
    AppendTextTrace(line);
  }
  const bool shouldMoveControlCenter =
      kEnableFlyoutAlignment && userDefinedMoveFlyoutControlCenter && isControlCenter;
  const bool shouldMoveNotificationCenter =
      kEnableFlyoutAlignment && userDefinedMoveFlyoutNotificationCenter &&
      isNotificationCenter && !IsWindowCloaked(hWnd);
  const bool shouldRestoreControlCenter = !userDefinedMoveFlyoutControlCenter && g_controlCenterRestorePending && isControlCenter;
  const bool shouldRestoreNotificationCenter = !userDefinedMoveFlyoutNotificationCenter && g_notificationCenterRestorePending && isNotificationCenter;

  if (!g_unloading && (shouldRestoreControlCenter || shouldRestoreNotificationCenter)) {
    Wh_Log(L"[SetWindowPos] PID: %lu | EXE: %s | Class: %s | HWND: 0x%p | Pos: (%d,%d) Size: %dx%d Flags: 0x%08X | restore pending", processId, processFileName.c_str(), windowClassName.c_str(), hWnd, X, Y, cx, cy, uFlags);
    if (shouldRestoreNotificationCenter) {
      int restoreX = GetDefaultFlyoutRightAlignedX(hWnd, cx);
      if (X != restoreX) {
        X = restoreX;
      }
      g_notificationCenterWnd = hWnd;
      g_notificationCenterOriginalX = -1;
      g_notificationCenterRestorePending = false;
      Wh_Log(L"[SetWindowPos] Restoring notification center X=%d", X);
      return SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags);
    }
    if (shouldRestoreControlCenter && g_controlCenterOriginalX >= 0) {
      int restoreX = g_controlCenterOriginalX;
      if (X != restoreX) {
        X = restoreX;
      }
      g_controlCenterWnd = hWnd;
      g_controlCenterRestorePending = false;
      Wh_Log(L"[SetWindowPos] Restoring control center X=%d", X);
      return SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags);
    }
  }

  if (isNotificationCenter) {
    // Do not move a window that is already where we want it: issuing SetWindowPos anyway re-enters
    // this hook, and with the shell re-asserting its own position right after, the two sides used to
    // ping-pong between x=2280 and x=1704 for as long as the flyout stayed open.
    if (shouldMoveNotificationCenter && g_notificationCenterWnd == hWnd && X == g_lastAppliedNotificationCenterX) {
      return SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags);
    }
    wchar_t line[220] = {};
    swprintf_s(line, L"hook-move: move=%d restorePending=%d shouldMove=%d pid=%lu",
               userDefinedMoveFlyoutNotificationCenter ? 1 : 0,
               g_notificationCenterRestorePending ? 1 : 0,
               shouldMoveNotificationCenter ? 1 : 0, processId);
    AppendTextTrace(line);
  }
  if (!g_unloading && (shouldMoveControlCenter || shouldMoveNotificationCenter)) {
    Wh_Log(L"[SetWindowPos] PID: %lu | EXE: %s | Class: %s | HWND: 0x%p | Pos: (%d,%d) Size: %dx%d Flags: 0x%08X", processId, processFileName.c_str(), windowClassName.c_str(), hWnd, X, Y, cx, cy, uFlags);
    HMONITOR monitor = MonitorFromWindow(hWnd, MONITOR_DEFAULTTONEAREST);
    MONITORINFO monitorInfo{
        .cbSize = sizeof(MONITORINFO),
    };
    GetMonitorInfo(monitor, &monitorInfo);
    auto monitorName = GetMonitorName(monitor);
    int lastRecordedTrayRightMostEdgeForMonitor = Wh_GetIntValue((L"lastRightMostEdgeTray_" + monitorName).c_str(), -1);
    int lastRecordedTrayLeftMostEdgeForMonitor = Wh_GetIntValue((L"lastLeftMostEdgeTray_" + monitorName).c_str(), -1);
    Wh_Log(L"Retrieved tray edges for %s -> left=%d right=%d", monitorName.c_str(), lastRecordedTrayLeftMostEdgeForMonitor, lastRecordedTrayRightMostEdgeForMonitor);

    bool haveTrayEdges = lastRecordedTrayRightMostEdgeForMonitor > 0 && lastRecordedTrayLeftMostEdgeForMonitor >= 0;
    // The resolver knows the live dock edge (message, then this process, then the pipe, then the
    // stored value), so it is authoritative even when this monitor's stored edges are missing.
    const int resolvedDockEdge = ResolveDockRightEdge();
    if (shouldMoveNotificationCenter && (resolvedDockEdge > 0 || haveTrayEdges)) {
      UINT monitorDpiX = 96;
      UINT monitorDpiY = 96;
      GetDpiForMonitor(monitor, MDT_DEFAULT, &monitorDpiX, &monitorDpiY);
      float dpiScale = monitorDpiX / 96.0f;
      // Same rule as SyncNotificationCenterWindowPosition: the flyout's right edge lands on the
      // dock's right edge. It used to centre the window over the tray here, which put it at a
      // different x than the sync did and made the popup jump between the two.
      int anchorForFlyout = resolvedDockEdge;
      if (anchorForFlyout <= 0) {
        anchorForFlyout = lastRecordedTrayRightMostEdgeForMonitor;
      }
      X = static_cast<int>(anchorForFlyout * dpiScale -
                           (alignFlyoutInner ? cx : (cx / 2.0f)));
      {
        int monitorLeft = static_cast<int>(monitorInfo.rcMonitor.left);
        int monitorRight = static_cast<int>(monitorInfo.rcMonitor.right - cx);
        X = X < monitorLeft ? monitorLeft : (X > monitorRight ? monitorRight : X);
      }
      const bool isNewNotificationCenterWindow = g_notificationCenterWnd != hWnd;
      g_notificationCenterWnd = hWnd;
      if (isNewNotificationCenterWindow || g_notificationCenterOriginalX < 0) {
        g_notificationCenterOriginalX = originalX;
      }
      Wh_Log(L"[SetWindowPos] Notification center -> anchor %d (scaled %f)",
             anchorForFlyout, anchorForFlyout * dpiScale);
    } else if (shouldMoveNotificationCenter) {
      // No usable reference geometry for this monitor (the stored tray edges read back as -1, and
      // the monitor name resolved to "default"). Do NOT guess a position from monitorCenterX:
      // with an invalid monitor rect that is 0, which clamped the window to x=0 and left the
      // notification centre stuck off to the left instead of appearing. Leaving the shell's own
      // position alone is the only safe answer here.
      Wh_Log(L"[SetWindowPos] Notification center: no tray edges for %s, leaving position alone",
             monitorName.c_str());
    } else if (shouldMoveControlCenter && lastRecordedTrayRightMostEdgeForMonitor > 0) {
      UINT monitorDpiX = 96;
      UINT monitorDpiY = 96;
      GetDpiForMonitor(monitor, MDT_DEFAULT, &monitorDpiX, &monitorDpiY);
      float dpiScale = monitorDpiX / 96.0f;
      X = static_cast<int>(lastRecordedTrayRightMostEdgeForMonitor * dpiScale - (alignFlyoutInner ? cx : (cx / 2.0f)));
      {
        int monitorLeft = static_cast<int>(monitorInfo.rcMonitor.left);
        int monitorRight = static_cast<int>(monitorInfo.rcMonitor.right - cx);
        X = X < monitorLeft ? monitorLeft : (X > monitorRight ? monitorRight : X);
      }
      const bool isNewControlCenterWindow = g_controlCenterWnd != hWnd;
      g_controlCenterWnd = hWnd;
      if (isNewControlCenterWindow || g_controlCenterOriginalX < 0) {
        g_controlCenterOriginalX = originalX;
      }
      Wh_Log(L"[SetWindowPos] New X %d", X);
    } else {
      Wh_Log(L"[SetWindowPos] No reference state for monitor %s", monitorName.c_str());
    }
  }

  return SetWindowPos_Original(hWnd, hWndInsertAfter, X, Y, cx, cy, uFlags);
}
bool HookFlyoutDwmApi() {
  HMODULE dwmapiModule = LoadLibraryEx(L"dwmapi.dll", nullptr, LOAD_LIBRARY_SEARCH_SYSTEM32);
  if (!dwmapiModule) {
    Wh_Log(L"Failed to load dwmapi.dll");
    return false;
  }

  auto pDwmSetWindowAttribute =
      (decltype(&DwmSetWindowAttribute))GetProcAddress(dwmapiModule,
                                                       "DwmSetWindowAttribute");
  if (!pDwmSetWindowAttribute) {
    Wh_Log(L"Failed to get address of DwmSetWindowAttribute");
    return false;
  }

  if (DwmSetWindowAttribute_Original) {
    return true;
  }

  if (!WindhawkUtils::SetFunctionHook(pDwmSetWindowAttribute,
                                      DwmSetWindowAttribute_Hook,
                                      &DwmSetWindowAttribute_Original)) {
    Wh_Log(L"Failed to hook DwmSetWindowAttribute");
    return false;
  }

  Wh_Log(L"Successfully hooked DwmSetWindowAttribute");
  return true;
}
HMODULE g_preloadedModules[3];
// The per-mod init paths below load these modules one after another. Loading
// them concurrently first turns those later LoadLibraryEx calls into cheap
// reference-count bumps instead of a second trip through the loader, which is
// the slowest part of mod init for modules that are not resident yet.
void PreloadModulesInParallel() {
  struct Preload {
    PCWSTR name;
    DWORD flags;
  };
  static const Preload kModules[ARRAYSIZE(g_preloadedModules)] = {
      {L"user32.dll", 0},
      {L"taskbar.dll", LOAD_LIBRARY_SEARCH_SYSTEM32},
      {L"dwmapi.dll", LOAD_LIBRARY_SEARCH_SYSTEM32},
  };

  const int64_t start = NowMs();
  std::vector<std::thread> workers;
  workers.reserve(ARRAYSIZE(kModules));
  for (size_t i = 0; i < ARRAYSIZE(kModules); i++) {
    if (HMODULE loaded = GetModuleHandleW(kModules[i].name)) {
      g_preloadedModules[i] = loaded;
      continue;
    }
    try {
      workers.emplace_back([i]() {
        HMODULE module =
            LoadLibraryExW(kModules[i].name, nullptr, kModules[i].flags);
        g_preloadedModules[i] = module;
        if (!module) {
          Wh_Log(L"Failed to preload %s", kModules[i].name);
        }
      });
    } catch (...) {
      // Thread creation failed: load inline so the module is still there.
      g_preloadedModules[i] =
          LoadLibraryExW(kModules[i].name, nullptr, kModules[i].flags);
    }
  }
  for (auto& worker : workers) {
    if (worker.joinable()) {
      worker.join();
    }
  }

  int preloaded = 0;
  for (HMODULE module : g_preloadedModules) {
    if (module) {
      preloaded++;
    }
  }
  const int elapsed = static_cast<int>(NowMs() - start);
  g_initPreloadMs = elapsed;
  Wh_Log(L"Preloaded %d/%d modules in %d ms", preloaded,
         static_cast<int>(ARRAYSIZE(kModules)), elapsed);
}
BOOL Wh_ModInit() {
  g_initStartMs = NowMs();
  g_initPreloadMs = 0;
  g_initHooksDoneMs = 0;
  g_afterInitStartMs = 0;
  g_afterInitTbIconMs = 0;
  g_afterInitStartBtnMs = 0;
  g_initTimingLogged = false;
  Wh_Log(L"======================================================");
  // Only explorer.exe loads all three modules below; the partial mode used for
  // ShellExperienceHost.exe needs dwmapi.dll only, so parallelising there would
  // just pull taskbar.dll into an unrelated process.
  if (IsExplorer()) {
    PreloadModulesInParallel();
  }
  HMODULE moduleUser32 = LoadLibraryW(L"user32.dll");
  if (moduleUser32) {
    auto pSetWindowPos = (SetWindowPos_t)GetProcAddress(moduleUser32, "SetWindowPos");
    if (pSetWindowPos) {
      if (auto pMoveWindow =
              reinterpret_cast<MoveWindow_t>(GetProcAddress(moduleUser32, "MoveWindow"))) {
        WindhawkUtils::SetFunctionHook(pMoveWindow, MoveWindow_Hook,
                                          &MoveWindow_Original);
      }
      if (WindhawkUtils::SetFunctionHook(pSetWindowPos, SetWindowPos_Hook,
                                             &SetWindowPos_Original)) {
        Wh_Log(L"Successfully hooked SetWindowPos");
      } else {
        Wh_Log(L"Failed to hook SetWindowPos");
      }
    } else {
      Wh_Log(L"Failed to get address of SetWindowPos");
    }
  } else {
    Wh_Log(L"Failed to load user32.dll");
  }
  if (!IsExplorer()) {
    g_PartialMode = true;
    LoadSettingsStartButtonPosition();
    Wh_Log(L"Not explorer.exe; setting g_PartialMode to true");
    WCHAR moduleFilePath[MAX_PATH];
    if (GetModuleFileName(nullptr, moduleFilePath, ARRAYSIZE(moduleFilePath))) {
      if (PCWSTR moduleFileName = wcsrchr(moduleFilePath, L'\\')) {
        moduleFileName++;
        if (_wcsicmp(moduleFileName, L"ShellExperienceHost.exe") == 0) {
          HookFlyoutDwmApi();
        }
      }
    }
    HMODULE moduleStartDocked = GetModuleHandle(L"StartDocked.dll");
    if (moduleStartDocked) {
      WindhawkUtils::SYMBOL_HOOK hook[] = {{{LR"(private: void __cdecl StartDocked::StartSizingFrame::UpdateWindowRegion(class Windows::Foundation::Size))"}, &StartDocked__StartSizingFrame_UpdateWindowRegion_WithArgs_Original, StartDocked__StartSizingFrame_UpdateWindowRegion_WithArgs_Hook}};
      return WindhawkUtils::HookSymbols(moduleStartDocked, hook, ARRAYSIZE(hook));
    }
    return true;
  }
  g_unloading = false;
  const int64_t hooksStart = NowMs();
  if (!Wh_ModInitTBIconSize()) {
    Wh_Log(L"Wh_ModInitTBIconSize failed");
    return FALSE;
  }
  if (!Wh_ModInitStartButtonPosition()) {
    Wh_Log(L"Wh_ModInitStartButtonPosition failed");
    return FALSE;
  }
  g_initHooksDoneMs = NowMs() - hooksStart;
  return TRUE;
}
void StopDetachUiTimer(winrt::Windows::System::DispatcherQueueTimer& timer,
                       winrt::event_token& token, PCWSTR name) {
  if (!timer) return;
  try {
    timer.Stop();
    if (token) timer.Tick(token);
    token = {};
    timer = nullptr;
    wchar_t line[128];
    swprintf_s(line, L"unload-clean: timer %s stopped and Tick detached", name);
    AppendTextTrace(line);
  } catch (winrt::hresult_error const& e) {
    token = {};
    timer = nullptr;
    wchar_t line[192];
    swprintf_s(line, L"unload-clean: timer %s detach hr=0x%08X no-throw continue", name,
               static_cast<unsigned>(e.code().value));
    AppendTextTrace(line);
  } catch (...) {
    token = {};
    timer = nullptr;
    wchar_t line[160];
    swprintf_s(line, L"unload-clean: timer %s detach exception no-throw continue", name);
    AppendTextTrace(line);
  }
}

// Runs on the taskbar's XAML thread. Every delegate below points into this DLL, so each publisher
// must drop it before the module can be unmapped.
void CleanupXamlBindingsOnUiThread() {
  g_followActive = false;
  StopDetachUiTimer(g_followTimer, g_followTimerTickToken, L"follow");
  StopDetachUiTimer(g_delayedDumpTimer, g_delayedDumpTickToken, L"delayedDump");
  StopDetachUiTimer(g_transitionDumpTimer, g_transitionDumpTickToken, L"transitionDump");
  StopRenderTicker();
  DetachLayoutProbe();
  UnbindTraySizeHandlers();
  UnbindTrayFrameCentered();
  for (auto& entry : g_taskbarStates) {
    ClearClusterChildClips(entry.second);
    RestoreTaskbarHitRegion(entry.second.hitRgnHwnd, &entry.second);
  }
  if (g_uiTaskbarHwnd && IsWindow(g_uiTaskbarHwnd)) {
    SetWindowRgn(g_uiTaskbarHwnd, nullptr, TRUE);
  }
  AppendTextTrace(L"unload-clean: taskbar window region cleared");
  try {
    CleanupDebounce();
  } catch (winrt::hresult_error const& e) {
    wchar_t line[208];
    swprintf_s(line, L"unload-clean: debounce cleanup hr=0x%08X no-throw continue",
               static_cast<unsigned>(e.code().value));
    AppendTextTrace(line);
  } catch (...) {
    AppendTextTrace(L"unload-clean: debounce cleanup exception no-throw continue");
  }
  try {
    coro::scheduler().stop();
  } catch (winrt::hresult_error const& e) {
    wchar_t line[208];
    swprintf_s(line, L"unload-clean: scheduler cleanup hr=0x%08X no-throw continue",
               static_cast<unsigned>(e.code().value));
    AppendTextTrace(line);
  } catch (...) {
    AppendTextTrace(L"unload-clean: scheduler cleanup exception no-throw continue");
  }
  AppendTextTrace(L"unload-clean: XAML bindings and timers complete");
}
void RestoreTrayHostTranslationXOnUiThread() {
  for (auto& entry : g_taskbarStates) {
    auto& state = entry.second;
    try {
      auto host = state.translatedTrayHost.get();
      if (!host) {
        AppendTextTrace(L"unload-clean: tray.host TranslationX restore outcome=skip reason=host-expired");
        continue;
      }
      if (!state.trayNativeCaptured || !state.trayNativeStable) {
        AppendTextTrace(L"unload-clean: tray.host TranslationX restore outcome=skip reason=native-not-confirmed");
        continue;
      }
      const auto current = host.Translation();
      if (std::abs(current.x - state.appliedTrayTranslationX) > 0.5f) {
        wchar_t line[256];
        swprintf_s(line,
                   L"unload-clean: tray.host TranslationX restore outcome=skip reason=not-self-applied "
                   L"current=%.2f applied=%.2f",
                   static_cast<double>(current.x), static_cast<double>(state.appliedTrayTranslationX));
        AppendTextTrace(line);
        continue;
      }
      auto restored = current;
      // Restore self-applied X and Y to the captured native host Translation; keep Z unchanged.
      restored.x = state.nativeTrayTranslationX;
      restored.y = state.nativeTrayTranslationY;
      host.Translation(restored);
      const auto verified = host.Translation();
      if (std::abs(verified.x - restored.x) <= 0.01f &&
          std::abs(verified.y - restored.y) <= 0.01f &&
          std::abs(verified.z - restored.z) <= 0.01f) {
        wchar_t line[300];
        swprintf_s(line,
                   L"unload-clean: tray.host TranslationX restore outcome=OK wrote=(%.2f,%.2f,%.2f) "
                   L"verified=(%.2f,%.2f,%.2f)",
                   static_cast<double>(restored.x), static_cast<double>(restored.y),
                   static_cast<double>(restored.z), static_cast<double>(verified.x),
                   static_cast<double>(verified.y), static_cast<double>(verified.z));
        AppendTextTrace(line);
      } else {
        wchar_t line[320];
        swprintf_s(line,
                   L"unload-clean: tray.host TranslationX restore outcome=FAIL reason=readback-mismatch "
                   L"expected=(%.2f,%.2f,%.2f) verified=(%.2f,%.2f,%.2f) no-throw continue",
                   static_cast<double>(restored.x), static_cast<double>(restored.y),
                   static_cast<double>(restored.z), static_cast<double>(verified.x),
                   static_cast<double>(verified.y), static_cast<double>(verified.z));
        AppendTextTrace(line);
      }
    } catch (winrt::hresult_error const& e) {
      wchar_t line[240];
      swprintf_s(line,
                 L"unload-clean: tray.host TranslationX restore outcome=FAIL hr=0x%08X no-throw continue",
                 static_cast<unsigned>(e.code().value));
      AppendTextTrace(line);
    } catch (...) {
      AppendTextTrace(L"unload-clean: tray.host TranslationX restore outcome=FAIL exception no-throw continue");
    }
  }
}
void ReleaseUiOwnedReferencesOnUiThread() {
  RestoreTrayHostTranslationXOnUiThread();
  g_probeRoot = {};
  g_probeStart = {};
  g_taskbarStates.clear();
  g_lastRoundedRect = nullptr;
  g_lastBackgroundShape = nullptr;
  g_lastXamlRootContent = {};
  g_uiDispatcherQueue = nullptr;
  g_uiTaskbarHwnd = nullptr;
  g_uiThreadId = 0;
  AppendTextTrace(L"unload-clean: UI-owned WinRT references released");
}

void SignalNonAppBarWorkersStop() {
  g_backgroundWorkersTerminal = true;
  SignalForceApplyWatcherStop();
  SignalStartupRetryStop();
  SignalResetFlagThreadStop();
  SignalFlyoutServicesStop();
  SignalTaskbarViewRetryStop();
}

void JoinNonAppBarWorkers() {
  JoinForceApplyWatcher();
  JoinStartupRetry();
  JoinResetFlagThread();
  JoinFlyoutServicesForUnload();
  JoinTaskbarViewRetryThread();
}

void SignalAllBackgroundWorkersStop() {
  SignalNonAppBarWorkersStop();
  SignalDockGapAppBarStop();
}

void JoinAllBackgroundWorkers() {
  JoinNonAppBarWorkers();
  JoinDockGapAppBar();
  AppendTextTrace(L"unload-clean: background workers stopped and joined");
}

void StopBackgroundWorkersForUnload() {
  SignalAllBackgroundWorkersStop();
  // Drain any ApplyStyle/hook already executing on the XAML thread before joining its producers,
  // so none can pass a stale start guard and respawn a worker after our join.
  if (!g_PartialMode && g_uiTaskbarHwnd && IsWindow(g_uiTaskbarHwnd)) {
    RunFromWindowThread(g_uiTaskbarHwnd, [](void*) {}, nullptr);
    AppendTextTrace(L"unload-clean: in-flight XAML work drained before joins");
  }
  JoinAllBackgroundWorkers();
}

void Wh_ModAfterInit() {
  g_afterInitStartMs = NowMs();
  if (g_PartialMode) {
    if constexpr (kEnableFlyoutAlignment) {
      // Only flyout host processes need the client pull worker; explorer is the server.
      StartFlyoutWorker();
    }
    LoadSettingsStartButtonPosition();
    g_lastRecordedStartMenuWidth = Wh_GetIntValue(L"lastRecordedStartMenuWidth", g_lastRecordedStartMenuWidth);
    if (Wh_GetIntSetting(L"MoveFlyoutControlCenter")) {
      SyncControlCenterWindowPosition(false);
    }
    if (Wh_GetIntSetting(L"MoveFlyoutNotificationCenter")) {
      SyncNotificationCenterWindowPosition(false);
    }
    return;
  }
  ResetGlobalVars();
  UpdateGlobalSettings();
  RefreshCachedFlyoutSettings();
  g_invalidateDimensions = true;
  g_forceApplyOnce = true;
  StartForceApplyWatcher();
  if constexpr (kEnableFlyoutAlignment) {
    StartDockEdgePipeServer();
  }
  const int64_t tTbStart = NowMs();
  Wh_ModAfterInitTBIconSize();
  g_afterInitTbIconMs = NowMs() - tTbStart;
  const int64_t tSbStart = NowMs();
  Wh_ModAfterInitStartButtonPosition();
  g_afterInitStartBtnMs = NowMs() - tSbStart;
  // Start DockGapAppBar after TBIconSize/StartButton init so ABM_NEW never contends
  // with ApplySettingsTBIconSize on Shell_TrayWnd.
  StartDockGapAppBar();
  {
    wchar_t line[192];
    swprintf_s(line, L"after-init-timing: tbicon=%lldms startbtn=%lldms total_after=%lldms",
               static_cast<long long>(g_afterInitTbIconMs.load()),
               static_cast<long long>(g_afterInitStartBtnMs.load()),
               static_cast<long long>(NowMs() - g_afterInitStartMs.load()));
    AppendTextTrace(line);
  }
  // Wh_ModAfterInit runs before the taskbar window exists when explorer was just
  // started, so the initial apply above can miss Shell_TrayWnd. Retry quickly until
  // an apply succeeds, using an event-driven stop handle for instant unload.
  if (g_applyStyleSuccessCount.load() == 0) {
    JoinStartupRetry();
    g_startupRetryStop = false;
    HANDLE stopEvent = CreateEventW(nullptr, TRUE, FALSE, nullptr);
    g_startupRetryStopEvent.store(stopEvent, std::memory_order_release);
    g_startupRetryThread = std::thread([stopEvent] {
      for (int attempt = 0; attempt < 60 && !g_startupRetryStop.load() && !g_unloading; ++attempt) {
        if (g_applyStyleSuccessCount.load() > 0) {
          return;
        }
        const DWORD delayMs = (attempt < 10) ? 25 : 100;
        if (stopEvent) {
          WaitForSingleObject(stopEvent, delayMs);
        } else {
          std::this_thread::sleep_for(std::chrono::milliseconds(delayMs));
        }
        if (g_startupRetryStop.load() || g_unloading) return;
        HWND hTaskbarWnd = FindCurrentProcessTaskbarWnd();
        if (!hTaskbarWnd) {
          continue;
        }
        ApplySettings(hTaskbarWnd);
      }
    });
  }
}
void Wh_ModBeforeUninit() {
  const int64_t tBegin = NowMs();
  AppendTextTrace(L"unload: begin");
  g_unloading = true;
  for (auto& entry : g_taskbarStates) entry.second.rigActive = false;
  // Stop non-AppBar workers first so they exit concurrently while UI cleanup runs,
  // keeping DockGapAppBar's ABM_REMOVE off Shell_TrayWnd until native height is restored.
  SignalNonAppBarWorkersStop();
  if (g_PartialMode) {
    AppendTextTrace(L"unload: partial mode");
    JoinFlyoutServicesForUnload();
    try {
      SyncControlCenterWindowPosition(true);
      SyncNotificationCenterWindowPosition(true);
    } catch (...) {
      AppendTextTrace(L"unload: partial restore pass threw");
    }
    try {
      CleanupDebounce();
      coro::scheduler().stop();
      AppendTextTrace(L"unload-clean: partial timers stopped");
    } catch (...) {
      AppendTextTrace(L"unload-clean: partial timer cleanup threw");
    }
    wchar_t timing[160];
    swprintf_s(timing, L"unload-timing: partial total=%lldms",
               static_cast<long long>(NowMs() - tBegin));
    AppendTextTrace(timing);
    AppendTextTrace(L"unload: partial mode done");
    return;
  }
  // Detach every XAML delegate synchronously on the XAML thread (uncontested).
  // RunFromWindowThread uses SendMessage, so this also drains in-flight UI work before joins.
  HWND uiWindow = g_uiTaskbarHwnd;
  bool cleanedOnUi = false;
  const int64_t tUiCleanStart = NowMs();
  if (uiWindow && IsWindow(uiWindow)) {
    cleanedOnUi = RunFromWindowThread(
        uiWindow, [](void*) { CleanupXamlBindingsOnUiThread(); }, nullptr);
  }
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
    AppendTextTrace(L"unload: restore pass threw");
  }
  const int64_t restoreMs = NowMs() - tRestoreStart;
  // Single UI barrier: replay captured undo entries in reverse order and release UI-owned refs.
  const int64_t tUndoStart = NowMs();
  RunUndoLogAndReleaseOnUiThread();
  const int64_t undoMs = NowMs() - tUndoStart;
  if (g_undoUiTimedOut.load()) {
    AppendTextTrace(L"unload-clean: final UI reference release skipped reason=undo-timeout-module-pinned");
  }
  const int64_t tAbmStart = NowMs();
  JoinDockGapAppBar();
  const int64_t abmJoinMs = NowMs() - tAbmStart;
  AppendTextTrace(L"unload-clean: background workers stopped and joined");
  {
    wchar_t timing[256];
    swprintf_s(timing,
               L"unload-timing: total=%lldms ui_clean=%lldms join_fast=%lldms restore=%lldms undo_rel=%lldms abm_join=%lldms",
               static_cast<long long>(NowMs() - tBegin),
               static_cast<long long>(uiCleanMs),
               static_cast<long long>(joinFastMs),
               static_cast<long long>(restoreMs),
               static_cast<long long>(undoMs),
               static_cast<long long>(abmJoinMs));
    AppendTextTrace(timing);
  }
  AppendTextTrace(L"unload: done");
}
void Wh_ModUninit() {
  const int64_t tBegin = NowMs();
  AppendTextTrace(L"uninit: begin");
  if (g_undoUiTimedOut.load()) {
    AppendTextTrace(L"uninit: timeout failure path leaves pinned module and logger intact; no XAML teardown");
    return;
  }
  if (!g_PartialMode) {
    Wh_ModUninitTBIconSize();
    Wh_ModUninitStartButtonPosition();
    ResetModRestoreState();
    ResetGlobalVars();
  } else {
    AppendTextTrace(L"uninit: partial mode");
  }
  // These are idempotent for explorer (already stopped on the XAML thread) and are the common
  // teardown for partial mode, which has no taskbar XAML undo but still owns these callbacks.
  try {
    CleanupDebounce();
  } catch (...) {
    AppendTextTrace(L"unload-clean: debounce cleanup threw in common teardown no-throw continue");
  }
  try {
    coro::scheduler().stop();
  } catch (...) {
    AppendTextTrace(L"unload-clean: scheduler cleanup threw in common teardown no-throw continue");
  }
  if (g_pipeServerHandle) {
    g_pipeServerHandle = nullptr;
  }
  if (g_flyoutSubclassedWnd) {
    try {
      RemoveWindowSubclass(g_flyoutSubclassedWnd, FlyoutEdgeSubclassProc, 1);
    } catch (...) {
      AppendTextTrace(L"unload-clean: flyout subclass removal threw no-throw continue");
    }
    g_flyoutSubclassedWnd = nullptr;
    AppendTextTrace(L"unload-clean: flyout subclass removed");
  }
  {
    wchar_t timing[160];
    swprintf_s(timing, L"uninit-timing: total=%lldms",
               static_cast<long long>(NowMs() - tBegin));
    AppendTextTrace(timing);
  }
  AppendTextTrace(L"unload-clean: common teardown reached logger shutdown");
  utils::log_shutdown();
  Wh_Log(L"... detached");
}
//------- end: mod-parts/win-dock-mod.cpp -------