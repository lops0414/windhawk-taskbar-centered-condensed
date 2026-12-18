# 跨沙箱通信：explorer.exe ↔ AppContainer

任务栏在 `explorer.exe`（Medium IL）里，而**通知中心、控制中心、开始菜单**由
`ShellExperienceHost.exe`、`ShellHost.exe`、`StartMenuExperienceHost.exe` 托管，运行在
**AppContainer（Low IL）** 中。

本模组的布局数据（dock 的左右边缘、托盘边界）在 explorer 里算出来，但要让沙盒进程
按这个数据摆放它自己的窗口，就必须跨过沙箱边界。本文记录**哪些通道不通、为什么**，
以及最终采用的命名管道方案。

---

## 1. 为什么不能走注册表

注册表看起来是最自然的选择（键值、跨进程、持久），实际在 AppContainer 上有三层障碍：

### 1.1 AppContainer 的注册表访问是被过滤的

AppContainer 进程的 token 里带着：

- 用户 SID，但被标记为 **deny-only**（不能作为访问授予依据）；
- 一组 capability SID（如 `ALL APPLICATION PACKAGES` = `S-1-15-2-1`，
  受限变体 `ALL RESTRICTED APPLICATION PACKAGES` = `S-1-15-2-2`）；
- AppContainer SID（`S-1-15-2-<hash>`）。

它对注册表的访问**不是「读整个 HKCU」**，而是只允许访问白名单里的位置（`AppContainer`
注册表存储、部分 `HKCU\Software\Classes` 等）。我们自己建的 `HKCU\Software\WinDock` 不在
白名单里 —— 即使它的 DACL 给 Everyone 完全控制，读取仍然被拒。

而且 AppContainer 的注册表写入是**虚拟化**的：它写进自己的容器 hive，explorer 看不到。

### 1.2 我们建的键，DACL 天然不含 AppContainer 的 SID

explorer 用默认安全描述符建键时，DACL 里只有用户 SID（和 SYSTEM/Administrators）。
AppContainer 的 token 里用户 SID 是 deny-only，所以这道门从一开始就是关的。
理论上可以自己构造 DACL 加上 `AC` / `S-1-15-2-2` —— 但**注册表没有「低完整性标签」
这种对 AppContainer 生效的等价物**，而沙盒进程是 Low IL，面对 Medium IL 的键仍然会被
完整性检查挡住。命名管道有 `S:(ML;;NW;;;LW)` 这个明确的解法，注册表没有。

### 1.3 就算能读，Windhawk 的 `Wh_GetIntValue` 也读不到新值

这是本项目实测踩到的：`Wh_SetIntValue` / `Wh_GetIntValue` 背后是
`StorageManager::GetModWritableConfig(modName, "LocalStorage", ...)`，
**每个进程在加载时各自缓存一份**。explorer 写进去的新值，沙盒进程读到的还是它启动时的旧值 ——
这正是「flyout 锚点永远是 1192/1214 这种过期数字」的根源。

### 1.4 小结

| 通道 | 结论 |
| --- | --- |
| `%TEMP%` 下的文件 | ✗ AppContainer 的 `%TEMP%` 是虚拟化的，看不到 explorer 写的文件 |
| `HKCU\Software\...` 注册表键 | ✗ 白名单过滤 + 完整性检查 + 无低完整性标签等价物 |
| 命名共享内存（`Local\...` + DACL + 低完整性标签） | ✗ 普通进程能读，AppContainer 仍被拒（实测） |
| `Wh_SetIntValue` / `Wh_GetIntValue` | ✗ **每个进程各自缓存**，跨进程看到的是旧值 |
| **命名管道（本文方案）** | ✓ 实测可用 |

> 另一类坑与通道无关但同样隐蔽：识别 flyout 窗口时**类名必须配合形状判据**，
> 否则会把应用右键菜单当成通知中心挪走（详见 §3 第 6 条）。

---

## 2. 采用方案：命名管道，客户端**主动拉**

### 2.1 为什么方向必须是「拉」

最初的实现是**推**：explorer 用 `PostMessage` 把值发给 flyout 窗口。结果窗口仍然**跳变** ——
shell 先按默认位置（屏幕右侧）画了一帧，动画开始了，我们的消息才到，窗口再被挪走。

改成**拉**：沙盒进程在**自己的定位调用内部**（`SetWindowPos` 钩子里）同步查询管道，
第一次摆放就用正确值，动画终点就是目标位置，没有第二次移动。

### 2.2 服务端（explorer）

```cpp
// 运行时即 \\.\pipe\WinDockDockEdge
constexpr PCWSTR kDockEdgePipeName = L"\\\\.\\pipe\\WinDockDockEdge";

// 社区验证过的 SDDL：AC 与 S-1-15-2-2 都要放行，另加低完整性标签
constexpr PCWSTR kDockEdgePipeSddl =
    L"D:(A;;GA;;;SY)(A;;GA;;;BA)(A;;GA;;;OW)(A;;GRGW;;;AC)(A;;GRGW;;;S-1-15-2-2)"
    L"S:(ML;;NW;;;LW)";

SECURITY_ATTRIBUTES sa{};
sa.nLength = sizeof(sa);
PSECURITY_DESCRIPTOR sd = nullptr;
ConvertStringSecurityDescriptorToSecurityDescriptorW(kDockEdgePipeSddl, 1, &sd, nullptr);
sa.lpSecurityDescriptor = sd;

HANDLE pipe = CreateNamedPipeW(
    kDockEdgePipeName, PIPE_ACCESS_DUPLEX,
    PIPE_TYPE_MESSAGE | PIPE_READMODE_MESSAGE | PIPE_WAIT | PIPE_REJECT_REMOTE_CLIENTS,
    PIPE_UNLIMITED_INSTANCES, 64, 64, 0, &sa);
LocalFree(sd);
// 循环：ConnectNamedPipe → 读 1 字节请求 → 写 4 字节 int → DisconnectNamedPipe
```

- 需要链接 `advapi32`（`@compilerOptions` 里加 `-ladvapi32`）；
- 服务端在 `ApplyStyle` 里启动一次（幂等），跑在一个**普通工作线程**上 —— 它只发一个数字，
  从不碰 XAML，所以不受「必须 UI 线程」的约束。

### 2.3 客户端（沙盒进程）

```cpp
HANDLE pipe = CreateFileW(L"\\\\.\\pipe\\WinDockDockEdge", GENERIC_READ | GENERIC_WRITE,
                          0, nullptr, OPEN_EXISTING, 0, nullptr);
DWORD mode = PIPE_READMODE_MESSAGE;
SetNamedPipeHandleState(pipe, &mode, nullptr, nullptr);
char request = 0;
WriteFile(pipe, &request, 1, &written, nullptr);   // 请求
ReadFile(pipe, &edge, sizeof(edge), &read, nullptr); // 4 字节：dock 右边缘（逻辑像素）
CloseHandle(pipe);
```

调用点在**定位函数内部**，且只在「本进程没跑过 `ApplyStyle`」时触发
（判据：本进程的 `g_dockRightEdgeForFlyout <= 0`，说明自己是沙盒那一侧）。

### 2.4 协议：不止一个值，还能传「分类」

管道不是单向的数值通道。请求字节区分用途，双向都能用：

| 请求 | 载荷 | 响应 | 用途 |
| --- | --- | --- | --- |
| `0` | — | 4 字节 int | dock 右边缘 |
| `2` | — | 8 字节 HWND | 问「哪个窗口是通知中心」 |
| `3` | 8 字节 HWND + 4 字节 kind | 1 字节 ack | 沙盒上报「这个窗口是什么」 |

为什么需要后两条：**窗口标题只有宿主进程读得到**（`GetWindowText` 跨进程拿 CoreWindow 的标题
在沙盒里才可靠），而标题是最精准的 XAML 级特征。所以让拥有窗口的那一侧做判断、把结论发回来，
explorer 侧不再靠尺寸/位置启发式。

识别顺序（实测数据见 §3 第 6 条）：

1. **标题**（`通知中心` / `Notification Center` … 与 `快速设置` / `Quick settings` …）—— 命中即定；
2. 否则 **全工作区高度**（`SPI_GETWORKAREA` 的高度 95%）+ **列宽**（< 屏幕宽一半）；
3. 控制中心另有**专属窗口类** `ControlCenterWindow`（`ShellHost.exe`），天生不会和应用菜单混。

### 2.5 用 XAML 树特征识别窗口（最可靠的一层）

类名、标题、尺寸都各有失效场景。真正稳定的是**窗口内容的 XAML 树**——shell 给这些表面的根
元素起了名字，而 UI Automation 会把它们跨进程暴露出来。

实测（`tools/uia_tree_probe.ps1 -Hwnd <句柄>`）：

```
root: name='Windows Shell Experience 主机' class='Windows.UI.Core.CoreWindow' type='ControlType.Window'
Group    id='NotificationCenterGrid'  name='通知'      <- 通知中心的根网格
Text     id='NotificationsTextBlock'  name='通知'
Group    id='ClearAllButtonControl'   name='清除所有通知'
Button   id='ClearAllButton'          name='全部清除'
Group    id='CalendarCenterGrid'      name='日历'      <- 日历面板
```

**`AutomationId` 与语言无关**，所以它比标题表（要维护几十种语言）和尺寸（只对当前布局成立）
都稳。识别顺序因此是：

1. `AutomationId == "NotificationCenterGrid"`（主判据）；
2. 标题（`通知中心` / `Notification Center` …）；
3. 形状（全工作区高度 + 列宽）。

实现注意：

- `IUIAutomation` 用 `CoCreateInstance(CLSID_CUIAutomation, …)` 拿；
- 这个头文件里 **`FindFirst` 在 `IUIAutomationElement` 上**，不在 factory 上；
- `CLSID_CUIAutomation` 在头里只声明不定义，引 `initguid.h` 会重定义整个 TU 里所有 GUID，
  所以本地定义一份；
- 结果**必须按 HWND 缓存**——定位钩子每次调用都会问，跨进程 UIA 查询不能每次都做。

### 2.6 SDDL 逐项含义

| 字段 | 含义 |
| --- | --- |
| `(A;;GA;;;SY)` | SYSTEM 完全控制 |
| `(A;;GA;;;BA)` | BUILTIN\Administrators 完全控制 |
| `(A;;GA;;;OW)` | OWNER RIGHTS（属主）完全控制 |
| `(A;;GRGW;;;AC)` | ALL APPLICATION PACKAGES 读写（S-1-15-2-1） |
| `(A;;GRGW;;;S-1-15-2-2)` | ALL RESTRICTED APPLICATION PACKAGES 读写 —— **24H2+ 的 LPAC 变体必需** |
| `S:(ML;;NW;;;LW)` | 低完整性标签，无写上升；缺了它 Low IL 客户端打不开 Medium IL 对象 |

只放 `AC` 不够：受限 AppContainer 的 token 里是 `S-1-15-2-2`，两者都要显式列出。

---

## 3. 已知坑（都是实测踩出来的）

1. **管道名不能用 `\\?\` 前缀**
   `CreateNamedPipeW(L"\\\\?\\pipe\\x")` 直接失败，`GetLastError()` = **1234**。
   正确形式是 `\\.\pipe\x`，C++ 里写成 `L"\\\\.\\pipe\\x"`（源码四个反斜杠 = 运行时两个）。

2. **沙盒里写的诊断 trace 看不到**
   `%TEMP%` 被虚拟化，`AppendTextTrace` 在 AppContainer 里落进它自己的临时目录，
   桌面侧读同一个路径什么也没有。想在桌面侧观测沙盒内的决策，只能把值写回管道或窗口消息。

3. **一个窗口可能被两条路径摆放，公式必须一致**
   本项目踩过：`SetWindowPos` 钩子按「居中于托盘」算 `X`
   （`(right + left) / 2 * dpi − width / 2`），而同步函数按「右边缘对齐」算
   （`anchor * dpi − width`）。窗口被摆到两个位置，用户看到的就是**跳变**。
   现在两条路径共用 `ResolveDockRightEdge()` + 同一个右边缘公式。

4. **`SetWindowPos` 不是唯一的摆放 API**
   `MoveWindow` 也要钩，否则会漏掉第一次定位。

5. **`@include` 要覆盖所有宿主**
   `explorer.exe`、`StartMenuExperienceHost.exe`、`ShellHost.exe`、`ShellExperienceHost.exe`。
   24H2 起部分 flyout 已从 `ShellExperienceHost` 迁到 `ShellHost.exe`。

6. **窗口类名远不够精准，必须加形状判据**
   `Windows.UI.Core.CoreWindow` 是所有 XAML 表面的通用类：ShellExperienceHost 里每一个
   flyout / popup 都是它。只按「类名 + 宽度 > 50」匹配，会把**任务栏应用的右键 jump list**
   当成通知中心挪到 dock 右边缘 —— 表现为「右键菜单不跟随按钮」。
   实测的区分特征（1536x960 逻辑屏）：

   | 窗口 | 尺寸 | 判据 |
   | --- | --- | --- |
   | 通知中心 | 720x1796 物理（全高） | **高度 ≥ 屏幕高 × 3/4** |
   | 开始菜单 | 3072x1796 | 宽度超范围 |
   | 隐藏辅助 | 1x1 | 宽度不足 |
   | 应用 jump list | 短框（explorer 的 `Xaml_WindowedPopupClass`） | 高度不足 |

   所以判据是「**标题优先**，其次全工作区高度 + 列宽」，**高度才是关键那一条**
   （宽度要放宽，因为弹出时尺寸在动画）。

   实测的完整对照（1536x960 逻辑屏，物理像素）：

   | 窗口 | 进程 / 类 | 尺寸 | 标题 |
   | --- | --- | --- | --- |
   | 通知中心 | ShellExperienceHost / `Windows.UI.Core.CoreWindow` | 720x1796 | `通知中心` |
   | 控制中心 | ShellHost / **`ControlCenterWindow`** | 768x1796 | `快速设置` |
   | 应用 jump list | ShellExperienceHost / `Windows.UI.Core.CoreWindow` | **636x644** | `终端 跳转列表` |
   | 开始菜单 | StartMenuExperienceHost / `Windows.UI.Core.CoreWindow` | 3072x1796 | `开始` |

7. **跨进程调用绝不能在 XAML 线程上做（2026-12-11 的三轮回归）**
   一次 P0：应用右键菜单弹不出来、IME 输入法窗口弹不出来、通知中心也弹不出来。根因是把三件事
   放到了任务栏的 XAML 线程上：

   - `IUIAutomation::ElementFromHandle` + `FindFirst` —— 跨进程 UIA 查询；
   - 命名管道 `CreateFileW`/`ReadFile` —— 阻塞 I/O；
   - `EnumWindows` + 每个窗口一次 `OpenProcess`/`QueryFullProcessImageName`，而且**每 50 ms
     跑一次**（flyout 轮询）。

   这些一旦在 XAML 线程上跑，ShellExperienceHost 和 explorer 的消息循环就被占住，**所有**弹窗
   都起不来 —— 不只是我们关心的那一个。现在的分工：

   | 谁 | 做什么 |
   | --- | --- |
   | 工作线程（`FlyoutWorkerThread`） | 每 500 ms 从管道取一次 dock 右边缘，写进 `std::atomic` |
   | 拥有窗口的进程（ShellExperienceHost / ShellHost） | 在自己的 `SetWindowPos` 钩子里读原子值，按标题/形状本地判类，摆自己的窗口 |
   | XAML 线程 | 只读 `std::atomic`，不做任何跨进程调用 |

   硬闸：`QueryDockEdgeFromPipe` / `QueryReportedNotificationCenterHwnd` / `ReportFlyoutKind` /
   `FlyoutHasAutomationId` 里都有 `if (OnUiThread()) return <安全默认值>;`。

8. **窗口钩子禁止 per-call 开销（同一轮 P0 的另一半）**
   `SetWindowPos` / `DwmSetWindowAttribute` 在一个进程里会被每个窗口、每个弹窗、每个动画帧调用。
   原来的钩子里有三样东西不能放在那儿：

   - `Wh_GetIntSetting(...)` × 3 —— 改成原子缓存，在 `ApplyStyle` 里刷新；
   - `GetProcessExeName()`（`OpenProcess` + `QueryFullProcessImageName`）—— 先 `GetClassNameW`
     本地判类，只对 `Windows.UI.Core.CoreWindow` / `ControlCenterWindow` 查进程；
   - `Wh_Log` 每次调用一行 —— 那是 DbgView 里每秒几百行的来源，删掉。

9. **部署脚本必须重启宿主进程**
   `ShellExperienceHost` 不会随 explorer 重启，它会一直跑自己启动时加载的旧 DLL ——
   只重启 explorer 的部署会让 flyout 相关测试全部无效。

7. **锚点必须在同一个 apply 内发布**
   把「发布 dock 右边缘」放在「无变化门」之后，沙盒侧拿到的永远是**上一轮**的值，
   表现为恒定偏半个按钮（22 px）。

---

## 4. 验证方法

```powershell
# 服务端由 ApplyStyle 启动（幂等）：先触发一次 apply，再用 PowerShell 当客户端读 4 字节
$c = New-Object System.IO.Pipes.NamedPipeClientStream('.', 'WinDockDockEdge',
        [System.IO.Pipes.PipeDirection]::InOut)
$c.Connect(1500)
$c.Write([byte[]](0), 0, 1); $c.Flush()
$buf = New-Object byte[] 4
$c.Read($buf, 0, 4) | Out-Null
[BitConverter]::ToInt32($buf, 0)   # 应等于 dock 的右边缘（逻辑像素）
$c.Dispose()
```

运行期还可以看 `%TEMP%\windock-apply-trace.txt` 里的 `flyout:` 行：

```
flyout: cluster=<锚点> childrenWidth=<目标 x> offsets=<当前 left>,<dpi>,<宽> dock=<定位进程 PID>
```

判据：

- 锚点应等于当前 dock 右边缘（`dockLeft + dockWidth`）；
- `x = 锚点 × dpi − 宽`；
- **定位进程 PID 应是 flyout 自己的宿主进程**（ShellExperienceHost / ShellHost），不是 explorer。

---

## 5. 参考

- Windhawk 社区同款跨沙箱案例：Shell Flyout Positions 模组（命名管道 + 上述 SDDL）。
- 本项目实现：`mod-parts/win-dock-mod.cpp` 中的 `DockEdgePipeThread`、`StartDockEdgePipeServer`、
  `QueryDockEdgeFromPipe`、`ResolveDockRightEdge`。
- 部署与重启宿主：`tools/deploy_windhawk.ps1`。
