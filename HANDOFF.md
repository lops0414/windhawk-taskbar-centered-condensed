# 交接文档：WinDock（任务栏当 dock）—— 待办：托盘命中与绘制一致

写给接手的新会话。**先读 `AGENTS.md`（R1–R19 铁律）、再读这份**，然后按第 8 节开工。

---

## 1. 起点状态

| 项 | 值 |
| --- | --- |
| 仓库 / 分支 | `D:\contribute\windhawk-taskbar-centered-condensed` / `win26200` |
| 起点提交 | tag `v1.4.251-dock.1` 之后的部署与文档提交（代码本体 = tag） |
| 已部署 | `local@taskbar-dock-like_1.4.251_230621.dll`（**839,680 字节**，tag 源码构建，`Disabled=0` 启用） |
| 参考模组 | `local@ilo`（用户装的那份、命中跟随的 fork）`Disabled=1`（关着避免冲突，对照时再临时开） |
| 设置 | 本机调好的 36 项，见 `tools/mod-settings-profile.txt`（height=60 / icon=30 / button=50 / padding=40 / widget 左置 …） |
| 当前表现 | 药丸居中、widget/全部应用/托盘/时钟都在药丸内，`settled-shape` 与 `model` 一致；**托盘命中与绘制已合一**（2026-12-12：绘制 882.5 = model target，hover/点击都落在画出来的图标上，细节见 `docs/todo.md` 同日记录） |

**注意**：`AGENTS.md` 里的 R20（dock 必须居中）在 reset 时被回退掉了。**「dock 必须居中」仍是硬要求**：
`dockLeft = (rootWidth - dockWidth) / 2`，药丸几何与 flyout 右边缘都必须用同一个值。

---

## 2. 目标（必须达成）

**命中与渲染一致**：鼠标落在药丸内**画出来的**托盘图标上，hover 必须点亮**那个**图标、点击必须打开对应浮层；点空隙无反应。

同时保持：药丸**居中**、**托盘在药丸内**（完美融入）、**两侧 padding 存在且对称**、反复切换
`WidgetLeftmost`（leftmost/default）**不出现错位/重叠/巨宽**、dock 滑动动效保留（R15）。

---

## 3. 根因（已实测，不要重新怀疑）

* 当前 shell（26200）托盘是 repeater 子项：
  `TaskbarFrameRepeater → TaskbarExtensionElement → ContentPresenter → SystemTray.SystemTrayFrame`；
* **托盘的指针命中只跟 XAML layout**，不跟 composition offset。实测托盘的 layout 在
  **1245.5..1490**（贴任务栏右缘），mod 把它画在 **~840..1085**（药丸内），差 **427 逻辑像素**：
  点绘制位置无反应、点 1245.5 附近才有反应；
* 但同一个 uia 命中在 2026-12-12 复测时**跟随了绘制**：真正的分界不是「layout vs offset」，而是
  「detached paint surface 只认 grid 自己的 RenderTransform」。位移只写 composition offset 时绘制在
  药丸内、命中在 layout；只写宿主 Translation 时命中在药丸内、绘制在 layout。两者都写才一致——
  具体拆分见 §4，读数见 `docs/todo.md` 2026-12-12 记录；
* 簇不漂移：簇走的是 **repeater 自己**的 composition offset（这条会移动输入）；
* 结构**跨重启不稳定**：有时 content 就是 `Taskbar.TaskbarFrame`、托盘在 repeater 里；有时 content 是父级、
  托盘直接挂 `RootGrid`（旧结构下 composition offset 会同时移动输入，命中天然一致）。
  已排查：不是更新（OS 26200.10248、shell 包全部 12-10 安装）、不是多屏（1 块屏）。

---

## 4. 已验证成功的参考实现：`reference/ilo.wh.cpp`

这是用户实测「tray 命中跟随」的 fork（`local@ilo`），**照着它做**。行号指参考文件内的位置：

| 位置 | 作用 |
| --- | --- |
| L21603-21629 | 找托盘：先 `FindChildByClassName(xamlRootContent, L"SystemTray.SystemTrayFrame")`，找不到再在 repeater 子项里找（`TrayContentTai`），记录 `trayHost`（承载托盘的 `ContentControl` 子项）与 `nestedTray` |
| L21861-21870 | 设 `trayFrame.HorizontalAlignment = Right`，按 `nestedTray` 选垂直对齐 |
| **L22064-22126** | **核心**：位移写在**托盘宿主的 XAML `Translation`**（`trayHost.Translation(value)`，输入会跟随），按 `newHost \|\| value.x != targetOffsetXTray` 决定是否写 |
| L22022 | `state.RestoreTrayTranslation()`：宿主变了先恢复旧值，避免累加 |
| L22070-22120 | 位移拆两段：宿主 `Translation` 承担 XAML 位移（= 输入位置），内层 `SystemTrayFrameGrid` 的 **RenderTransform** 只做视觉微调，且 `targetOffsetXTray -= state.trayRenderShift.X()` 保持总和一致 |
| L22000-22010 | 托盘 X 的基准用 `nestedTray ? taskbarLeftEdge : …`（任务栏内容左缘，不是屏幕中心） |

**照抄要点（2026-12-12 复测后修正）**

1. 这张 26200 shell 的托盘是 **detached paint surface**：它的绘制位置 =
   `layout + SystemTrayFrameGrid 的 RenderTransform`，**不含** repeater 的 composition offset，
   也**不含**宿主的 `Translation`；指针输入则 = `layout + repeaterOffset + 宿主Translation +
   renderTransform`。所以位移必须**拆两段**才对得上：
   - 宿主 `Translation.x = native − offsetTaskbar`（抵消 repeater 的 composition offset，只作用于输入）；
   - grid 的 `RenderTransform`（`TranslateTransform`）承担可见位移 `target − layoutLeft`，竖直 6px
     微调也放这里；grid 的 composition offset 恒为 0。
   只写宿主 `Translation` 时托盘会被画回 layout 位置（药丸外，实测过一次并已改掉）。
2. 两个值都写**绝对值**（`target`、`−offsetTaskbar`），不写增量，避免累加；
3. 宿主或模板变换变了先恢复再写；**卸载路径不碰这两个元素的 XAML**（实测从卸载路径写托盘 XAML
   会崩在 `Windows.UI.Xaml.dll`，0xc0000005），shell 重建它们时自然复位；
4. 按 `target` 与 `layoutLeft` 计算使位移与 model 一致，几何仍全部实测（R12）。

---

## 5. 已实测失败（不要重复走）

| 机制 | 失败形态 |
| --- | --- |
| `IUIElement::Arrange` 钩子改托盘子项 rect | shell 重排后丢掉应用按钮（8 个 `TaskListButton` 中 4 个停在 -10144） |
| 托盘子项 `Margin`（含「锁 Width 的纯平移」：`Width=244.5` + `Margin.Left=-323` 平移成立） | 同上，丢应用按钮 |
| `presenter.Content(nullptr)` + `rootGrid.Children().Append(trayFrame)` | 托盘能画进药丸，但 repeater 只实现一半条目 → 丢应用按钮 |
| 收窄 repeater 宽度 = 药丸内宽 | 簇被裁（`clusterWidth` 265→157、dock 缩到 653） |
| `TaskbarFrame::ChildItemBounds` 改托盘条目边界 | shell 用它做定位，改了崩布局 |
| `PostMessage` → `Shell_TrayWnd` / `DesktopWindowContentBridge` | 完全无效（XAML 不认消息注入） |
| `SendInput` 合成点击 | 能驱动托盘（浮层弹出），但拽走物理光标，hover 做不了 |
| WinRT 合成笔注入（`InputInjector`，坐标已按 `ClientToScreen`+`GetDpiForWindow` 换算） | `inject ok` 但不点亮 hover |
| 子类化 `InputSite`(0×0) / `ContentBridge` | 前者收不到消息，后者崩布局 |

---

## 6. 验收（缺一不算完成，且**必须用 MCP `uwpspy`**）

工具前缀 `mcp__uwpspy__`，是本机唯一能同时看到「layout / composition offset / 绘制 / 命中」的手段。
**禁止只靠截图或日志下结论。**

1. `mcp__uwpspy__list_targets` → `attach`（`process_name: explorer.exe`）；
2. `mcp__uwpspy__find`（`class: SystemTray.SystemTrayFrame` / `SystemTray.Stack` / `Taskbar.TaskbarExtensionElement`，
   带 `include_screen_rect`）→ 核对托盘的 **layout 与绘制位置是否一致**；
3. `mcp__uwpspy__hit_test_point`（**物理像素**，200% 缩放即逻辑×2）在**绘制位置** → 必须命中对应托盘元素；
   在空隙 → 必须落到 `Taskbar.TaskbarFrameAutomationPeer`；
4. `mcp__uwpspy__get_properties` 核对 `translation` / `render_transform` / `visual_offset`：位移应拆在
   **宿主 Translation（抵消 repeater 偏移）** 与 **`SystemTrayFrameGrid` 的 RenderTransform** 上，
   grid 的 composition offset 为 0；`screen_rect`（TransformToVisual）应与 `model` 的 tray target 一致。
5. `tools/record_screen.ps1` 录 ≥20s / 20fps，逐帧或抽样确认：
   - 每个托盘图标（箭头/中/网络/音量/电池/时钟）hover **亮自己**；
   - 点**绘制位置**打开对应浮层（箭头=隐藏图标、时钟=日历），点空隙无反应；
   - **众神归位**：widget、全部应用按钮、托盘、时钟全在药丸内；
   - **两侧 padding 存在且对称**（差 ≤2 逻辑像素）；
   - **反复切换** leftmost↔default 各 ≥3 次：无错位/重叠/巨宽（逐帧药丸宽度建议 < 950 逻辑像素）、
     应用按钮不消失；
6. `settled-shape` 与 `model` 的 `dockWidth`/`dockLeft` 误差 0（连续两次采样一致）；
7. 闸门：`python assemble-mod.py`（幂等）→ `python tools/check_compile.py --release`
   （`COMPILES AND LINKS CLEAN`）→ `python tools/check_hardcoded_geometry.py`（`NO HARDCODED GEOMETRY`）；
8. 卸载路径不许碰 XAML（历史上因此崩过 explorer/shellhost）。

---

## 7. 部署纪律（踩过的坑）

* 唯一通道：`rm -f "$TEMP/windock-setting.txt"` → `powershell -NoProfile -Command "Start-ScheduledTask -TaskName WindhawkDeploy"` →
  轮询 `LastTaskResult` 到 0。**带 setting 文件时脚本只写设置、提前返回、不装新 DLL**——要装新代码必须先删该文件；
* 部署后核对 `C:\ProgramData\Windhawk\Engine\Mods\64\<LibraryFileName>` 的**大小/时间戳** == `tmp/check-mod.dll`
  （release ≈ 839–848 KB）；
* **手工注册的 mod 没有 `Settings` 子键时，所有设置读 0**（`TaskbarHeight=0` 会把任务栏压塌，且重启不恢复）。
  `tools/deploy_windhawk.ps1` 现在按 `tools/mod-settings-profile.txt`（本机调好的 36 项）播种，
  再用 `mod-settings.yml` 默认值补齐未列出的；已存在的值不覆盖；
* 新装/修注册表优先走 **Windhawk GUI**（`Create a new mod` → 粘贴 `assembled-mod.cpp` → Compile Mod），
  不要手工写 HKLM 冒充安装；
* 改设置：写 `%TEMP%\windock-setting.txt`（`Name=Value`，可多行/`|` 分隔），每次只改一个设置，间隔 ≥2s。

---

## 8. 开工顺序

1. 读 `AGENTS.md`、本文件、`docs/todo.md`；`git log --oneline -5` 确认在 `v1.4.251-dock.1` 之后的文档提交；
2. 核对部署（第 7 节）+ 用 MCP 复测基线：托盘 layout vs 绘制差多少（应仍 ~427）；
3. 按第 4 节把「宿主 Translation」实现进 `mod-parts/win-dock-mod.cpp`（`ApplyStyle` 里托盘 offset 处；
   同时把 `systemTrayFrameGrid` 的 composition offset 归零）；
4. MCP 验证 layout == 绘制 → `hit_test_point` 验证命中 → 录屏做第 6 节全部验收；
5. 提交：fix / 产物 / 文档分开，英文祈使句。

---

## 9. 环境事实（省去重复排查）

* 屏幕：**1 块**，`\\.\DISPLAY1`，3072×1920 物理 / 1536×960 逻辑（200%），Intel Arc 驱动；
* OS：26200.10248 / 25H2；shell 包全部 12-10 安装（与"更新"无关）；
* 任务栏窗口：`Shell_TrayWnd` 0,1796 3072×124；XAML 入口 `Windows.UI.Composition.DesktopWindowContentBridge`；
  `Windows.UI.Input.InputSite.WindowClass` 是 **0×0**（收不到鼠标）；
* Windhawk：引擎 1.7.3、编译器 `D:\Apps\Windhawk\Compiler`；
* 装机模组：`local@taskbar-dock-like`（我们）、`local@ilo`（参考，Disabled=1）、`notifications-placement`、`windows-animations`。
