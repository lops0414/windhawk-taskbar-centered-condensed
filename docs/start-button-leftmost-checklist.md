# 清单：把「开始按钮贴最左」当独立小节排布（而不是恢复 pinning）

状态：**已做**（2026-12-11 17:4x 完成，见文末「结果」）
背景：`2dc6d67` 为了修「开始按钮消失」把依赖 mod b 的 pinning 停掉了
（`IUIElement_Arrange_Hook_StartButtonPosition` 一律 `original()`）。上游特性
「开始按钮钉在任务栏 x=0」因此失效。要恢复它，**不能**只是把 pinning 打开——
那样开始按钮会再次落到药丸外，而且会被当作簇的起点测量，把整个 dock 模型带偏。

正确做法：让布局模型把「被钉住的开始按钮」当成**独立小节**（和左侧 widget 同级），
自己给它一个 offset，并把它的宽度算进药丸。

---

## 0. 先决条件（缺一不要开工）

- [x] 加 mod 设置 `PinStartButtonLeft`（默认 0）；b 的全局 pinning 保持关闭。
- [ ] `tools/check_compile.py --release` 与 `tools/check_hardcoded_geometry.py` 能过。
- [ ] 有一份能回滚的 release DLL（`tools/deploy_windhawk.ps1` 会重建并覆盖，老 DLL 留在
      `%ProgramData%\Windhawk\Engine\Mods\64`，记下文件名即可回滚）。

## 1. 测量：识别「脱离簇」的开始按钮

- [x] 枚举 repeater 子项，按 x 排序取最左者作为开始按钮（托盘子树、widget 已先排除），
      记录其 `ActualOffset().x` 与 `ActualWidth()`。
- [x] 判定：开始按钮右边缘到第二个子项左边缘的空洞 > 半个按钮宽度 → detached。
      （`DockInputs.startButtonSection/startButtonWidth/startButtonDefaultStart`）
- [x] 簇宽度用 `CalculateValidChildrenWidth(..., excludeIfEquals=开始按钮)` 排除它；
      `clusterDefaultStart` 跳过它。
- [x] trace 行 `start-section: cluster=detached(0/1) childrenWidth=x offsets=width,secondLeft,gap`。

## 2. 布局模型：把开始按钮当第一个小节

- [x] `DockSection::StartButton`，顺序 `[Widget][StartButton][Taskbar][Tray]` /
      `[StartButton][Taskbar][Widget][Tray]`。
- [x] `dockWidth += startButtonWidth`；`clusterTargetLeft += startButtonWidth`（不启用小节时数值不变）。
- [x] 开始按钮 offset 用自己 visual 的 composition offset（和 widget 同构，parent=Taskbar），
      不碰 b 的 margin。
- [ ] 非 `WidgetLeftmost` 模式下 `trayGapWithWidget` 的算法保持不变（只多出开始按钮那一节）。

## 3. 依赖 mod b 的处理

- [x] b 的 pinning 保持关闭；由 dock 的 `StartButton` 小节摆放，两种模式同一条路径。
- [x] 切换时只改小节是否存在，两套机制不会同时移动同一个按钮。

## 4. 验收（必须全过）

- [x] `assemble-mod.py` → `COMPILES AND LINKS CLEAN` → `NO HARDCODED GEOMETRY` → 幂等。
- [x] 两种模式 `settled-shape` 与 `model` 误差 0（A 717.0 @ 409.5 / B 711.3 @ 412.4）。
- [x] 开始按钮可见、在药丸内、紧贴簇头（UIA 611.5..656.5 与 model 的簇起点 611.5 一致）。
- [x] 28 秒、来回切 6 次录屏：逐帧最大药丸 786 逻辑像素（<950）；`clusterDefaultStart` 全程
      657.5/635.5（没掉到 0，开始按钮没脱离）；0 次 `no trayFrame` bail。
- [x] 反向验证：`PinStartButtonLeft=0` 与 `=1` 的布局一致（簇头 611.5 不变，dock 差值 ≤1 px，
      来自无符号截断），只在 shell 把按钮钉走时才产生差异。
- [ ] **遗留**：右侧可见 padding 只有 ~11 逻辑像素（配置 40）。时钟是**托盘 frame 子树之外**
      的元素（frame/grid 实测都是 244.5，而日期文字画到 272 处），`DesiredSize`/子树走查都看不到；
      下一步要在 repeater/任务栏里按 `SystemTray.OmniButton` 定位时钟元素，把它的实际宽度并进
      托盘预留宽度。
