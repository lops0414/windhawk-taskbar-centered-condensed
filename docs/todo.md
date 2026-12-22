# todo.md — WinDock 项目状态

> 规范与铁律见 `AGENTS.md`（R1–R33、验收链 §4、recipe §5、陷阱 §6）。本文件只记**当前状态、待办、已冻结项、
> 已否决路线、关键基线、代码导航、术语、取舍、事故档案与里程碑**；逐轮调试过程不再保留，过程证据在 commit
> message 与 `tmp/`（gitignore）里。

项目：把上游 `taskbar-icon-size`、`taskbar-start-button-position` 与本仓 dock 代码拼成单文件 mod，
让 Windows 11 任务栏变成居中、可动画、命中与绘制一致的 macOS 风格 dock。

运行环境：单屏 1536×960 逻辑 / 3072×1920 物理 @200%、Windows 11 25H2（build 26200.10248）、
Windhawk 引擎 1.7.3。工作分支 `win26200`。

---

## 1. 当前状态

| 项 | 值 |
| --- | --- |
| HEAD | `a459268` — docs: halve AGENTS.md without dropping any rule |
| 在线构建 | `local@taskbar-dock-like_1.4.251_540677.dll`（914,432 B；含 R26 死区 + 段内合并） |
| 工作区 | 4 个文件**未提交**：`assembled-mod.cpp`、`a_taskbar-icon-size.wh.cpp`、`taskbar-states.cpp`、`win-dock-mod.cpp`（约 −3,170 / +725），#48 重构半成品 |
| 未跟踪 | `feedback_record/`、`reference/` |
| 验收状态 | **未通过**：540677 只过了 R21/R22/R24/R25 的旧口径；用户录屏 `bounce_heavy_issue.mp4` 的周期性抛动未消除，重构未过闸门 |

正在进行：**卡 #48** — 全量推翻旧药丸状态机（§2.1）。
排队：**卡 #49** — R27 垂直对齐实地验证（§2.2，等 #48 收口）。

---

## 2. 待办

### 2.1 卡 #48：消除整条 dock 的周期性抛动（进行中，dev = `dock-target`）

**用户实测**（`feedback_record/bounce_heavy_issue.mp4`，3064×120、30 fps、1421 帧、47.37 s；半尺度像素 1 px ≈ 1 dip）：
空闲与 hover 时整条药丸每 ~1.17 s 抛动一次——`|dpl| ≥30 dip` 的帧 25 个，最大 `dpl=+81`（f972, 32.40 s）、
`dpr=+78`；`pl` 摆幅 105 dip（285..390）、`w` 摆幅 49 dip（863..912）、方向反转 39 次。
触发条件：鼠标移到 **cluster 里的 app 图标**上时整条任务栏开始晃。

**用户裁定**：旧药丸模型（`pillFromX/pillToX/pillFromW/pillToW/pillStartMs/pillArms/absorb/重 arm`）
与 rig 状态共存是沼泽——**全量推翻，只留一套 rig、一个时钟、一个写入者**。

| 交付项 | 要求 |
| --- | --- |
| 删除清单 | legacy 药丸字段与路径、`ApplyStyle` 旧 keyframe、`absorb`、重 arm、`verifySettled` 回读重写、任何非 rig 的写入者 |
| 保留状态 | `rigActive` / `rigSegId` / 段 `from·to·start·dur` / 段内冻结的 `widgetWidth·clusterWidth·trayWidth·padding·gap` / 推导位置 |
| 机制 | 死区（<1 dip 不开新段）+ 段内只记 pending（**永不重启**）+ hover 冻结 model + 无段时解绑且零写入 |
| 四场景 | ① 空闲不动 ② 指针停在 cluster app 图标 ③ 指针移出 ④ 图标间移动；各 ≥3 次、每次 ≥10 s |
| 逐帧判据 | `pl / pill_right / pill_width / cluster_rel / pad_left / pad_right` 相邻帧 `|Δ| ≤0.5 dip` |
| 计数 | 孤立离群帧 = 0、反向帧 = 0、过短段 = 0、整块跳变 = 0、非运动项 >2 dip = 0、多帧反弹 = 0 |
| 不回归 | 开关程序各 ≥3 轮仍全 0；R21 `pad-eq`、R22 gap +10、R25 六相对量 0.00 dip |
| 证据 | 逐帧表（带 Δ）+ 帧条 + 同段 trace（`rig:` / `rig-arm:`）+ uwpspy 关键读数，三者可对同一时刻 |

**取证计划**（同一构建、同一驱动，四次运行）：

| 场景 | 驱动 | 量具 | 通过条件 |
| --- | --- | --- | --- |
| 空闲不动 | 指针移到屏幕另一角，停 10 s | 30 fps 录屏 + `rig-arm:` | 六项逐帧 Δ ≤0.5 dip，`seg` 不增长 |
| 停在 app 图标 | 指针移到 cluster 某个 app 图标，停 10 s | 同上 + `hold/skip` 计数 | 同上；`armed` 只在首次出现 |
| 指针移出 | 从图标移到任务栏外 | 同上 | 同上，且移出瞬间无新段 |
| 图标间移动 | 在相邻 app 图标间往返 10 s | 同上 | 同上，不出现高频往复 |

每个场景 ≥3 次；随后再跑开/关程序各 ≥3 轮验证 R21/R22/R25 不回归。

**当前阻塞**：worker 尚未交回删除清单与四场景计数，所以 §1 的「未通过」不能改。

**已发现的隐患**（leader 审查工作树时提出）：`ApplyStyle` 里药丸几何块落点取的是**段端点**
`rigToLeft / rigToWidth`，而该块每次 apply 都走——段进行中若有一次 apply 越过 `modelUnchanged && visualsHold`
这道门，就会把药丸瞬时写到终点、下一帧再写回插值位置（单帧前后跳）。修法二选一：`rigActive` 时不写
（写入只保留给 fill 首次创建），或改用 `EvalRig(state, NowMs())` 的当前值。

### 2.2 卡 #49：R27 三大组件垂直对齐（排队）

规则见 `AGENTS.md` R27。要验：widget / cluster / tray 的垂直中心与药丸垂直中心 `dW / dC / dT / dX` 全 ≤1 dip，
且覆盖五段时间轴。

| 段 | 采样方式 | 判据 |
| --- | --- | --- |
| 启动首帧 | 重载 mod / 重启 explorer 后立即录屏，用 trace 首个 `applied` 行对齐帧号 | ≤1 dip（不许先错位、等动画归位） |
| 启动 0–5 s | 每 0.5 s，≥10 点（覆盖 shell 重建托盘子树与 repeater） | 全部 ≤1 dip |
| 稳态 | 空闲 ≥10 s，30 fps 逐帧 + uwpspy 关键帧 | ≤1 dip 且垂直逐帧 Δ = 0 |
| 重排后 | 开关程序各 ≥3 轮、指针进出 cluster、1/2/3 窗、改 `TaskbarBackgroundHorizontalPadding` | 回到 ≤1 dip |
| 卸载后 | undo 日志 + 卸载后 uwpspy | `RenderTransform.Y` / `Translation.y` / `composition Offset.y` 还原 |

载体三者不同，禁止一个常量套三处：widget 面板 `Offset.y`、cluster repeater、托盘 host `Translation.y` + grid `RenderTransform.Y`。

**顺序约束**：#49 与 #48 同属 `mod-parts/win-dock-mod.cpp` 一条文件链，且本机只有一个实测通道
（鼠标 / 录屏 / 部署），必须等 #48 标 done 再派工。#48 本轮已顺路采集一组垂直 `screen_rect` 读数作为起点。

### 2.3 长期缺口

- `clock_right` 仍无逐帧量具（R24 被测清单里唯一靠人工看图的项目）；
- 卡 #24 / #36 / #45 遗留的「簇过渡首帧 ±8~9 dip」在 R25 之后由单一时钟统一，需在 #48 收口后按 R24 新口径复测确认；
- 用户侧 hover 抖动本地 10 s 未复现（只 1 次 apply），仍以用户复测为准；
- `HANDOFF.md` 的验收/部署章节仍是 R25 之前的写法，需在 #48 收口时与 `AGENTS.md` §4 对齐。

---

## 3. 已达标并冻结（不得回归）

| 项 | 口径 | 最后实测 | 依据 |
| --- | --- | --- | --- |
| R21 药丸宽度等式 | `pad-eq: sum == dockWidth == painted` | 833 / 881 / 929 dip 三种内容宽度全等，像素药丸宽差 0 dip（构建 867361） | R21 |
| R22 分区紧排 | `visual_screen_rect` 不相交、间隙为正 | widget→cluster **+10.0 dip**（406216，uwpspy `widget_right=591.5` / `cluster_left=601.5`） | R22 |
| 静止关系量 | `cluster_rel` / `widget_rel` 平台恒定 | `cluster_rel = 225.75`（7 个平台逐帧一致）、`widget_rel = 79.62 / 80.62` | R25 |
| R25 相对漂移 | 六相对量段内漂移 | **0.00 dip**（406216，`rig:` 按 `seg=` 分组，10 段 / 2,195 行） | R25 |
| R24 闪现判据 | 孤立离群 / 反向帧 / 过短段 | 全 **0**（30 fps × 3 轮 / 879 帧，406216） | R24 |
| 托盘垂直 | 托盘中心 − 药丸中心 | ≤0.75 dip（质心 61.0–61.5 px vs 药丸中心 61.5 px） | R27 前置 |
| 托盘命中 | 绘制位置 `hit_test_point` | 5/5 命中（箭头/网络/音量/电池/时钟），paint−input ≤1 dip | — |
| 可见 padding | 药丸外沿 → 可见墨迹 | **L 53.5 / R 59.5–60.5 dip**；其中 shell 盒内留白 widget 13.5、时钟到托盘右缘 19–20.5（按 R21 不补偿） | R21 |
| 两态 leftmost | `WidgetLeftmost` 0 / 1 | 药丸 728.0 / 733.5 dip 稳定，多次切换一致 | — |
| 动效本体 | 时长 / 曲线 | 250 ms + `cubic-bezier(0.16,1,0.30,1)`，未改 | R15 |
| 卸载 | undo log 倒序重放 | 恢复加载前的真实值（高度/图标/圆角/偏移/描边等），重放失败只记数不中断 | — |
| flyout | 命名管道 + 拥有窗口自摆位 | 通知中心/控制中心跟随 dock 右缘；XAML 线程零跨进程调用 | R16–R18 |

### 3.1 历史基线（R25 之前的构建，仅供对照，不作当前验收依据）

| 项 | 值 |
| --- | --- |
| 两态差（文字锚点口径） | 窄 `pl=799` / `text_cx=937.288` / rel 69.144；宽 `pl=752` / 892.081 / 70.041；差 **0.897 dip** |
| 两态 `widget_rel` | 104.98 / 105.48（0.50 dip）；后一版 95.72 / 95.72（0.00 dip） |
| `pad_right` | 660/660 帧恒 0.50 dip（变化 0.00） |
| in-pill | 547/547、550/550、100%（多版一致） |
| 托盘 vs app 质心 | −0.2 … −1.9 dip；时钟按 bbox 中心 −0.25 dip（按墨迹质心 +2.03 是笔画重量，不是位置） |
| paint−input | 托盘 0.4 dip、widget 1.65 dip |
| 命中 | 15/15（五图标 × y=1840/1860/1880） |
| gap | 2,201 行 min = max = median = 10.00 dip |
| 动画漂移（535 帧） | widget 0.35、箭头 0.26、网络 0.63、音量 0.34、电池 0.20、时钟 0.43 dip |
| leftmost | 0 → 728.0、1 → 733.5 dip；ink 内边距 11.0 / 11.5 dip |

### 3.2 功能清单（已实现的产品行为与验收口径）

| 功能 | 实现要点 | 验收口径 |
| --- | --- | --- |
| 居中药丸 | `dockWidth` 按 R21 等式，`dockLeft` 居中 | `pad-eq` 三项相等 + 像素药丸宽差 ≤1 dip |
| 滑动动效 | 250 ms + bezier，位置与宽度同 start 同曲线 | R15（动效仍在）+ R24（零闪现） |
| 宽度随窗口数变化 | 簇宽度实测 + 死区/定宽门 | 1 / 2 / 3 窗 `pad-eq` 全成立 |
| widget 两种模式 | `WidgetLeftmost` 切换；换边跳槽 + 180 ms 淡入 | 两态 `widget_rel` 差 ≤1 dip |
| 开始按钮独立小节 | `PinStartButtonLeft`；识别「开始按钮右缘到第二子项的洞 > 半个按钮宽」 | 开始按钮始终在药丸内，`cluster_rel` 恒定 |
| 托盘跟随 dock | host `Translation.x` + grid `RenderTransform` | gap +10 dip、命中 5/5 |
| 托盘垂直居中 | paint inset 写 grid `RenderTransform.Y`，host `Translation.y` 反配重 | R27：托盘中心 − 药丸中心 ≤1 dip |
| 托盘命中 | 输入与涂装落同一个 model target | 绘制位置 `hit_test_point` 全中 |
| hover 不抖 | 死区 + 段内合并 + 无段解绑 | R26 四场景全 0 |
| 开关程序收敛 | 节流改延迟重试，apply 不丢 | 开关各 ≥3 轮，最终 apply 一定落地 |
| flyout 跟随 | 命名管道分发 dock 右缘，拥有窗口的进程自摆位 | 通知中心 / 控制中心右缘与 dock 对齐 |
| 图标尺寸 / 分隔线 / 圆角描边 | 依赖 mod + 设置项 | 截图 + 用户目视 |
| 满宽背景模式 | `pillWidth = rootWidth`，不做居中 | 截图 |
| 卸载还原 | undo log 记录原值 + 倒序重放 | 卸载后 uwpspy 读数与目视 |
| 启动加速 | 并行预加载三条 `LoadLibraryExW` | 启动日志 `Preloaded x/3 modules in N ms` |

---

## 4. 已否决路线（不要再试）

| 路线 | 为何不可用 | 证据 |
| --- | --- | --- |
| 背景 offset 改 tick 直写 | clip 每次 apply 新建，读到旧对象的 `Offset = 0`，药丸整条横穿屏幕 | 875008「飞过去飞过来」，回滚 `8ca7172` |
| `TryGetAnimationController().Progress()` 当相位源 | 本机这条 offset 动画上**恒为 0** | 44 行 `bg-progress: p=0.000 active=1` |
| XAML `Translation` + 15 ms tween 驱动 widget | 落在 11.27 dip 平台；当年量尺掩膜命中的是药丸丙烯色、不是云朵 | r6/r8 同值；掩膜复查：r6 只命中 2 列 |
| 三路锁步（cluster + pill + widget 同参 keyframe） | `Visual.Offset` 被 XAML 每 pass 重设，动画不粘；direct fast-follow 绕过锁步分支 | 关侧过冲 +32.5 dip，比 r20 的 +20.6 更差 |
| per-child 接管簇子项 offset | 清零 → 整簇塌陷（图标全压在开始按钮下）；按 model 钉 → 静止 `cluster_rel` 偏到 201.68 | rev58a / rev58b 截图 |
| 按 Δ 线性补偿簇 | 开/关响应方向相反（k=0.32 开侧 −6.1、关侧 −26.0；k=0.46 开侧 +5.5），不是可标定的常量 | rev60 四点标定表 |
| RootGrid 承载 + `p0 = TransformToVisual` 测量式 | p0 是上一帧 paint，动画中每次 apply 再加一次 Δ → 累积漂移 | 静止态跑到 201.78 / 248.52 |
| 累积式 `R_now + Δ` | 会漂 | 构建 159018：静止 `cluster_rel = 262.25` |
| paint-base 反推（rev14） | `TransformToVisual − R` 就是 `LayoutLeftInRoot`，root 空间没有额外祖先项；`relRest` 算成 238.5 | 已回退 `e760a2d` |
| 用墨迹内缩改 `dockWidth` / 落点 | 破坏 R21 等式，宽度与视觉互相掩盖 | R21 明令禁止 |
| 读 shell layout 当基准 / 吸收 layout 步进 / 重 arm | 本质是追动画（用户判定「不是龟兔赛跑」） | R25 明令禁止 |
| 用 `rig:` 里拼的诊断字段算不变量 | `widgetGuardWidth` / `LayoutLeftInRoot(grid)` 在元素重建或字段未写时是脏值 | `gap2` 曾读出 10959.31 |
| 合成鼠标点击做交互验收 | 本环境不可靠（时钟按钮实测 2225..2362，点击却落在 2900）；Win+N 按两次是「开→关」 | 需用户确认，不得据此下结论 |
| 改药丸高度 / 图标尺寸 / 设置项来「凑」对齐 | 都是产品行为，改它们等于换产品 | R15 / R27 |

---

## 5. 关键基线

### 5.1 布局箱体（本机，`WidgetLeftmost` 开）

```
dockWidth  = padding*2 + widgetWidth + clusterWidth + trayWidth        // R21 硬等式
padding    = 40        （TaskbarBackgroundHorizontalPadding）
widgetWidth= 152       （Taskbar.TaskListButtonPanel.ActualWidth；外层 AugmentedEntryPointButton 是 216，
                        多出的 64 = 面板 Margin 6,0,58,0 的右边距，不计入内容宽度）
trayWidth  = 264       （= trayContentWidth + trayGapWithWidget，实测）
clusterWidth = repeater 子项跨度：337（1 窗）/ 385（2 窗）/ 433（3 窗）
⇒ dockWidth = 833 / 881 / 929，dockLeft = (1536 − dockWidth) / 2
```

- `widget.defaultStart` = 面板 `ActualOffset().x` = **6**；**不要**再加 host 的 `Margin`（44），否则左偏 44 px；
- `kWidgetOverlapCorrection = -6`：shell 让小组件与托盘重叠的 6 px，具名保留，不写裸 `-6`；
- shell 会给 widget **宿主**写 composition offset（实测 44 dip），写面板 target 时必须减掉，否则卡片右移、与 cluster 重叠；
- `WidgetLeftmost` 开着时 `trayGapWithWidget` 只等于 `TrayTaskGap`，且 `dockWidth` 要加上「领先的小组件 + 其间隙」，否则托盘从 dock 右边戳出去；
- 簇的默认起点用第一个非小组件子项的 `ActualOffset().x`（shell 不总居中，用 `root/2 − cluster/2` 会差 22 px）；
- 簇宽度取子项**跨度** `max(right) − min(left)`（不是逐项 `ActualWidth` 相加）；shell 插入/移除按钮期间跨度会算进临时空隙，
  由 1 dip 死区与 `kDockSizeHoldDip` 定宽吸收，不能让它变成药丸宽度的中间值。

### 5.2 曲线与时间

- 动效：250 ms，`cubic-bezier(0.16,1,0.30,1)`（与 `reference/ilo.wh.cpp` 一致），药丸位置与宽度**同 start 同曲线**；
- 30 fps 下一帧 33 ms，该曲线首帧就走 55–60%（24 dip 行程 ⇒ 7–19 dip/帧），所以「≤2 dip/帧」只适用于静止态与非运动项；
- 居中布局下药丸左缘 = `(rootWidth − pillWidth) / 2`，与宽度动画天然同步，不需要额外对齐；
- 任何一段动画不得短于 150 ms（否则判闪现，R24）。

### 5.3 地形图（谁承载什么）

| 组件 | 水平载体 | 垂直载体 |
| --- | --- | --- |
| 药丸（dock 背景） | clip 几何 + shape visual 的 `Offset` / `Size` | 同左（高度按设置） |
| widget | 面板 visual `Offset.x`（减宿主 offset） | 面板 `Offset.y` |
| cluster（含开始按钮） | RootGrid visual `Offset.x`（shell 自身逐子项 offset 动画负责细节） | repeater |
| 托盘 | host `Translation.x` + grid `RenderTransform`（可见位移）；grid offset 恒 0 | host `Translation.y` + grid `RenderTransform.Y` |

### 5.4 量与口径备忘

- 药丸宽度取**最宽的那几行**（竖直中线）；固定行带会落在圆角区，少读 2–4 dip；
- `painted`（几何回读）在过渡中读到的是动画当前值（`settled=0`），稳态才是目标值；
- `rig:` 只允许打印**段内冻结的 model 量与派生值**，不得读元素属性；统计必须按 `seg=` 分组，且只取当次运行的行
  （trace 累积，跨构建 `seg` id 会撞）；
- `TransformToVisual` 混入祖先 composition offset（同一次 apply 里能给 −28.38 而实际 411.5），不得当 paint 或 layout 代理；
- UIA 矩形是输入几何、不是涂装；垂直/渲染结论用 `screen_rect` / `visual_screen_rect`，墨迹质心只作诊断；
- 托盘 paint = `layout + grid.RenderTransform`（不含 repeater offset）；输入 = `layout + repeaterOffset + host Translation + renderTransform`。
  要两者同时落在 model target，只能：host `Translation.x = native − offsetTaskbar`、grid `RenderTransform` 承担可见位移、grid offset 恒 0；
- 桌面坐标：物理像素 ÷2 = dip；截图必须 `SetProcessDPIAware()`（R14），否则坐标整体差一倍。

### 5.5 部署与构建

- 部署唯一通道：删 `$env:TEMP\windock-setting.txt` → `Start-ScheduledTask WindhawkDeploy` → 轮询 `LastTaskResult=0`
  → 核对已装 DLL 大小 == `tmp/check-mod.dll`；
- 手工注册的 mod 若没有 `Settings` 子键，所有设置读 0（`TaskbarHeight=0` 会把任务栏压塌且重启不恢复）；
- 构建**不可逐字节复现**（同源三次 hash 不同、字节数相同），所以「部署 hash == tmp/check-mod.dll」只能按源码一致性判断；
- 参考产物只存在于提交 `9589213`，取用一律 `python tools/restore_reference.py 9589213 <file> [--out tmp/x.cpp]`（R3）。

### 5.6 设置项（实际在用的值；键名以 `mod-parts/mod-settings.yml` 为准）

| 设置 | 当前值 | 说明 |
| --- | --- | --- |
| `TaskbarBackgroundHorizontalPadding` | 40 | R21 的 `padding`，不是它的变体 |
| `TaskbarHeight` / 圆角 / 描边 | 按用户设置 | 药丸几何；**产品行为**，禁止为对齐改动（R15/R27） |
| 任务栏背景 Tint / Luminosity / Opacity | 用户设置 | 自绘背景画刷；用户曾调成纯色以便像素测量，测量脚本不再假设接口 |
| `userDefinedFullWidthTaskbarBackground` | 通常关 | 满宽模式：药丸宽度 = `rootWidth`，rig 的 `pillWidth` 直接取屏宽 |
| `WidgetLeftmost` | 1（验收两态用 0/1） | 决定 widget 是否在簇左侧；两态都必须测 |
| `PinStartButtonLeft` | 0 | 把开始按钮当独立小节排布（即使 shell 把它 pin 到 x=0 也放回簇头） |
| `TrayTaskGap` | 10 | cluster→tray 的目标间隙；R22 稳态 gap +10 即它 |
| 托盘区域分隔线 / 图标尺寸系列 | 用户设置 | 只影响外观，不参与 dock 几何 |

### 5.7 已知构建与回退点

| 构建（`local@taskbar-dock-like_1.4.251_*`） | 字节 | 状态 | 备注 |
| --- | --- | --- | --- |
| `540677` | 914,432 | **当前在线** | R26 死区 + 段内合并；本地 10 s hover 未复现抖动（1 次 apply） |
| `406216` | — | 历史验收点 | R24 三判据全 0、R21/R22 未回归、R25 六相对量 0.00 dip |
| `867361` | 899,072 | 历史 | R21 首次落地（`pad-eq` 833/881/929 全等） |
| `430964` | — | 历史 | R22 重叠修复（gap +10.0）、RootGrid 受控实验 |
| `987062` | 896,512 | 历史 | R25 之前最后一个「tray 垂直 + padding」冻结版，不含 `rig` |
| `159695` | 849,920 | 历史 | 托盘「绘制 = 命中」合一版 |
| `742402` | — | 历史 | rev7 簇载体基线（多次回退落点） |

回退办法：把上表构建名写进 `windock-use-dll.txt` 交给部署脚本，或重装同名 DLL；构建不可逐字节复现，
「与 `tmp/check-mod.dll` 一致」只按源码一致性判断。

---

## 6. 工具与实测纪律

### 6.1 生成与闸门（详见 `AGENTS.md` §4 / §5）

| 工具 | 用途 |
| --- | --- |
| `assemble-mod.py` | 装配产物；两次运行必须幂等 |
| `tools/check_compile.py [--release]` | Windhawk 自带 clang 的语法 + 真链接闸门 → `COMPILES AND LINKS CLEAN` |
| `tools/check_ast.py` | token 级语义验收（参考须显式给出） |
| `tools/check_hardcoded_geometry.py` | R12 门禁 → `NO HARDCODED GEOMETRY` |
| `tools/make_patch.py --write` | 依赖 mod 的差异落成 patch（唯一真源） |
| `tools/clean_dotlogs.py` / `align_parts.py` / `patch_to_regex.py` | 参考清理 / 重对齐拼接段 / patch → 查找替换步骤 |
| `tools/xaml_tree.py` | 解析 mod 自 dump 的 XAML 树（找 `widgetDefaultStart` 候选组合） |
| `tools/check_symbols.py` / `list_expected_symbols.py` | PDB publics 核对符号（诊断，不是等价物） |

### 6.2 trace 与量具

- trace 开关：`%TEMP%\windock-layout-trace` marker 存在时每 apply 落一行（第一次只置标志，需 ≥2 次 apply 才有数据）；
- 关键 trace 行：`pad-eq:`（R21）、`overlap:`（R22）、`rig:` / `rig-arm:`（R25/R26）、`v-align:`（R27）、`trayY:`（托盘垂直）、`layout:`（箱体核对）、`inset:` / `geometry:` / `root-target:` / `pillAnim:`（诊断）；
- 临时量具在 `tmp/`：`rel-gate.py`（logo 口径逐帧）、`pad_pixels.py`（药丸宽度与 padding）、`centroid.py`（墨迹质心）、
  `frame-text.py`（文字锚点）、`bh-flashes.py`（抛动帧统计）、`record_cursor.py`（叠系统真实光标录帧）；
- 正式工具：`tools/screenshot.ps1`（DPI 感知）、`tools/record_screen.ps1`（可全屏 / 降采样 / 静默）、`tools/check_widget_rel.py`。

### 6.3 驱动纪律（永久）

`tmp/drive-phase.ps1`：只关自己 `-PassThru` 拿到的 PID、开窗前断言 `cmd=0`（`-IgnorePids` 可排除无关进程）、
单轮 >3 窗或 >5 轮直接 throw、关闭失败即中止并打印 PID、窗口一律最小化、每次间隔 1.2 s、`-DryRun` 只打印计划。

坑：
- `-Windows 1,2,3` 会被 PowerShell 当整数 `123`（曾一次弹 123 个窗口）；
- `wscript tools\run_silent.vbs "cmd /c …"` 的包装器自己就是 cmd 进程，会被 preflight 判成外来窗口——别套 `cmd /c`；
- 录屏前药丸左缘必须等于平台值（驱动计数 `before=0 / during=1 / after=0 / final=0`），否则丢段重录。

### 6.4 调试开关（`%TEMP%` 下的 marker 文件）

| 文件 | 作用 |
| --- | --- |
| `windock-setting.txt` | 部署前删除，强制重新读设置 |
| `windock-layout-trace` | 打开 trace；存在时每 apply 落一行 |
| `windock-dump-tree` | 一次性 XAML dump（消费后自动删除，不污染常态） |
| `windock-no-flyout-move` | 完全不移动 flyout，用于因果对照（无需改设置或重新部署） |
| `windock-use-dll.txt` | 部署脚本钉住某个已装构建，便于回退对比 |

### 6.5 交付报告模板（leader 验收用，缺项即退回）

1. 改动文件清单（源码 / 产物 / patch / 工具分开）与提交哈希（fix / build / docs 分开）；
2. **删除清单**：删了哪些字段、函数、代码路径，各一句为什么；
3. **保留状态**：状态字段与唯一写入者是谁、在哪个回调里；
4. 闸门原始输出：`assemble-mod.py` 幂等、`check_compile --release`、`check_hardcoded_geometry`；
5. 逐帧计数：每个场景一张表，给「`>2 dip` 帧数 / 孤立离群帧数 / 反向帧数 / 过短段数」；
6. 三重证据的对应关系（录屏起始墙钟 ↔ trace 行号 ↔ uwpspy 读数时刻）；
7. 未验证项与已知残留（明确写「未测」而不是省略）；
8. 回退办法：钉回哪个构建名 / 哪个提交。

---

## 7. 代码导航（`mod-parts/win-dock-mod.cpp`）

| 区域 | 关键符号 | 职责 |
| --- | --- | --- |
| 布局模型 | `DockInputs` / `DockSectionLayout` / `DockLayout` / `ComputeDockLayout()` | **纯函数**：实测宽度 → `dockWidth` / `dockLeft` / 三个分区落点（R21/R22） |
| 唯一入口 | `ApplyStyle(xamlRootContent, monitorName, …)` | 读设置、测宽度、算偏移、arm rig；对 shell 的写入都从这里开始 |
| 唯一时钟 | `EvalRig()` / `EaseDockSlide()` / `DriveRigFrame()` | 段内每帧求值并**绝对写**三类载体（R25） |
| 驱动 | `EnsureRenderTicker()` / `StopRenderTicker()` / `OnRenderingTick()` | `CompositionTarget::Rendering` 挂钩与解绑（静止零开销） |
| 托盘双载体 | `ApplyTrayHostTranslation()` / `ApplyTrayRenderShift()` / `TrayRenderShiftX/Y()` | 输入跟 host `Translation`、涂装跟 grid `RenderTransform` |
| 卸载还原 | `RecordUndo()` / `RecordVisualOffsetOnce()` / `RunUndoLog()` | 写前记原值，卸载倒序重放 |
| 外观 | `EnsureTrayFrameCentered()` / `ChangeControlCenterIconSize()` / `ProcessStackPanelChildren()` / `SetDividerForElement()` | 托盘居中与图标尺寸、分隔线 |
| flyout | `DockEdgePipeThread` / `PublishDockRightEdge` / `ReadPublishedDockRightEdge` / `FindNotificationCenterWindow()` / `SyncNotificationCenterWindowPosition()` / `SetWindowPos_Hook` | 命名管道分发 dock 右缘；拥有窗口的进程自摆位（R16–R18） |
| 协程 | `coro::scheduler()` / `applyLoop()` / `flyoutWatch()` | 重排触发的 debounce 与 flyout 轮询（不进 XAML 线程） |
| XAML 探测 | `DumpXamlTreeIfRequested()` / `TraceTraySubtree()` | 无头 dump 与子树跟踪（AGENTS.md §9） |
| 状态 | `mod-parts/taskbar-states.cpp` 的 `TaskbarState` | **唯一状态容器**：rig 段参数 + 载体弱引用 + 缓存 |
| 钩子 | `mod-parts/hooks/*.cpp` | 注入进依赖 mod 的钩子（arrange / 图标尺寸 / 开始按钮） |

---

## 8. 术语与代号

| 记号 | 含义 |
| --- | --- |
| `pl` / `pr` / `pw` | 药丸绘制左缘 / 右缘 / 宽度（dip） |
| `pill_right` / `pill_width` | 同 `pr` / `pw`，R24 口径名 |
| `cluster_rel` | 开始按钮内 Windows logo 四格质心 x − 药丸左缘；静止值 225.75 |
| `widget_rel` | widget 墨迹质心 x − 药丸左缘；静止值 79.62 / 80.62 |
| `pad_left` / `pad_right` | 药丸左/右外沿 → 相邻分区可见墨迹的间距 |
| `gap1` / `gap2` | widget→cluster / cluster→tray 的绘制间隙；后者稳态 +10.0 |
| `seg` / `rig` | 一次时长 250 ms 的时钟段 / 该时钟本身（R25） |
| 两态 | `WidgetLeftmost` 的窄态（药丸 737）与宽态（药丸 833），验收必须两态都测 |
| 干净驱动 | 驱动计数 `before=0 / during=1 / after=0 / final=0` 且基线 `pl` 等于平台的运行 |
| 纯色背景测量 | 把任务栏背景调成纯色后再取像素，避免半透明 / 丙烯色干扰（用户已同意该做法） |

---

## 9. 产品取舍（已由用户拍定）

| 取舍 | 结论 | 理由 |
| --- | --- | --- |
| 动效时长 / 曲线 | 250 ms + `cubic-bezier(0.16,1,0.30,1)`，**为对齐也不许改** | 动效是产品卖点，不是补偿手段（R15） |
| 药丸外沿到可见墨迹的差 | 接受 L 53.5 / R 59.5–60.5 dip | 是 shell 自身的盒内留白，用改宽度掩盖会破坏 R21 |
| gap 口径 | 以 dock 自己的几何为准（`cluster_left − widget_right`） | 以 shell 动画中的绘制右缘为准时，与「不出现 1 帧跳变」「不砍动效」在物理上互斥 |
| 簇的可见位移 | 由 shell 逐子项 offset 动画承担，我们只动 RootGrid 载体 | 实测接管子项的三种做法都会塌陷或冻死 |
| hover 期间的 model | 冻结（进入/离开各采一次） | R26：hover 不得触发新段 |
| 静止期开销 | `Rendering` 回调解绑、零写入 | R17：静止期不该有任何每帧读写 |
| 视觉误差的口径 | 「量测伪影」不能用来解释跳帧，先修到 0 再谈解释 | R24 |

---

## 10. 事故档案（P0 / 用户可见故障）

| 事故 | 根因 | 纪律化结果 |
| --- | --- | --- |
| 通知中心 / 右键菜单 / IME 全弹不出来 | `SetWindowPos` 钩子在托盘边缘读成 −1 时退化成居中，把窗口夹到 x=0；并会挪 DWM cloak（已创建未显示）窗口打断 shell 显示流程 | 无可信几何就不动窗口；cloak 一律不碰；跨进程调用不上 XAML 线程（R16），钩子本地快筛（R17） |
| 任务栏被压塌且重启不恢复 | 手工注册 mod 缺 `Settings` 子键，`TaskbarHeight` 读 0 | 只走 `WindhawkDeploy`；不手工注册 |
| 卸载时 explorer 崩在 `Windows.UI.Xaml.dll`（0xc0000005） | 从卸载路径写托盘 XAML，此时 shell 可能已销毁 tray frame | 卸载不动 host `Translation` / grid `RenderTransform`；靠 undo log 在 XAML 线程还原 |
| dock 整条「飞过去飞过来」 | 背景 offset 改 tick 直写，clip 每 apply 新建、读到 0 起点 | 见 §4；背景 offset 的当前值不可回读 |
| widget 掉到药丸外 | `Progress()` 恒 0 ⇒ widget 停在 `from` | 见 §4；相位源必须有实测自证 |
| 应用图标互相重叠 | 部署的构建与源码不一致（旧 worker 的产物） | 部署前核对源码 / 产物一致；截图确认图标等距 |
| 开始按钮掉出药丸 | 依赖 mod b 把开始按钮 pin 到 x=0 | patch 里取消 pinning，dock 自己移动整个簇 |
| 关程序后簇回弹 24 dip | 模型 `offsetTaskbar` 在 shell 布局动画中途被采样（−46 → −70 → −46） | 段内冻结目标（现由 R25 单一时钟统一） |
| 托盘命中与绘制差 46 dip | 只改 composition offset，命中的 layout 矩形不动 | 输入走 host `Translation`、涂装走 grid `RenderTransform`（§5.4） |
| 药丸宽度被算窄 / 托盘出界 | `dockWidth` 未为领先 widget 预留宽度；簇宽度取到 0 值 | R21 硬等式 + 实测四项宽度 |
| `.lnk` 全系统失效（`ERROR_NO_ASSOCIATION` 1155） | 机器级 `HKLM\SOFTWARE\Classes\lnkfile\IsShortcut` 丢失（**根因未确认**）；`lnkfile` 没有 `shell\open\command`，缺 `IsShortcut` 时 shell 不走 `IShellLink` 解析，转而找不存在的 open 命令 | R33：禁止动 `lnkfile` / `.lnk`；只读告警、不自动修；修复只用最小 `New-ItemProperty` 写空 REG_SZ；部署脚本每次运行做只读断言 |

### 10.1 P0 事故：`.lnk` 全系统失效（2026-12-22）

**时间线**：09:46:18 之后 `lnkfile` 上的 `IsShortcut` 已不在（与 09:47:28 的重启相邻，先后关系未确认）→
约 10:00 用户暴露「所有快捷方式打不开、双击 1155」。对端会话先写 `HKCU\Software\Classes\lnkfile\IsShortcut`
（空 REG_SZ）作应急；本会话随后补回机器级值。

**根因**：`HKLM\SOFTWARE\Classes\lnkfile` 缺 `IsShortcut`。该值让 shell 把 `.lnk` 当 `IShellLink` 解析；
缺失时 shell 退回文件关联，去读 `lnkfile\shell\open\command`，而该键**本来就不存在**：

```
HKCR\lnkfile\shell\open\command exists? -> False
ftype lnkfile -> File type 'lnkfile' not found or no open command associated with it.
```

于是每次执行 `.lnk` 都得到 `ERROR_NO_ASSOCIATION (1155)`。`IsShortcut` 写成 `1` / `yes` 与缺失同效——
shell 只判「值存在」，不看内容；正确形态是**空 REG_SZ**。**该值由谁删除仍未确认**；本仓清查见下。

**修复动作**（唯一写入，空 REG_SZ，不提权重建键、不动 HKCU 应急值）：

```powershell
New-ItemProperty -Path 'HKLM:\SOFTWARE\Classes\lnkfile' -Name 'IsShortcut' -Value '' -PropertyType String -Force
```

通道：临时给 `tools/deploy_windhawk.ps1` 加标记分支（`%TEMP%\windock-lnkfix.txt`）→ 计划任务 `WindhawkDeploy`
提权执行 → 分支把 `GetValueNames()` 与 `GetValue('IsShortcut')` 长度写 `%TEMP%\windock-lnkfix.log` 后 `exit 0`；
取证后 `git checkout -- tools/deploy_windhawk.ps1` 还原，临时分支**未提交**。

**修复前后 `GetValueNames()` 原文**：

| 视图 | 修复前 | 修复后 |
| --- | --- | --- |
| `HKLM\SOFTWARE\Classes\lnkfile` | `,EditFlags,FriendlyTypeName,NeverShowExt` | `,EditFlags,FriendlyTypeName,NeverShowExt,IsShortcut` |
| `HKCR\lnkfile`（合并视图） | `,EditFlags,FriendlyTypeName,IsShortcut,NeverShowExt` | `,EditFlags,FriendlyTypeName,IsShortcut,NeverShowExt` |
| `HKCU\Software\Classes\lnkfile` | `IsShortcut`（对端应急值，len 0） | 未改动 |

`HKCR` 修复前已含 `IsShortcut` 来自 HKCU 应急值合并——所以**修复前自测就已 `exit=0`**，机器级修复的意义是
不再依赖单用户 HKCU 应急值（其他用户 / 新用户仍会 1155）。

提权分支日志（`%TEMP%\windock-lnkfix.log`）：`has-IsShortcut=True`、`IsShortcut-length=0`、`IsShortcut-kind=String`；
`WindhawkDeploy` 的 `LastTaskResult=0`。子键完整：`lnkfile\CLSID` 默认值仍
`{00021401-0000-0000-C000-000000000046}`，`shellex` / `tabsets` / `NeverShowExt` 均在。

**自测**（`WScript.Shell` 建临时 `.lnk` → `Start-Process` → 等退出）：

```
exit=0
```

**任务栏固定项解析**：`…\User Pinned\TaskBar\Microsoft Edge.lnk` →
`TargetPath=C:\Program Files (x86)\Microsoft\Edge\Application\msedge.exe`、`Arguments=--profile-directory=Default`
（只解析，未启动 Edge）。

**本仓清查结论：无任何 `HKCR` / `Software\Classes` 写入**。

| 位置 | 内容 |
| --- | --- |
| `tools/deploy_windhawk.ps1` | 只写 `HKLM:\SOFTWARE\Windhawk\Engine\Mods\local@taskbar-dock-like…`（`Set-ItemProperty`：行 52/53/64/132/173/182/183/189） |
| `mod-parts/top-level-variables.cpp:9` | `RegOpenKeyExW(HKEY_CURRENT_USER, …\Explorer\Advanced, 0, KEY_READ, &hKey)` + `RegQueryValueExW(L"TaskbarAl")`，只读 |
| `mod-parts/utils-apply-style-helpers.cpp:11` | 同上形状，读 `TaskbarDa`，`KEY_READ`，只读 |
| 全仓 `RegSetValueEx` / `RegCreateKeyEx` / `RegDeleteValue` / `RegDeleteKey` / `RegSaveKey` | **0 处** |
| `reference/ilo.wh.cpp:18639` | `RegGetValueW(HKEY_CLASSES_ROOT, ext, L"PerceivedType", RRF_RT_REG_SZ…)`，只读，且是未跟踪的参考文件 |

**硬化措施**：`AGENTS.md` 新增 R33（禁止动 `lnkfile` / `.lnk`；只读告警不自动修；修复只走最小 `New-ItemProperty`）；
`tools/deploy_windhawk.ps1` 开头加只读断言——每次运行检查 `HKLM:\SOFTWARE\Classes\lnkfile` 的 `GetValueNames()`
是否含 `IsShortcut`，缺失时 `Write-Warning` 并追加一行到 `%TEMP%\windock-deploy-prewarn.log`，**不写任何注册表值**。

证据：`tmp/p0-lnk/`（`01-before.txt` / `02-before-edge.txt` / `03-after.txt` / `04-selftest.txt` /
`05-after-edge.txt` / `06-online.txt`）。

---

## 11. 里程碑

| 日期 | 内容 |
| --- | --- |
| 2026-12-02 | 生成器与工具链成形：`assemble-mod.py` + patch 化（`make_patch.py`）+ token 级验收（`check_ast.py`，两边 30,728 token 完全一致）；版本锁 `LOCKED_VERSION`；参考产物移出工作树（只在 `9589213`） |
| 2026-12-02 | 并行预加载 `PreloadModulesInParallel()`：`Wh_ModInit` 里三条 `LoadLibraryExW` 并行，线程创建失败回退串行 |
| 2026-12-10 | 适配 26200：a 的 pin 升到 `3188655e2`（v1.3.11）、b 升到 `8854f71d0`（v1.3.4），三方合并移植 fork 增量（8 处冲突逐个解决） |
| 2026-12-10 | `check_compile.py` 上线：一次抓出 5 个跨模块签名错误（`…_UpdateButtonPadding_Original` 被上游删除、`HookTaskbarViewDllSymbols` 变两参）；补 `-lversion` 修 `VerQueryValueW` 链接失败 |
| 2026-12-10 | 卸载改 undo log：写 shell 状态前记原值、`Wh_ModBeforeUninit` 倒序重放，恢复加载前的真实值而非「默认值」 |
| 2026-12-11 | flyout 架构定案：命名管道（客户端主动拉，工作线程）+ 拥有窗口的进程自摆位；钩子只读原子值、按标题/形状本地判类；修掉「通知中心/菜单/IME 弹不出来」的 P0 |
| 2026-12-11 | 两种 widget 模式几何实测正确：`dockWidth` 始终为领先的 widget 预留宽度、簇宽度取最宽连续段（防 shell 重建期的 0 值）、开始按钮不再被 pin 到 x=0 |
| 2026-12-12 | 托盘「绘制 = 命中」合一：host `Translation.x = native − offsetTaskbar` + grid `RenderTransform` 承载可见位移；真实光标叠帧 1280/1280 可见，5 图标命中 5/5 |
| 2026-12-13 | 节流改**延迟重试**（原实现会把 apply 静默丢弃，开程序后 model 停在旧宽度）；宽度改「子项求和」（跨度会把插入/移除动画的临时空隙算进去，导致过冲与回弹）；`kDockSizeHoldDip` 定宽 |
| 2026-12-13 | widget 甩出药丸的两次事故并回滚：`Progress()` 恒 0、`Translation` 载体仍 11.27 dip；自此确立「量尺掩膜必须先自证」 |
| 2026-12-14 | 单条补间 + 一个写者：药丸 offset/尺寸、repeater、widget、托盘全部同一 15 ms 补间，段内只记 pending；删掉 `bgOffsetFrom/To`、旧 keyframe、direct 直写、`verifySettled` |
| 2026-12-14 | 簇首帧五连试（rev3–rev7）：确认可见位移由 shell 逐子项 offset 动画承担，按 Δ 线性标定在开/关两侧符号相反 |
| 2026-12-15 | R21 落地：`dockWidth` 硬等式，`pad-eq` 三种内容宽度全等（833 / 881 / 929），像素药丸宽与 model 差 0 dip |
| 2026-12-15 | R22 落地：宿主 44 dip offset 未计入落点导致卡片与 cluster 重叠 34 dip；修后 gap +10.0 dip；受控实验（uwpspy 改 R 后立刻还原）证明 RootGrid 1:1 移动簇 |
| 2026-12-15 | R25 落地：唯一时钟 = 药丸几何 keyframe，`DriveRigFrame` 由 `CompositionTarget::Rendering` 每显示帧驱动、段末解绑；六相对量段内 0.00 dip，删掉 absorb / 重 arm |
| 2026-12-15 | 验收构建 406216：R24 三判据全 0（879 帧 ×3 轮）、R21/R22 未回归、250 ms + bezier 未动 |
| 2026-12-16 | R26 写入（空闲/悬停零抛动：三判据 + 四场景 + 多帧反弹），构建 540677 加死区与段内合并 |
| 2026-12-17 | R27 写入（三大组件垂直对齐，五段时间轴）；`AGENTS.md` 压缩到 44%（`a459268`）；启动 #48 全量重构 |

## 卡 #48 —— 旧药丸状态机全量推翻，只留 rig 单一时钟（2026-12-17）

删除（不再存在）：
- 结构体 `DockOffsetAnim` 与 `ArmDockSegment` / `StartOffsetAnimationFromTo` / `DockEasing` /
  `InsertDockKeyFrame` / `DockDuration` / `CarrierValueNow` / `PillValueNow` / `TweenValue` /
  `BgWidthNow` / `BgOffsetNow` / `StartTraySlide` / `TickDockAnimations` / `EnsureTweenTimer` / `g_tweenTimer`；
- `TaskbarState` 里的旧药丸模型字段：`pillFromX/pillToX/pillFromW/pillToW/pillStartMs/pillArms`、
  `pillSegmentActive`、`animCluster/animTray/animWidget`、`clusterLayoutNow/Prev/clusterRetargets/
  clusterRearmsThisSegment/clusterLayoutAtArm/clusterTargetPaint`、`widgetAppliedT/widgetGuard*`、
  `slidePillFrom/To/...`、`bgAnim*`、`modelPillT/modelClusterT/modelWidgetT/modelHostT/modelShiftT`、
  `modelValid`、`lastTargetOffsetX/Y`、`traceClusterTail/traceClock` 等约 60 个字段；
- `ApplyStyle` 里的 keyframe 启动、`absorb`、tick 重 arm、`verifySettled` 回读重写（含协程本体）、
  start-button 的 250ms `StartAnimation(L"Offset")`（改为静态修正，避免与 rig 抢同一载体）、
  「每次 apply 写药丸几何」的写入（现在只在 fill 尺寸为 0 时用 `EvalRig(NowMs())` 播种一次）。

剩下的唯一状态（`TaskbarState`）：`rigActive / rigSegId / rigStartMs / rigDurMs`、
段起点与端点 `rigFrom{Left,Width,Padding,WidgetWidth,WidgetGap,ClusterWidth,ClusterGap,TrayWidth}`
与 `rigTo*`、`rigPending` + `rigPend*`、`rigHoldApplies/rigSkipApplies`，以及五个元素弱引用。

一个时钟：`DriveRigFrame`（CompositionTarget::Rendering，每显示帧一次，`EvalRig` 用我们自己的参数）；
一个写入者：RootGrid / widget panel / 药丸 geometry+shape+border / tray grid 全部由它绝对写。
死区 `|Δpl|<1 && |Δpw|<1` 不开新段；段内新 model 只记 `rigPending`，段末若差 ≥1 dip 才开新段；
无段时回调解绑、零写入；卸载前 `StopRenderTicker()`。

实测（构建 848426 / 2026-12-17）：
- 四静态场景各 3 次（idle/hold/leave/sweep，各 424–425 帧）：`pl / pill_right / cluster_rel / widget_rel /
  pad_right` 的 `>2 dip`、孤立离群、反向帧、多帧反弹全部 **0**；
- 开/关程序 3 轮：孤立离群 0、多帧反弹 0；`cluster_rel` 在 2/3 轮的**首动画帧**出现 1 个反向帧
  （+23 dip 后 −1.3…−2.3 dip，shell 插入按钮那一帧 RootGrid offset 与 layout 抢一拍，待下一轮处理）；
- R21：`pad-eq: pad=40 widget=152.00 cluster=241.00 tray=264.00 sum=737.00 dockWidth=737.00 painted=737.00`；
- R22：uwpspy `widget=[439.5,591.5]`、`cluster_left=601.5` → gap +10.0 dip（tray 见下）；
- R27 顺路取证：widget/start/last-app/tray 的 centerY 全部 **929.00**，药丸中心 **922.75** →
  `dW=dC=dT=6.25 dip`、`dX=0.00`（三个分区整体比药丸低 6.25 dip，交由 #49）。

## 卡 #48 第三轮（2026-12-17 15:2x）：取证口径与诊断

- **overlap: 统一到 root 空间（模型端点）**：`overlap: space=root widget=[…] cluster=[…] tray=[…] gaps=… seg=… result=…`，
  数值来自 `rigTo*`（段端点，即载体被写入的目标），不再混用 `TransformToVisual` 与 grid offset。
  稳态实测：`widget=[439.50,591.50] cluster=[601.50,842.50] tray=[852.50,1097.00] gaps=10.00,10.00 result=OK`，
  与 uwpspy 同一时刻的 `screen_rect_dip`（widget 439.5..591.5、start 601.5、grid 852.5..1097）逐项一致（0 dip）。
- **托盘载体实测**（uwpspy `get_properties`，稳态 737 dip）：
  `SystemTrayFrameGrid`：`translation=(0,0,0)`、`render_transform=[1,0,0,1,0,6]`（只有 Y）、
  `visual_offset.x=-439`、`screen_rect_dip=[852.5,1097]`、`visual_screen_rect=[806.5,1051]`；
  祖先 `SystemTray.SystemTrayFrame` 的 `translation.x=46`（输入对齐用）。
  结论：可见位移当前写在 **grid 的 composition offset（−439）** 上，grid 的 `RenderTransform` 只承担 Y；
  `screen_rect_dip` 与模型 `trayLeft=852.5` 完全一致，且时钟墨迹右缘 1076 dip 落在 852.5..1097 内
  （pill right 1136.5，右侧留白 59.5 dip）——因此 `visual_screen_rect=[806.5,1051]` 不能当作涂装矩形
  （墨迹不可能画在自身矩形之外），用它算出的「重叠 36 dip」是口径问题，不是几何问题。R22 按
  `screen_rect_dip` 口径 gap 为 +10/+10。
- **反向帧诊断（只读，未改）**：打开程序时 `rig:` 逐帧（`now / rawP / layout / rootShift / seg`）显示：
  段 4 的 32 帧（251 ms，layout 恒 623.5）结束后 1.8 s，段 5 以 `from=to=375.5` 起跑，此时
  `layoutNow` 从 **623.5 跳到 647.5（+24 dip）**；即「shell 插入按钮导致 layout 跳变」和「新段开始（seg+1）」
  发生在同一时刻。模型侧 `cluster_rel` 恒为 202+ink（不跳），像素侧首帧 `cluster_rel +23` 后回落
  1.3–2.3 dip，说明 RootGrid 补偿按同帧 `layoutNow` 写，但该帧合成时 layout 已再变一次 → 集群涂装滞后一帧。
  待 leader 决定是否采用「layout 跳变帧沿用上一帧 rootShift」的方案（本卡未上线该改动）。
- R27 数据（交 #49）：三分区 centerY 929.00、药丸中心 922.75 → dW=dC=dT=6.25 dip、dX=0.00。

## 卡 #48 第四轮（2026-12-17 15:4x）：R22 墨迹证据 + 帧序诊断阶段 A

**R22 墨迹证据**（稳态 737 dip，全部同一稳态窗口）：
- 像素：`tmp/r22-ink-screen.png`（sha256 前 12：a0a35303cfe5）+ 脚本 `tmp/c48-ink.py` + `tmp/r22-ink.csv`（83cc6b61aff6）
- uwpspy：`tmp/uws-r22.txt`（原始 `get_properties` 输出，每段带 `sampled_at`；2a10f8e650d0）
- 像素采样 15:40:13.045，uwpspy 采样 15:40:13.137 / 13.271 / 13.380（稳态，期间无 apply）
- 墨迹（dip）：widget `[453.00, 503.50]`、cluster `[613.00, 827.50]`、tray `[863.50, 1077.00]`；
  `widget 墨迹右缘 → cluster 墨迹左缘 = +109.50`、`cluster 墨迹右缘 → tray 墨迹左缘 = +36.00`（均 ≥0，容差 1 dip 内）
- 与 `overlap:` 声称区间对齐：`[wall=1797493201207] overlap: … widget=[439.50,591.50] cluster=[601.50,842.50]
  tray=[852.50,1097.00]`；三个墨迹区间都落在各自声称区间内（widget 右 503.5<591.5、cluster 613>601.5 且 827.5<842.5、
  tray 863.5>852.5 且 1077<1097），uwpspy `screen_rect_dip` 与声称区间逐项一致（0 dip）。

**帧序诊断阶段 A（只读探针，未改机制）**：`lprobe: n=… src=0|1|2 now=… tick=… layout=…`，
同一帧三来源：`src=0` Rendering 内、`src=1` LayoutUpdated 内、`src=2` Rendering 之后 post 的 dispatcher 任务。
开/关一轮抓到的关键序列：
```
lprobe n=47 src=0 layout=623.50（arm 首帧；rootShift=-22.0）
lprobe n=48 src=2 layout=623.50
lprobe n=49 src=1 layout=623.50   ← LayoutUpdated 同帧同值
...
lprobe n=115 src=1 layout=647.50  ← 段结束后 1.4 s 才出现
```
即：**Rendering 与 post-frame 读到同一值（623.5），LayoutUpdated 同帧也是 623.5**；像素侧首帧
`cluster_rel` 仍 +23.5（= +24 槽位差），等价于「合成用了 647.5 槽位 + 新 offset」。该值在那一帧的任何
探针里都没出现 → 说明还缺一个 layout 来源（或 cluster 子项自身 offset 参与了涂装）。
**阶段 B 尝试过一种**：Rendering 用上一帧缓存的 layout 算 rootShift（`layoutLeftCached`，50 ms 新鲜度门）。
结果开/关 3 轮仍有 1 轮 1 个反向帧（oc3：帧 133/134/135 `+23.51 → −1.95`），未清零，已**回退**该机制
（源码不含 `layoutLeftCached`），只保留只读探针。结论：需要下一轮补采 `startButton.ActualOffset` 与
`TransformToVisual` 的逐帧值，确认 cluster 子项自身 offset 是否参与涂装后再选修法。

**trace 可对齐性**：`rig:` / `rig-arm:` / `overlap:` / `lprobe:` / `pad-eq:` 行首已加
`[wall=<Unix ms>]`（`GetSystemTimeAsFileTime`），可直接与录屏墙钟对齐；其余行格式不变。
`%TEMP%\windock-layout-trace.csv` 是 14:40 的旧文件，本卡不用它；真正 trace 是
`%TEMP%\windock-apply-trace.txt`。

### 卡 #48 R22「真·同刻」补采（2026-12-17 15:48:09）

诊断开关：`%TEMP%\windock-force-apply` 落盘后 20 ms 内的 watcher 线程向任务栏线程投递一次完整 apply
（`g_forceTraceApply` 绕过未变化门，模型与几何逐项不变），`rig:`/`overlap:` 行首的 `[wall=…]` 给出毫秒墙钟。
- trace 臂：`[wall=1797493689245] overlap: space=root widget=[439.50,591.50] cluster=[601.50,842.50] tray=[852.50,1097.00] gaps=10.00,10.00 result=OK`（15:48:09.245）
- 像素臂：`tmp/r22-force-rec/frame_00072.png`（30fps 录制，mtime 15:48:09.254，与 trace 差 **+9.0 ms**）；
  分析脚本 `tmp/c48-ink.py`，结果 `tmp/r22-force-ink.csv`：widget `[453.00,503.50]`、cluster `[613.00,827.50]`、
  tray `[863.50,1077.00]` → 墨迹间隙 **+109.50 / +36.00 dip**
- uwpspy 臂：`tmp/uws-r22-force.txt`（原始 JSON+`sampled_at`；widget 15:48:09.325、start .448、grid .585，即 trace 后 +80/+203/+340 ms）；
  三条样本之间及之后 trace 无第二条 `overlap:` 行 → 同一稳态；`screen_rect_dip` 439.5..591.5 / 601.5 / 852.5..1097 与 trace 区间一致
- 另有同刻截图 `tmp/screen-full.png`（15:48:10.265）复核 737 dip。

### 卡 #48 帧序只读补采（扩展探针，2026-12-17 15:51）

`lprobe:` 增列 `sbOffset`（`startButton.ActualOffset().x`）、`ttv`（`TransformToVisual(startButton, root).x`）、
`rootShiftWritten`、`clusterLeft(t)`。开/关 1 轮（`tmp/c48-oc-probe2`，424 帧）实测（dip）：

| n | src | 墙钟(ms尾) | layout | sbOffset | ttv | rootShiftWritten | clusterLeft(t) |
| --- | --- | --- | --- | --- | --- | --- | --- |
| 144 | 1 LayoutUpdated | 903400 | 623.50 | 623.50 | 577.50 | −46.00 | 601.50 |
| 146 | 0 Rendering（arm 前） | 903423 | 623.50 | 623.50 | 577.50 | −46.00 | 601.50 |
| 147 | 2 post（arm 后首帧） | 903425 | 623.50 | 623.50 | 577.50 | **−22.00** | 601.50 |
| 149 | 0 Rendering | 903426 | 623.50 | 623.50 | 577.50 | −22.00→−23.18 | 600.32 |
| 214 | 1 LayoutUpdated | 906165 | **647.50** | 647.50 | 601.50 | −46.00 | 577.50 |
| 215 | 0 Rendering（arm seg5） | 906185 | 647.50 | 647.50 | 601.50 | −46.00 | 577.50 |
| 216 | 2 post（写入后） | 906188 | 647.50 | 647.50 | 601.50 | **−70.00** | 577.50 |
| 219 | 0 Rendering | 906202 | 647.50 | 647.50 | **577.50** | −70.00 | 577.50 |

事实：`ActualOffset` 链（layout=sbOffset）与 `TransformToVisual` 在同一行内**恒定相差我们写入的 rootShift**
（623.5−46=577.5；647.5−46=601.5；647.5−70=577.5），即 ttv 已把 RootGrid 的 composition offset 算进去，
且与涂装一致（稳态 601.5 与墨迹吻合）。跳变帧上三探针都只见到 layout 623.5；layout 从 647.5→623.5 的变化发生在
arm **之前**（段外），623.5→647.5 发生在段结束 1.4 s 后。**没有任何一帧读到 647.5 与 623.5 并存**。
两次尝试（①上一帧 layout 缓存；②只读扩展探针）后反向帧仍未归零 → 按 leader 指示停手交数据；
源码不含任何 layout 缓存机制，只保留只读探针与 force-apply 诊断。

## 卡 #48 与 #51 审计对账（2026-12-17 16:2x）

### R21 门禁口径
`pad-eq:` 只判 `settled=1` 的行（稳态）；过渡行（`settled=0` 或无该字段的旧格式）不计。全 trace 679 条
`pad-eq:` 中 `settled=1` 共 2 条（即两次 force-apply 的稳态行），均过：
```
line 6221985: [wall=1797493556236] pad-eq: pad=40 widget=152.00 cluster=241.00 tray=264.00 sum=737.00 dockWidth=737.00 painted=737.00 start=0.00 paintedTarget=737.00 settled=1
line 6222001: [wall=1797493689245] pad-eq: pad=40 widget=152.00 cluster=241.00 tray=264.00 sum=737.00 dockWidth=737.00 painted=737.00 start=0.00 paintedTarget=737.00 settled=1
```

### 多帧反弹对账（我此前报 0 是错的）
原 `tmp/c48-gate.py` 只向后找 6 帧，漏掉慢回落。按 R26 字面（|跳变|≥3 dip 后又回到跳变前 ±1 dip 内，不论跨几帧，
搜索窗 20 帧）重算 `tmp/c48-oc-1/2/3.csv` 的 `cluster_rel`：**每轮 2 段**（开、关各一段；审计报的「每轮 1 个」对应开的那段）：
- oc-1：开 f135→f136 `225.75→249.75 (+24.00)`，f144 `226.26` 回落到基线；关 f184→f185 `225.75→201.75 (−24.00)`，f199 `225.01` 回落；
- oc-2：开 f136→f137 `225.75→248.75 (+23.00)`，f144 `226.26`；关 f187→f188 `225.75→201.75 (−24.00)`，f201 `225.02`；
- oc-3：开 f138→f139 `225.75→249.52 (+23.77)`，f146 `226.52`；关 f185→f186 `225.75→201.75 (−24.00)`，f200 `225.23`。
这是与反向帧同源的开/关缺陷（cluster 涂装在过渡中相对药丸超前/滞后 24 dip 再回落），旧录屏只作诊断不作验收。

### 墨迹口径对账（统一后与审计一致）
旧脚本 `tmp/c48-ink.py` v1 两个偏差：① 只扫药丸行中间一半（rows 1820..1870），把字形上下端的抗锯齿像素切掉；
② 要求每列 ≥3 个墨迹像素，把只有 1–3 行的列全部排除。像素事实（`tmp/r22-ink-screen.png`，物理列 = dip×2）：
```
px1006/503.0dip darkest RGB(25,25,25) sum=75   in-full-band=7  in-mid-band=3
px1007/503.5dip darkest RGB(82,82,82) sum=246  in-full-band=6  in-mid-band=3   ← v1 恰好包含到这一列（=3）
px1008/504.0dip darkest RGB(88,88,88) sum=264  in-full-band=3  in-mid-band=1   ← v1 排除
px1017/508.5dip darkest RGB(88,88,88) sum=264  in-full-band=3  in-mid-band=0
px1018/509.0dip darkest RGB(88,88,88) sum=264  in-full-band=1  in-mid-band=0   ← 审计右缘
px1019/509.5dip darkest RGB(129,129,129) sum=387  in-full-band=0               ← 非墨迹
```
统一后的唯一定义（已写入 `tmp/c48-ink.py` v2，sha256 前 12 `1465f4d93721`）：
行 = 任务栏条内药丸浅色填充出现的**全部行**（整屏取底部 130 px 条带）；墨迹像素 = `sum(RGB)<360` 或 `max−min>60`；
墨迹列 = 该行带内**≥1** 个墨迹像素；区域 dip = widget `[439.5,601.5)`、cluster `[601.5,852.5)`、tray `[852.5,1097.0)`；
像素÷2= dip。重出结果（同一帧 `tmp/r22-force-rec/frame_00072.png`，sha256 前 12 `952405bcf8e7`）：
- widget `[452.50, 509.00]`、cluster `[613.00, 828.00]`、tray `[863.00, 1077.00]`
- **gap1 = +104.00 dip、gap2 = +35.00 dip**；CSV `tmp/r22-force-ink-unified.csv`（`5f5709f1dd68`）；
  整屏截图 `tmp/r22-ink-screen.png`（`d7ea1fb05676`）重算得到同一组数（`tmp/r22-ink-unified.csv` 同 sha）。
旧文档里的 `a0a35303cfe5` 是当时误把 md5 前缀写成 sha256，作废。

### cluster_right 原始读数
`tmp/uws-cluster-right.txt`（`f6e842b53af8`，原始 `find`+`get_properties`，行内带 `sampled_at`，末个 app 按钮
`Taskbar.TaskListButton` sampled_at 2026-12-17T16:27:49.316）：`screen_rect_dip x=794.5 width=48` → 右缘 **842.5 dip**；
`visual_screen_rect x=1589 px width=96` → 794.5..842.5 dip（两空间一致）。`overlap:` 声称的 cluster_right 842.5 由此得到
uwpspy 原始读数支撑。

### trace 墙钟范围
`[wall=]` 前缀自 15:40:01.204 起；14:56–15:00 的旧录屏窗口没有带墙钟的 trace 行、且缺 uwpspy 原始读数 →
按 R23 旧录屏证据包作废（四静态与开/关旧数字只保留为诊断），须用当前构建重采（待墨迹定义与反向帧机制定稿后一次录）。

## 卡 #48 第五轮（2026-12-17 16:38）：药丸几何写入者枚举 + `pillwrite:` 序列

- **写入者清单**（`mod-parts/win-dock-mod.cpp`）：
  `DriveRigFrame`（L1683-1689 `pillGeometry/pillShapeVisual/pillBorderGeometry` 的 Size/Offset，每渲染帧，`nowMs` 来自 `Rendering` 回调用 `g_renderBaseMs + (RenderingTime−base)` 换算）；
  `ApplyStyle` L4028-4054 仅在 fill 首建/圆角或边框厚度变化时 `CreateRoundedRectangleGeometry`/`CreateShapeVisual`/`CreateGeometryClip`；
  `ApplyStyle` L4065-4079 `src=seed` 仅当 `pillGeometry.Size().x <= 0.5`（新 fill）；L4082-4087 全宽分支 `src=fullwidth`。无其他写点。
- **新增打点** `pillwrite: src=<tag> seg= rigActive= rawP= off= size= wall=…`（`wall=` 前缀），覆盖 rig / seed / fullwidth 三处。
- **实测**（构建 16:38 部署，开/关 1 轮 `tmp/c48-oc-pw1/` 424 帧，marker on）：
  40 条 `pillwrite:` **全部 `src=rig`**（seed/fullwidth 0 条）。arm 首帧 `rawP=0.000 off=421.50 size=737.00 pl=399.50` →
  `rawP=0.040 pl=393.98 pw=748.05` → `.072 390.30/755.40` → `.104 387.29` → `.140 384.61` → `.172 382.75` → `.204 381.28`
  → `.240 379.99` → `.272 379.09` … 直到 `rawP=1.000`。`off` 恒 421.50（=layout 623.5−202），`pl−rootShift` 恒定，
  `rootShift` −22→−46 随帧变化。**`g_renderBaseMs` 首帧时间基准正常（rawP 从 0 线性走满 250 ms），没有端点提前求值。**
- **同一构建的原始帧**（独立测量）：`pl` **400.0 → 388.0 → 383.5 → 382.0 → 379.0 → 377.5 → 377.0 → 376.5 → 376.0**
  （f132–f139，ease-out 9 帧走完 24 dip，**旧录屏的「一帧到终点」在当前构建未复现**）；
  `logo_cx`（固定窗 585–640 dip 测，部分帧右缘 639.5 被相邻图标污染已标注）`625.26→631.85→628.69→624.24→610.77→606.77→604.24→602.24→601.74`，
  `cluster_rel = logo_cx − pl`：`225.26 → 243.85 → 245.19 → 242.24 → 231.77 → 229.27 → 227.24 → 225.74`，
  仍出现 **+18~+20 dip 的漂移、约 7 帧才回落**（关段同样：f227 `209.84` → f234 `225.24`）。
- 结论：当前构建上药丸唯一写入者 `DriveRigFrame` 的 `rawP` 与写入值均正常，像素药丸也逐帧走曲线（旧快照的「药丸一帧到终点」不再出现）；
  但 cluster 涂装仍比药丸滞后约 6–7 帧（RootGrid offset 的写入进入合成器的时机），这是剩余 R24/R25/R26 缺陷的所在。

## 卡 #48 载体 A/B 实验（2026-12-17 16:4x）

| 组 | cluster 位移载体 | 静止验证 |
| --- | --- | --- |
| A（基线，已恢复） | `rootGridTaskBar` visual `Offset.x` | `render_transform=[1,0,0,1,0,0]`、`visual_offset=-46` |
| B（实验，已回退） | `rootGridTaskBar` 的 `TranslateTransform.X`，`Offset.x=0` | `render_transform=[1,0,0,1,-46.000057,0]`、`visual_offset=0`；墨迹与 A 完全一致（widget/cluster/tray 均相同），`LaunchListButton.screen_rect_dip` 仍 601.5..650.5（输入跟随）|

**B 组静态**：`tmp/uws-B-static.txt`（原始 `get_properties`，带 `sampled_at`）、`tmp/b-static-ink.csv`；
墨迹 widget `[452.50,509.00]`、cluster `[613.00,828.00]`、tray `[863.00,1077.00]`，gap `+104.00/+35.00`，与 A 相同。

**动态（30 fps 原始帧，`rel-gate` + 12 帧反弹窗）**：

| 组/轮 | cluster_rel >2dip 帧 | 反向帧 | 多帧反弹 | 首帧 cluster_rel |
| --- | --- | --- | --- | --- |
| B oc-1 | 11 | 0 | 1（f131→f132 +23.77，f140 回 226.26） | 249.52 |
| B oc-2 | 10 | 0 | 1（f130→f131 +23.96，f139 回 226.52） | 249.71 |
| B oc-3 | 9 | 0 | 1（f139→f140 +23.77，f147 回 226.75） | 249.52 |
| A oc-1 | 10 | 0 | 1 | — |
| A oc-2 | 8 | 0 | 1 | — |
| A oc-3 | 8 | 1 | 2 | — |

B 组四静态场景（各 1 次 10 s，`tmp/b-{idle,hold,leave,sweep}-1/`）`pl/pill_right/cluster_rel/widget_rel/pad_right` 全帧 `>2dip/孤立/反向/反弹` 均 0。
**结论**：A/B 两种载体下 cluster_rel 都在开工首帧跳 +23~24 dip 并在 ~8 帧内衰减回 225.75，B 没有改善 → **载体 A/B 已试，B 不可用**（已 `git checkout` 回退，线上为 A）。两组的帧目录：`tmp/a-oc-1..3/`、`tmp/b-oc-1..3/`，CSV 同名 `.csv`。

## 卡 #49 R27 垂直对齐实地验证与修复（2026-12-17 21:2x）

**基线（`780511`，HEAD `727d502`）**：uwpspy `screen_rect` centerY：widget 面板 / cluster 开始按钮 / tray grid 均 **929.00**；像素药丸行 physical 1796..1895 → **922.75**；`dW=dC=dT=6.25`、`dX=0.00`，FAIL。归因：药丸 child visual 从 taskbar frame 顶（898 dip）起画 50 dip；shell repeater `ActualOffset.y=6` 且 composition `visual.Offset.y=6`，三区落在 904..954。单载体可逆实测（已还原）：面板 `Offset.y=-6` 只移动 widget；repeater `Offset.y 6→0` 同时移动 widget+cluster、不动 tray；host `Translation.y -6→-12` 不动 tray 墨迹；grid `RenderTransform.Y 6→0` 只移动 tray。原始件 `tmp/v49-uws-props-*`、`tmp/v49-screen-baseline.png`、`tmp/v49-exp{1..4}-*`。

**修复（`mod-parts/win-dock-mod.cpp` + 重生成 `assembled-mod.cpp`）**：
- 每次 apply 从活树实测药丸矩形/高度、taskbar HWND/DPR、各分区 `ActualHeight` 与祖先 composition offsets，分别求解三载体，不共享常量。
- widget：面板 composition `Offset.y = pillCenterLocal − widgetHeight/2 − hostOwnY − repeaterTargetY`（本机结果 0，因为 repeater 上移 6 已占满槽位；独立记录/还原其 Y）。
- cluster：repeater visual `Offset.y = pillCenterLocal − clusterHeight/2 − childOwnAndRootGridY`（本机 **6→0**）；X 仍清 0，水平时钟不动。
- tray：grid `RenderTransform.Y = pillCenterLocal − trayHeight/2`（本机 **6→0**，paint 实际墨迹上移 12 px）；host `Translation.y = −(repeaterTargetY + trayAncestorsRawCompY)`（本机 **−6→0**，输入 `screen_rect` 与 paint 同落 923）。`visual_screen_rect` 对 tray 不可作 paint 证据。
- 新门禁 `[wall=] v-align: widget=… cluster=… tray=… pill=… dW=… dC=… dT=… dX=… result=OK|FAIL`；每次成功 apply（含 no-op 提前返回与 fast follow）一行，FAIL 附 `carriers: widgetOffsetY=… repeaterOffsetY=… trayGridRTY=… trayHostTY=…`。tray Y 值不再用单一 inset。

**实测（最终源码 hash：assembled `e729148b…`、mod `5c21a207…`；上线构建 `525036`/现 `522514`，901,632 B）**：
- 启动首个 `v-align`：`[wall=1797513152466] widget=923.00 cluster=923.00 tray=923.00 pill=922.75 dW=dC=dT=0.25 dX=0.00 OK`；启动 5 条 apply 全 OK。
- 稳态像素：`tmp/v49-final-idle130/` 303 帧 30fps/10.1s，`tmp/v49_final_measure.py` + `tmp/v49-final-idle130.csv`；303 帧药丸 1796/1895，widget 墨迹 1821..1872、cluster 1820..1871、tray 1821..1869 各自逐帧恒定（垂直 Δ=0）。
- 稳态 uwpspy `tmp/v49-r23-uws-props-*`（sampled_at 1797513327100..327436）：widget/repeater/grid/host `screen_rect_dip` top=1796 physical → center923.00；widget `visual_offset.y=0`、repeater `vo.y=0`、grid `rtY=0`、host `Translation.y=0`、grid `vo.y=0`。
- trace 最终切片 `tmp/v49-final-trace-slice.txt`（原行 6242341..6242700，320 行，sha256 `854c7b91…`）。重排：开/关 File Explorer 3 轮 9 条 `v-align` 全 OK、7 条 `overlap` gaps +10/+10 OK、7 条 `pad-eq` sum==dockWidth（`tmp/v49-r23-rearrange-trace-slice.txt` sha `dbe4308b…`）；padding 40→30→40 期间 **8 条** `v-align` 全 OK（独立复核更正：原记 7 条为误计）、sum==dockWidth 765/717/737（`tmp/v49-r23-padding-trace-slice.txt` sha `207edc12…`）。
- 卸载：`undo-log: replaying 18 entries` + 4 条 `undo-carrier: … =0.00`（`tmp/v49-r23-unload-undo-tail.txt` sha `a04341a4…`）。**语义更正**：`undo-carrier` 打印的是首次写前捕获到的原值，是纯审计记录，**没有发生还原写入**；当前构建卸载后即时 uwpspy `tmp/v49-r23-unload-*`（sampled_at 1797513525843..526214）读到 repeater `vo.y=0`、widget `vo.y=0`、grid `rtY=0`、host `Translation.y=0`、rootgrid `vo=(0,0,0)`，全 0 是因为本机原生值本来就是 0、运行值与原生值相等，不是 undo 写回造成。
- 闸门：assemble 两次 hash 同 `e729148b…`；segments 11/11；compile --release 901,632 B CLEAN；geometry OK；`tmp/check-mod.dll` 与在线 `522514.dll` sha256 同 `bb0dff13…`。

**残留 / 未验证**：
- 引擎 `-exit` 受控卸载时 undo 日志完成后 explorer 仍会在若干秒后崩于 `Windows.UI.Xaml.dll`（c0000005，自动重启）；纯记录式 undo 后依旧，属卸载尾段既有风险，本卡未彻底消除。按旧约束卸载不写托盘 XAML；若原值与运行值不同的配置需要实际回写，当前实现只记录原值，不保证差异回写。
- `trayY:` 诊断行的 `g_layoutTraceEnabled` 分支在在线构建未落盘（`v-align` 独立实测已覆盖）；未排查原因。
- 首版仅 trace 的启动/重排/hover/静态证据缺口由 2026-12-18 复核补采替代（见下节）；首帧像素补采反而实测出**启动前两帧错位真 bug**，当前不标 R27 通过。

## 卡 #49 独立复核后的 R23 补采（2026-12-18 凌晨）

构建未改：在线 `522514.dll`（901,632 B，sha256 `bb0dff13…`）= `tmp/check-mod.dll`；源码/产物仍 `59682e2`，本轮只提交文档。证据均在忽略目录 `tmp/v49-r23-*`，脚本 `tmp/v49_collect_*.py`、`tmp/v49_final_measure.py`、`tmp/rel-gate.py`、`tmp/c48-gate.py`；帧目录清单 sha256 见 `tmp/v49-r23-framemanifest-*.txt`（清单本身聚合 hash 记于下）。

### ① 稳态同刻（可信；像素/ trace / uwpspy 三臂同帧）

- 录屏 `tmp/v49-r23-steady-sync/` **424 帧** 30fps/14.1s，帧清单 sha `6f54cdf7…`；CSV `tmp/v49-r23-steady-sync.csv` sha `7d4b72f2…`（424 行）：303+全帧药丸 1796..1895、widget 1821..1872、cluster 1820..1871、tray 1821..1869 逐帧恒定，垂直 Δ=0。
- trace `tmp/v49-r23-steady-sync-trace-slice.txt` 原行 **6247143–6247195**（20 行，sha `253bdeea…`）：5/5 `v-align … result=OK`、5/5 `overlap OK`、5/5 `pad-eq sum==dock`。
- uwpspy 原文 `tmp/v49-r23-steady-sync-uws-{widget,start,traygrid,host,repeater}.txt`：全部 `screen_rect y=1796 height=100` → center923.00；widget `vo.y=0`、grid `rtY=0`、host `Translation.y=0`、repeater `vo.y=0`。
- 同刻对齐表（差均 ≤27 ms、同一帧号）：

| 载体 | trace wall (ms) | uwpspy sampled_at (ms) | Δuws−trace | 帧号 | 帧 mtime | trace−帧 | uws−帧 |
| --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| widget | 1797520778414 | 1797520778436 | +22 ms | 18 | 1797520778416 | −2 | +20 |
| start | 1797520778664 | 1797520778688 | +24 ms | 26 | 1797520778684 | −20 | +4 |
| traygrid | 1797520778915 | 1797520778942 | +27 ms | 33 | 1797520778915 | 0 | +27 |
| host | 1797520779164 | 1797520779186 | +22 ms | 41 | 1797520779182 | −18 | +4 |
| repeater | 1797520779412 | 1797520779433 | +21 ms | 48 | 1797520779410 | +2 | +23 |

**结论：稳态满足 R23 同刻三臂；独立会话已复算303旧帧差0.000，这只补上原先缺失的 uwpspy 同刻臂。**

### ② 启动首帧 / 0–5 s：发现真 bug，① FAIL

- 录屏 `tmp/v49-r23-startup3/` 727 帧24.2s，清单 sha `c429fc8c…`；全帧表 `tmp/v49-r23-startup3-frames.csv` sha `0ab1bfdf…`。`tmp/v49-r23-startup/`（首轮727帧，清单 sha `9bc4b40e…`）为第二次独立复现。
- trace `tmp/v49-r23-startup3-trace-slice.txt` 原行 **6254825–6254947**（104 行，sha `b6be5e72…`）：首条 `[wall=1797527434667] v-align … OK`；同刻帧156(mtime−16ms)仍在 explorer 重启空窗（无可见任务栏），**首个可见新任务栏帧160(mtime+93ms)、161(+121ms) 仍错位**：
  - 帧160/161：pill 1796..1895 center922.75；widget 墨迹 1833..1884 center929.25；cluster 1832..1894/1893 center931.5/931.25（含运行指示）；tray 1809..1857 center916.5。widget/cluster 低、tray 高，三区未对齐。
  - 帧162(mtime+146ms)起：widget1821..1872、cluster1820..1871、tray1821..1869 对齐并全程保持。
- 首轮同现象：首条 `tA=1797520253357`，帧184(+118ms)、185(+151ms) 为 1833/1832/1809，帧186(+179ms)起对齐。两次独立复现 → 不是量测伪影。
- uwpspy：attach 在 `tA+117ms` 完成，首属性读 `1797527434896`=**tA+229ms**（对应帧163/164已对齐）读 widget sr y=1796 center923.00；0.5s点首个 get_properties `1797527435142` = **tA+475ms**（距 tA+500ms −25ms），读 widget `vo.y=0,vosum.y=0,sr y=1796`。原文 `tmp/v49-r23-startup3-uws-samples/`（sample-0000 sha `2776d612…`，sample-0004 sha `205e3b24…`）；启动日志 `tmp/v49-r23-startup3-log.json`。
- **判定**：首条 `v-align` 读的是 composition base 值已写入，但 shell 初次布局把画面顶回原生槽位；约106 ms 后第二次 apply（trace 6254880 `v-align` at 1797527434773）才落到像素。按 R27 ①“首次 ApplyStyle 后第一帧 ≤1 dip” **FAIL**（错位持续2个可见帧≈60 ms）。另外首帧 uwpspy 受 attach 冷启动限制最早只能到 `tA+229ms`（7帧），不满足≤33 ms 同刻。
- 0–5 s 每0.5 s取点（录屏选最近帧，diff −18..+11 ms，k=1..10；k=0撞重启空窗 invalid）：10/10 点皆 pill922.75、widget923.25、cluster主带922.75、tray922.5，稳定对齐。uws仅0.5s点同刻，首帧uwpspy缺。

### ③ 重排后三轮（像素/ trace / uwpspy 同帧）

- `tmp/v49-r23-rearrange5/` **2273 帧**75 s（清单 sha `8632d490…`）；CSV `tmp/v49-r23-rearrange5-rounds.csv` sha `2025665a…`；log `tmp/v49-r23-rearrange5-log.json` sha `986f8fba…`。
- trace `tmp/v49-r23-rearrange5-trace-slice.txt`（原行 **6252569–6254010**，987 行；sha `7cd55eba…`；orchestrator sha `fbfe7661…`）：整窗 47/47 `v-align OK`、34/34 `overlap gaps=+10/+10 OK`、34/34 `pad-eq sum==dock`（开态785、关态737；过渡中 `settled=0` 的 painted 随动属#48已知，未扩大）。
- 逐轮对齐表（六事件皆同一帧）：

| 轮/事件 | uwpspy录取handle | trace wall | uws start | Δ | 帧号 | trace−帧 | uws−帧 | 像素 pl(px/2) | pill span(含端点) | pill center | widget/tray ink center |
| --- | --- | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: | --- |
| r1 open | widget | 1797522905106 | 1797522905123 | 17 | 316 | −18 | −1 | 376.0 | 784 | 922.75 | 923.25 / 922.5 |
| r1 close | repeater | 1797522907816 | 1797522907834 | 18 | 398 | −32 | −14 | 400.0 | 736 | 922.75 | 923.25 / 922.5 |
| r2 open | widget | 1797522911812 | 1797522911831 | 19 | 519 | −20 | −1 | 376.0 | 784 | 922.75 | 923.25 / 922.5 |
| r2 close | repeater | 1797522914452 | 1797522914471 | 19 | 599 | −22 | −3 | 400.0 | 736 | 922.75 | 923.25 / 922.5 |
| r3 open | widget | 1797522919203 | 1797522919225 | 22 | 743 | −13 | +9 | 376.0 | 784 | 922.75 | 923.25 / 922.5 |
| r3 close | repeater | 1797522921878 | 1797522921895 | 17 | 824 | −20 | −3 | 400.0 | 736 | 922.75 | 923.25 / 922.5 |

- 注：开态帧316/743的 cluster `ink` 上界含分离的运行指示下划线到1885（cCY显示926.25只是辅助墨迹不对称，非元素 rect）；元素 `screen_rect` 与门禁仍923.00。uwpspy 原始6份 `tmp/v49-r23-rearrange5-uws-*.txt`。
- padding 40→30→40 沿用上节 trace 8/8 OK（sum=dock=765/717/737）；逐轮像素/uwpspy 本轮未再重录 padding，仅 trace＋实时门禁读数。

### ④ hover / 指针进出与四静态场景

- hover真实状态 `tmp/v49-r23-hover3/` 424帧14.0s（清单 sha `034a842a…`），CSV sha `1d1b8e1e…`：全部帧 pill922.75、widget墨迹1821..1872、cluster1820..1871、tray1821..1869，垂直 Δ=0。窗口内强制同步4次（widget/repeater/traygrid/host）`v-align`全OK；`rig-arm`4条全 `seg=10 armed=0`，**无新段**（armed=1 最后一条是重排 close seg10）；首样本 Δ=+18ms，另3个+34/+36/+34ms（后者略>33仅作补充）。trace切片 sha `afcbccd9…`，uwpspy原文 `tmp/v49-r23-hover3-uws-*.txt`。
- 指针进出 `tmp/v49-r23-hover4/` 425帧14.0s（清单 sha `621cd5cb…`），CSV sha `ef1bbbbf…`：34种独立帧哈希；idle/Hover TaskView(+10673px)、离开、re-enter TaskView/搜索(+4769/+6452px) 交替；425帧三区垂直墨迹中心与药丸行仍逐帧恒定。trace窗口 `tmp/v49-r23-hover4-trace-slice.txt` sha `0b62d3fc…` 只有6条lprobe、0条 rig-arm/v-align，seg10不增长。先前 `hover`/`hover2` 因指针虚拟化或未触发事件作废；`hover3` 实际全程hover态，进出切换由 `hover4` 证明。
- 四静态（新构建、像素30fps）：

| 场景 | 帧目录/帧数 | 帧清单sha | rel-gate CSV sha | >2dip / iso / rev / bounce（pl,pill_right,cluster_rel,widget_rel,pad_right） | max|Δ| |
| --- | --- | --- | --- | --- | ---: |
| idle | `tmp/v49-r23-static-idle` 333 | `faf020ba…` | `4ba8f2f6…` | 全0 | 0.00 |
| hold(app图标) | `tmp/v49-r23-static-hold` 333 | `34c8118c…` | `4ba8f2f6…` | 全0 | 0.00 |
| leave | `tmp/v49-r23-static-leave` 334 | `ee69e108…` | `7571e07e…` | 全0 | 0.00 |
| sweep | `tmp/v49-r23-static-sweep` 364 | `eaf492b8…` | `b07025d5…` | 全0 | 0.00 |

- hold 帧与idle在任务栏 hover区域差5151px（x1497..1880,y1804..1887）；leave/sweep有hover状态切换，确认驱动真实。四场景 trace切片均无 `rig-arm armed=1`；sweep有19条自动 no-op `v-align` 全OK、armed1=0。基线保留 CSV `tmp/c48-{idle,hold,leave,sweep}-1.csv` 用同一 `c48-gate.py` 复算同样全0；新构建与基线相同，未扩大；#48水平滞后/抛动仍属暂停项，不宣称R25/R26缺陷已修。

### ⑤ 卸载还原（仅两臂，且既有崩溃残留）

- 纯审计 undo：`undo-log replaying18` + 捕获原值日志；卸载后即时 uwpspy 读到各Y=0等于原生值。无 pixel 臂（不适用）。引擎 `-exit` 后 explorer 仍延迟崩 `Windows.UI.Xaml.dll`，属既有风险，按要求未动代码；是否接受由用户拍板。

### 总判定

稳态同刻、重排六事件、四静态 R26 像素均通过且对齐表齐；**R27 五段整体仍不能标通过**：第①段首帧真 bug（首条 apply 后前2个可见帧错位，两次复现）需要修启动初布局覆盖/首绘提交，属结构性修复；首帧 uwpspy 也无法早于 `tA+117ms` 完成 attach。其余未验证：padding 逐轮像素/uwpspy、R24/R25完整新录。

## 卡 #49 启动首帧真 bug 修复（2026-12-18 02:0x，提交 `2adcfd1`）

**归因确认**：首 apply 时 shell 最终启动布局尚未完成，实测目标是瞬态 `repeater=-6/gridRTY=-6/hostTY=+6`；首个布局/呈现把 repeater 顶回原生 6，约106 ms 后第二次 debounce apply 才重算稳定目标 `[widget0,repeater0,grid0,host0]` 并落像素，于是前两个可见帧错位。

**修法（只改 Y，无补偿常量，不动水平/时钟/250ms/bezier）**：
- `TaskbarState` 加 `vAlignValid`、四载体目标、`traceBackgroundFill` 弱引用；generated dependency 同步。
- `ReassertVerticalCarriers(state, source)`：每次从活树按与 ApplyStyle 相同的实测公式**重算目标**（不信首 apply 缓存瞬态值），只在载荷偏离目标 **>0.5 dip** 时绝对写该载体 Y，保留 X/Z；写 `[wall=] v-align-reassert: source=layout|render seg=… before=[…] targets=[…] after=[…] wrote=…`。
- 两个现成回调都调用：`root.LayoutUpdated` 与启动 rig 段的 `CompositionTarget::Rendering`；静默时不写，稳态零写入。
- `v-align:` 在 `rigSegId==1 && NowMs()-rigStartMs<300` 时若 base 读 OK 仍报 **`result=UNRESOLVED` 并附 carriers**；真实测量失败仍 FAIL；300ms 后才 OK。首个 `v-align` 不再谎报 OK。

**三次独立重启先开录屏（30fps，24s，`tmp/v49-fix-restart2-{1,2,3}/`，727/728/728 帧）**：

| run | 首条 `v-align` wall | Layout 重断言 wall（before→after） | Render/同拍重断言 wall | 首可见任务栏帧 mtime（距tA） | 首帧像素 widget ink / tray ink / cluster 图标主带 | pill center |
| --- | ---: | ---: | ---: | ---: | --- | ---: |
| 1 | 1797529182334 | …345: layout before `[0,-6,-6,+6]`→targets0 wrote0111 | …349: render before repeater6→0 wrote0100 | f399 1797529182414 (+80ms) | 1821..1872 / 1821..1869 / 1820..1871 | 922.75 |
| 2 | 1797529199589 | …9602 layout wrote0111 | …9612 layout again before repeater6 wrote0100 | f184 1797529199643 (+54ms) | 同上 | 922.75 |
| 3 | 1797529223227 | …3237 layout wrote0111 | …3248 layout again wrote0100 | f156 1797529223290 (+63ms) | 同上 | 922.75 |

- 重断言 trace 与帧对齐（≤33ms）：run1 layout wall…2345/render…2349 → 帧398 mtime…2377（差 **32/28 ms**，该帧 explorer 重启空窗 valid0），下一帧399首可见；run2 reassert…9602/9612 → 帧183 mtime…9614（差 **12/2 ms**）；run3 …3237/3248 → 帧155 mtime…3255（差 **18/7 ms**）。即重断言发生在**首可见任务栏帧之前同拍**。
- 三 run 首可见起连续帧 widget/tray 墨迹范围不再出现旧 1833/1809；cluster 图标主带顶从旧1832→1820。cluster 全墨迹下界在启动前约250ms为1883→1882→…→1871：这是 Explorer 启动的运行指示条淡入（约87px宽、独立动画），非图标/分区错位；元素中心以 trace 门禁与 uwpspy 为准923.00。
- trace 原文切片（含 wall）：`tmp/v49-fix-restart2-{1,2,3}-trace-slice.txt`，原行 **6256689–6256824 / 6256858–6256978 / 6257012–6257129**，118/103/100 行，sha `71888224…` / `a7a33bc6…` / `7caddc6d…`。每 run 均见：首 `v-align UNRESOLVED carriers −6/−6/+6` → layout `wrote=0111` → layout/render `wrote=0100`（shell再次顶回 repeater6被同拍抓回）→ 第二次 `UNRESOLVED` carriers0 → ~400ms后 `OK`。
- 解帧 CSV：`tmp/v49-fix-restart2-{1,2,3}-frames.csv` sha `b01d4270…`/`14b73f3f…`/`9a9f8c00…`；log `tmp/v49-fix-restarts2-log.json`。三次均通过 R27①“首个可见任务栏帧起 ≤1 dip”。

**稳态回归（最终构建811543）**：`tmp/v49-fix-idle/`425帧14.9s，CSV `tmp/v49-fix-idle.csv` sha `fff43a6b…`：pill922.75、widget923.25、cluster922.75、tray922.5 逐帧恒定 Δ=0。trace `tmp/v49-fix-idle-trace-slice.txt` 原行6257199–6257228（13行，sha `3aaffb27…`）：窗内3/3 `v-align OK`；uwpspy raw `tmp/v49-fix-idle-uws-*.txt` 读到 `screen_rect y1796/vo.y0/rtY0/Translation.y0`。同帧表：traygrid 帧4（trace−21,uws+1ms）、host帧11（−5,+16）、repeater帧19（−7,+16）；widget/start采样早于首帧race不作同刻声明，但 raw 值均923.00。另此前 live uwpspy attach 38336 全五元素 screen_rect y1796→923.00（`tmp/v49-fix-uws-attach.txt`）。

**重排回归**：`tmp/v49-r23-fix-rearrange/`2273帧75s；CSV `tmp/v49-r23-fix-rearrange-rounds.csv` sha `a55b689e…`：三开三关 pl 376/400 dip、pill922.75、widget/tray ink恒定。trace `tmp/v49-fix-rearrange-trace-slice.txt` 原行6257243–6258617，1002行，sha `8dbefeee…`：**37/37 `v-align OK`（0 UNRESOLVED/FAIL）、0次 reassert（稳态无偏离不写）、26/26 `overlap OK` gaps+10/+10、26/26 `pad-eq sum==dock`（785/737）**。本轮重采 uwpspy 误用旧句柄 raw `element handle not found` 不作结论；稳态现行句柄 raw 已证923.00。

**四静态回归（新构建）**：`tmp/v49-fix-static-{hold,leave,sweep}` 334/333/364 帧，`c48-gate.py` 五项 `pl/pill_right/cluster_rel/widget_rel/pad_right` 的 `>2dip/iso/rev/bounce` 全0、max|Δ|0.00。`idle` 首录333帧核心项全0，但 `widget_rel` 在帧131–136 从94.62→137.80 dip（天气小组件文本自动更新，`pl/pill_right/cluster_rel/pad_right`仍0，trace无apply/reassert，非几何）；天气稳定后重录 `tmp/v49-fix-static-idle2/`364帧12.1s五项全0（CSV `tmp/v49-fix-static-idle2.csv` sha `7e6c704b…`，gate sha `a9f97a52…`）。四场景 trace切片均无 `v-align-reassert`、无 `rig-arm armed=1`。

**闸门**：`assemble-mod.py` 两次 assembled sha `83877950…`；segments 11/11；compile --release CLEAN **907,776 B**；hardcoded geometry OK；`check_ast` DIFFERENT仅本卡Y载体/门禁预期。在线 `811543.dll` 907,776 B sha `09339638…`；`tmp/check-mod.dll` 同源重编907,776 B sha `15f05c5b…`（构建非逐字节可复现，大小/源码hash一致）。卸载纯审计与延迟崩 `Windows.UI.Xaml.dll` 未动，仍留用户裁定；#48水平缺陷暂停，未扩大。证据hash总表 `tmp/v49-fix-evidence-sha.txt`。

## 卡 #49 返工：解耦 Y 与 level rig、门禁去第三态（2026-12-18，提交 `784e87b`）

- **修复**：`visualHold` 不再参与 `visualsHold`；早退分支先 `ReassertVerticalCarriers(state,L"gate-early")` 再门禁，仅偏离>0.5 dip 写该载体绝对Y；水平 rig 仍唯一时钟/写入者。最终构建 `219999.dll` 908,288 B sha `0f760f02…` = `tmp/check-mod.dll`；assembled sha `0280b5c9…`；segments11/11、compile CLEAN、geometry OK、assemble幂等。源码+产物提交 `784e87b`。
- **门禁三态删除**：字面仅 `result=OK|FAIL`。实测首两条启动行：`[wall=1797533577515] v-align: widget=923.00 cluster=923.00 tray=923.00 pill=922.75 dW=0.25 dC=0.25 dT=0.25 dX=0.00 result=FAIL carriers: widgetOffsetY=0.00 repeaterOffsetY=-6.00 trayGridRTY=-6.00 trayHostTY=6.00 reason=startup-pre-present`，第二条 wall…577605 carriers全0同 reason；wall…577916起 OK。这是保守归类“未证明”，非测量超限；与 R27“任一行FAIL不许部署”口径冲突，建议 R27 增加明确的 pre-present 豁免或允许独立 UNVERIFIED 状态，未改 AGENTS.md。
- **自测耦合消除**：三重启 final trace每run仅首条 `rig-arm seg1 armed=1`（首apply），layout两次 `v-align-reassert wrote=0111/0100` 后第二次 apply wall…7605为早退，**无任何 rig-arm**；稳态/启动后 reassert只在确实偏离时。真实打开资源管理器手工触发见 `[wall=1797534109324] rig-arm seg2 armed=1 dLeft24 dWidth48`，水平真实变化仍正常arm（该条仅诊断，不在录屏窗内不作R23证据）。

### 最终构建（219999）取证三态

- **A 启动首帧：像素+trace 可信，uwpspy首帧未验证。** 三独立重启30fps/24s：`tmp/v49-final-restart-{1,2,3}/` 各728帧；CSV sha `943b2785…`/`4eef8fd7…`/`7f5dde07…`。tA 1797533577515/3610935/3626786→首可见f164 mtime…577569(+54ms)/f431 …611002(+67ms)/f168 …626837(+51ms)，从首帧widget ink1821..1872、tray1821..1869、cluster图标主带1820..1871、pill922.75；cluster全墨迹底1883系运行指示条淡入。trace切片原行6259805–6259926/6259961–6260085/6260119–6260236，sha `a7888a58…`/`c8f87174…`/`c9199a9b…`；reassert wall…7527/7537、…0946/0959、…6799/6810均在首可见帧前；对齐最近(空窗)帧差≤20ms。门禁首两条FAIL见上，~400ms后OK。
- **A 0–5s三臂**：合并录屏 `tmp/v49-final-uws-startup/`728帧，tArecord 1797533797334，首可见f180 mtime…797405(+71ms)已对齐；trace切片原行6260276–6260394 sha `7f525358…`；uwpspy attach冷启动首个属性读tA+1008ms。k2..k10共9点：帧误差−18..+8ms、uwpspy误差−21..+11ms，widget `get_properties` raw `tmp/v49-final-uws-startup-uws-samples/sample-0000/0009/0019/0030/0041/0051/0062/0073/0083.txt` 均sr y1796→923.00、vo.y0；每点像素pill922.75、widget923.25、cluster//tray实测主带同前。**k0撞空窗、k1 uwpspy尚未就绪(最近采样+tA+1008ms) → 未验证**，不补假数据。仅采widget raw，其余载体未逐点uwpspy，按缺臂处理。
- **B 稳态：仅像素可信，三臂闭合未验证。** `tmp/v49-final-idle/`424帧14s CSV `tmp/v49-final-idle.csv` sha见`tmp/v49-final-evidence-sha.txt`；逐帧垂直指标恒定（见summary）。force marker外部watcher本轮无响应，窗口内无trace/uws同刻，故不能沿用旧构建证据。
- **C 重排：仅一个有效对齐样本，整体未验证。** `tmp/v49-final-events/`1273帧42s，trace切片原行6260600–6260702 sha `0188d3b4…`：7/7 v-align OK，窗内无rig-arm/reassert。有效uwpspy仅 `close1/widget` raw `tmp/v49-final-events-close1-widget.txt`：trace…191306→uws…191323 Δ17ms，帧100 mtime…191303（trace−帧3ms/uws−帧20ms），sr y1796 center923.00；其余close3两行Δ/uws帧误差>33ms不采信。三开三关的真实开窗部分未在窗内捕获完整uwpspy/trace组合，旧构建数据全部作废。
- **D 卸载：未验证（本轮未执行受控卸载）。** 不擅自动卸载尾段；前轮审计已知崩溃/纯审计风险仍留用户裁定。

## 卡 #49 第二阶段：仅最终构建219999补证（2026-12-18 03:xx，未改代码）

- 长录屏 `tmp/v49-final-matrix/` **2061帧68.0s**（帧清单 `tmp/v49-final-matrix-framemanifest.txt` sha `958f254c…`）；脚本 `tmp/v49_final_matrix.py`；orchestrator sha `7adf116c…`。真实交互依序：Explorer窗开关3轮→1/2/3窗→pointer away/停app/移邻app/离开→写padding30/40→保持不动到录屏结束（最终默认padding40，临时setting文件已清）。
- **uwpspy**：每事件重新 `find` 再 `get_properties`，5载体×15事件=75份全部 `ok`；原始150份`tmp/v49-final-matrix-uws/*-{find,props}.txt`，sha清单`tmp/v49-final-matrix-uws-sha.txt`。75/75 `screen_rect y=1796,h=100`→center923.00；widget/start/grid/RestTransform/host译文见raw。采样没有一份落在任一trace行±33ms内（最小差 **204ms**，最大10213ms）→ 长窗口内有有效uws，但**紧同刻对齐全部不合格**，不能沿用旧构建的≤33表。
- **trace** `tmp/v49-final-matrix-trace-slice.txt` 原行6260940–6261492，461行，sha `485948f2…`：`v-align` **7/7 OK**（0 FAIL）、`v-align-reassert` **0**、`rig-arm`5条（其中seg6 armed0 run1一条，armed1四条含dLeft/dWidth零或非零；真实应用早期有效）、`pad-eq`4条全 **pad=40**、`overlap`4条全OK gaps+10/+10。pointer阶段无新reassert；仅像素/整窗trace不能证明每个事件各自完整写入。
- **像素稳态尾段**：取最后 `v-align OK` wall1797534601674 至录屏末1797534642470，**1237帧40.792s**，`tmp/v49-final-matrix-steady.csv` sha `bd4ce9b3…`：pill center922.75、widget墨迹中心923.25、tray922.5、cluster全墨迹中心926.25均逐帧唯一（Δ=0）。cluster全墨迹底1885含运行中程序指示条，R27元素中心以同窗uws923.00为准。窗内uwpspy padding30/40 samples有效（sr y1796）但离最近trace 3429/7025ms，紧对齐不合格；所以稳态=**像素Δ0可信、uws原始有效、trace/uws紧同刻未验证**。
- **padding**：写入`TaskbarBackgroundHorizontalPadding=30`后2.2s采样，trace仍无新apply且全窗pad-eq只有pad40 → 设置未生效，padding40→30→40 **未验证**。1/2/3窗、指针各阶段均留在同一长窗且有raw uws和整窗trace/像素，但逐事件精确对齐未闭合。
- **in-place重载尝试（仅一次）**：先对存活explorer44416保持uwpspy附着，录屏`tmp/v49-final-reload-attempt/`25.97s/788帧；写`windock-engine-control.txt=exit`触发WindhawkDeploy。原始control log `tmp/v49-final-reload-control.log` sha`13ad51e9…`：`action=exit … exit=0`。但explorer44416始终alive，引擎服务Running，在线模块仍219999；reload窗trace切片`tmp/v49-final-reload-trace-slice.txt` sha`456f96df…`只见lprobe/既有window收尾，**无undo/unload/重启startup v-align**。未达成预附着重载；k0/k1仍缺uwpspy臂，未验证。
- **卸载D**：同上exit尝试未产生任何undo/unload日志，explorer未崩且模块仍在线；未得到卸载后uwpspy读数。按“一次定性尝试即停”不反复。结束状态：Windhawk Running、在线`local@taskbar-dock-like_1.4.251_219999.dll`、explorer44416 Responding，代码未再改。D仍未验证，交用户裁定。
- 阶段证据hash总表`tmp/v49-final-stage2-sha.txt`；此前启动三run trace/CSV与阶段一sha仍有效（最终构建219999未变）。

## 卡 #49 第三阶段：密集脉冲取证（2026-12-18 03:xx，仅docs，最终构建219999未改）

- 单marker录屏外测试：写`windock-force-apply`后1202ms内marker被移除但trace未新增任何`v-align` → 外部force不可用，只记录一次，后续全部真实事件密采。
- 密采脚本 `tmp/v49_dense_matrix.py`、`tmp/v49_dense_explorer.py`、`tmp/v49_dense_open.py`：每事件五载体线程各自背靠背`get_properties`（每载体约20–50次），原始文件均带`sampled_at_start/end`和实际handle；每事件另留fresh `find`。最近邻join脚本产物为各`*-join.csv`：对每份raw在所有窗内`v-align OK`行及所有帧mtime中取最近值，**闭合条件=同一raw同时|Δv|≤33ms且|Δframe|≤33ms**。统计的是CSV `hit=1`，不采信口算标签。

### 稳态+指针+padding（`tmp/v49-dense-matrix/`1758帧57.97s；trace切片`tmp/v49-dense-matrix-trace-slice.txt`原行6261843–6262479，504行，sha`779a4ad2…`；raw1802份`tmp/v49-dense-uws/` sha表`tmp/v49-final-dense-uws-all-sha.txt`；join `tmp/v49-dense-join.csv` sha`98eac6cf…`）

- 整窗trace：`v-align` **11/11 OK**、`v-align-reassert`3条（seg11/13 layout before repeater5.5→0 wrote0100）、`rig-arm`6条、`pad-eq`6条、`overlap`6条。真实padding由`WindhawkDeploy` setting通道生效：registry最终40、LastTaskResult0；trace见seg11 pad40 dock785→seg12 pad30 dock717→seg13 pad30 cluster289 dock765→seg14 pad40 dock737。之前第二阶段的失败原因：只写文件未触发scheduled task。
- **padding-30 五载体全闭合**（配vline6262056/6261934，widgets/vline等允许不同）：widget uws…304169 vs vline6262056 …304142 Δv+27,f+9；start…304130 Δv−12,f+1；repeater…303887 vline6261934…303884 Δv+3,f+5；tray…304140 Δv−2,f+11；host…304157 Δv+15,f−3。
- **padding-40-final 五载体全闭合**：widget …309167 vs vline6262416…309170 Δv−3,f+18；start…309134 vline6262369…309135 Δv−1,f−15；repeater…309134 Δv−1,f−15；tray…307833 vline6262328…307825 Δv+8,f+9；host…307572 vline6262206…307564 Δv+8,f0。
- **pointer-sweep 五载体全闭合**（同vline6261867 wall1797535298931）：widget…298924 Δv−7,f−13；start…298943 +12,+6；repeater…298939 +8,+2；tray…298907 −24,+3；host…298923 −8,−14。
- **pointer-out 五载体全闭合**（同vline6261904 wall1797535301118）：widget…301102 Δv−16,f+8；start…301134 +16,+14；repeater…301119 +1,−1；tray…301118 0,−2；host…301102 −16,+8。
- **pointer-in-app 4/5闭合**（vline6261852 wall1797535296157）：host…296154 Δv−3,f−1；repeater…296166 +9,+11；start…296170 +13,−13；tray…296186 +29,+3。widget最佳…296201 Δv+44（>33）不合格，列raw不删；该事件不是零写入（有trailing OK）。
- **pointer-away 无写入区间** wall1797535293523..1797535295166（约1.64s、115份raw有效），窗内0 `v-align`/0 `reassert`/0 `rig-arm`；证据=整窗原始trace+区间起止帧/采样时间+pixels，不凭空配行。其他指针trailing行已紧配如上。
- **稳态尾段像素**：从最终`padding-40`的vline wall1797535309170至录屏末1797535325442，**562帧16.239s**，`tmp/v49-dense-matrix-steady.csv` sha`cd864974…`：pill922.75、widget923.25、cluster全墨迹926.25（含运行指示条）、tray922.5逐帧唯一Δ=0。同事件密采padding40五载体已闭合；之后窗口不改直到录屏结束。
- **Notepad首轮密采不作真实窗口变化**：uws全事件sr保持闭合态、trace无apply，故开/关/1-2-3窗不以它作证；改用Explorer真实窗口重录如下。

### 开/关3轮、1/2/3窗真实事件（Explorer窗口）

- `tmp/v49-dense-explorer/`1394帧45.97s；trace切片`tmp/v49-dense-explorer-trace-slice.txt`原行6262491–6263945，1203行，sha`376fd763…`；v-align20/20 OK、reassert0、rig-arm11条（其中seg16/19/24为armed=1零位移#48已知仅列数；真实非零seg15/17/18/20–23/25）、pad-eq11、overlap11；join `tmp/v49-dense-explorer-join.csv` sha`c9659327…`（1016 raw）。
- **close-r1/r2/r3 各五载体全闭合**：r1 widget…422166 Δv+14/df−6、start…422152 0/+18、repeater…422399 Δv−7/df+16、tray…422399 Δv−7/+16、host…422413 +7/−5；r2 widget…427790 +6/+14、start…427492 −2/−8、repeater…427505 +11/+5、tray…427757 −27/+6、host…427790 +6/+14；r3 widget…432285 +14/+16、start…432285 +14/+16、repeater…432286 +15/+17、tray…432285 +14/+16、host…432286 +15/+17。
- **windows-1/2/3 各五载体全闭合**：w1 widget…437420 Δv+13/df−13、start…437209 −4/+1、repeater…437202 −11/−6、tray…437404 −3/+3、host…437409 +2/+8；w2 widget…440387 +5/−16、start…440366 −16/−3、repeater…440387 +5/−16、tray…440071 −1/−9、host…440045 −27/+5；w3 widget…443618 +6/−5、start…443609 −3/−14、repeater…443132 −12/−6、tray…443114 −30/+15、host…443434 +12/+1。uws `screen_rect` x/width逐事件变化（例w1 widget由831↔879移动、traygrid 1705↔1753等），确认真实模型变化。
- 首轮Explorer密采三轮open在密采结束后才apply故0命中，按规则重复：
- `tmp/v49-dense-open/`666帧21.957s；trace切片`tmp/v49-dense-open-trace-slice.txt`原行6263958–6265252，1066行，sha`65f29b1a…`；v-align19/19 OK、reassert0、rig-arm11条（seg27/30/33 armed=1零位移#48已知；其余真实非零dLeft/dWidth）、pad-eq10、overlap10；raw1042份`tmp/v49-dense-open-uws/`；join `tmp/v49-dense-open-join.csv` sha`fe28b92f…`。
- **open-r1/r2/r3 与windows-1 五载体全闭合**：r1 widget/repeater/tray同raw…561507 vs vline6263988 …561505 Δv+2,frame105 df−4；start…561819 vs6264114 …561842 Δv−23,f114 df+15；host…561849 Δv+7,f115 df+5。r2 widget…566652 vs6264341 …566683 Δv−31,f260 df+14；start…567016 vs6264478 …567010 +6,f271 +14；repeater…566671 −12,f261 −3；tray…566651 −32,f260 +13；host…566683 0,f261 +9。r3 widget…573080 vs6264887 …573108 −28,f454 +18；start…573114 +6,f455 +16；repeater…573094 −14,f455 −4；tray…573080 −28,f454 +18；host…573099 −9,f455 +1。windows-1（open重录）widget…577607 vs6265242 …577605 +2,f591 −1；start…577501 vs6265213 …577498 +3,f588 +16；repeater…577219 vs6265132 …577220 −1,f581 +1；tray…577482 vs6265213 −16,f588 −3；host…577592 −13,f591 −16。
- 逐事件完整raw/trace/frame最近邻行均在上述join CSV，列含event/carrier/uws_start_ms/raw/vline/vwall/dv_ms/frame/fm_ms/df_ms/hit；像素原始帧目录保留。全矩阵像素逐帧表仅稳态尾段已计算，事件期完整R24/R25表未本轮重算，不冒充已出。

### k0/k1与卸载

- k0/k1：上轮无重载保持未验证；本阶段未重复冷attach。
- **受控exit本次真实发生**：诊断原文`tmp/v49-final-unload-diagnostic.txt` sha`866c8715…`。before explorer44416 respTrue/windhawk49776+62916/service Running/module219999；写exit(control.log `exit=0`)后3s：旧44416 respFalse且列表出现新explorer63100 respTrue，service **Stopped**；trace新增含`unload: begin/done`、`undo-log: replaying 18 entries`、四条`undo-carrier …=0.00`原始日志。这证实卸载尾段仍只审计打印、不回写；旧explorer失效，属既有卸载风险。未杀explorer冒充。随后control start，service恢复Running、在线仍219999、新explorer54124 Responding。未取得有效旧句柄卸载后uwpspy（旧进程失效），D仍不能证明还原，留用户裁定。

## 卡 #49 第四阶段：用户三项正式裁定同步（2026-12-18）

1. **启动门禁语义**：`AGENTS.md` R27 已仅澄清——保留 `result=OK|FAIL`；`reason=startup-pre-present` 是启动早期“尚未被像素证明”的保守诊断标记，仍记 FAIL、不得冒充 OK，但不算几何超限；`reason=measured-over-limit` 才是几何超限。R23 三臂/缺臂=未验证/不得凭豁免判通过照旧；首帧 uwpspy 与 k0/k1 缺臂仍记未验证，#49 不关闭。
2. **卸载尾段不豁免**：必须修到实际写回三载体 Y 并给最终构建受控卸载后的 uwpspy；纯审计日志或 `Windows.UI.Xaml.dll` 延迟崩不再是可接受残留。此前仅审计的实测仅作定位证据。
3. **旧构建证据**：`219999` 及更早的 dense/启动/卸载证据只属历史构建，不得冒充新最终构建验收；修后须对新部署 DLL 重取 R23 三臂。

## 卡 #49 第四阶段实验收口：恢复已提交稳定版，失败候选仅留档（2026-12-18 09:46）

- **用户裁定文档提交 `a6c2858`** 已完成；本轮未新增 fix commit。未验收卸载/forceY 实验完整保存在 `tmp/v49-r4-experiment.patch`（414行/21218B，sha256 `06dcc5cf9e042d20b1e4c887f1e3999bbb0ea35c30be15954eb4103c92d9b05a`），覆盖 `assembled-mod.cpp`、`mod-parts/win-dock-mod.cpp` 相对 HEAD 的全部改动；已恢复为 HEAD `a6c2858`，`git status` 只剩未跟踪 `feedback_record/`、`reference/`。停止新代码实验，等 unload-diag 卡#54 根因；padding Y 可见瞬态仍待修。
- **重新从已提交源构建并部署稳定版**：`assemble-mod.py` 两次，assembled sha `0280b5c9…` 与 HEAD blob 相同、幂等；`check_segments` 11/11；`check_compile.py --release` CLEAN **908,288 B**；`check_hardcoded_geometry` OK。经唯一通道 WindhawkDeploy 部署 `local@taskbar-dock-like_1.4.251_479681.dll`，908,288 B，sha256 `af5878995f4eaacac6a42e47a97464b539a22bf13bdda797490b36ebebea2956`，与 `tmp/check-mod.dll` 逐字节相同；Windhawk Running、explorer55616 Responding。它对应已提交 `784e87b` 源（不是卸载修复，不能给卸载/新Y验收）。
- **失败候选（均不是 final，不通过闸门/验收，不重取证）**：
  - `543812.dll` 913,920 B sha `97a0ad04…`：强引用捕获 visual/grid/host 实际写回+读回，trace四条 `undo-restore…result=OK`（`tmp/v49-r4-unload1.txt`），但旧explorer延迟消失，未取得卸载后uwpspy；失败原始 `tmp/v49-r4-unloaded-attach.txt` 为 `process is not running`。
  - `972980.dll` 914,432 B sha `8006ba8c…`：尝试在 XAML 回放线程释放 UI-bound globals；真实写回四条 OK（`tmp/v49-r4-final-unload-trace.txt`），exit后短期存活并 attach成功（`tmp/v49-r4-final-postunload-attach.txt`），但 `get_properties` 原始 `tmp/v49-r4-postunload-widget-props.txt` 为 `the agent did not answer within 30 seconds`，随后旧进程消失；`tmp/v49-r4-postunload-widget-find.txt` 为 `process is not running`。无有效卸载后 uws raw。
  - `821642.dll` 914,432 B tmp sha `fa54687f…`：进一步清空 Composition/Timer/队列全局导致更早失效；`tmp/v49-r4-821642-unload-trace.txt` 四写回 OK但 exit后3s旧explorer resp=False、attach失败 `InitializeXamlDiagnosticsEx(winui) failed (0x80070490)`；已回滚，不采用。
  - 临时在线 `339840.dll` 914,432 B sha `20e5d861…`：回滚 cleanup 后仍含写回+`forceY` 实验，未验收；现已由稳定版479681替换。其源码只存在实验patch，不提交dirty候选。
- 失败候选/闸门原始日志与sha汇总 `tmp/v49-r4-candidates-sha.txt`。结论：卸载实际写回回调已能执行并读回OK，但 explorer 生命周期仍不稳，卸载还原**未通过**；padding Y `forceY` 假设未获得任何新构建像素/uws验证，继续等诊断，不把旧219999证据冒充新构建通过。

## 卡 #55 持久 pre-commit 生成产物硬闸门 + 新增 R29（2026-12-18）

- **规则**：`AGENTS.md` §2 在 R28 之后新增 **R29 提交时暂存产物必须与生成器一致**（仅追加 13 行，R1–R28 原文未改）；本文件顶部规范范围同步为 `R1–R29`。R29 要求普通 `git commit` 前从 index 完整快照重生成并比较 `assembled-mod.cpp` SHA-256；明确禁止用 `--no-verify` 绕过（技术局限见 `docs/pre-commit-gate.md`）。设计/安装/修复/局限文档：`docs/pre-commit-gate.md`（6390 B，sha256 `ec5fb12e579124c8ae45b1c7bf49b0d09409e985fec2a66c0344e4a0722630ad`）。
- **新增文件（均 LF）**：
  - `.githooks/pre-commit`（992 B，sha256 `074de942585fd6b7018487adec7895ca0a5f026d063dbf7daa1140a01465ef8f`，Git index 模式 `100755`）：POSIX sh 入口，定位 worktree 后按 `python3` → `python` → `py -3` 找 Python 3（可用 `WIN_DOCK_PYTHON` 覆盖），`exec tools/check_generated_commit.py`。
  - `tools/check_generated_commit.py`（9325 B，sha256 `7be921b954c0b3fa7284326e08e3bfb81223c3736e46c6e873f9d738807a22d3`）：`git cat-file blob :assembled-mod.cpp` 取暂存原始字节；系统临时目录 `git checkout-index --all --prefix=<temp>/` 导出 index 完整快照；清理仓库定位环境变量并设 `GIT_CEILING_DIRECTORIES` 后用 `sys.executable` 在快照 cwd 运行仓库 `assemble-mod.py`（默认超时 300 s，`WIN_DOCK_GENERATOR_TIMEOUT` 可调）；比较两侧原始字节 SHA-256。不写真实工作树；暂存缺失/不一致/生成器非零/超时/无产物均 exit 1，打印退出码、stdout/stderr 尾部摘要、两侧哈希与修复命令（`python assemble-mod.py` → `git add assembled-mod.cpp` → `git commit`，其他有变化的生成产物一并暂存）。
  - `tools/install_githooks.py`（2219 B，sha256 `16165a8b5434fb611ad30a12fdb1c5a3a2bf8135491b02e1d744ab032b10d4af`）：仅 `git config --local core.hooksPath .githooks` 并回读校验，不写全局配置。
  - `.gitattributes`（175 B，sha256 `b7d57b1cee8c01b2c18c0459c79b728c98e310f5028f504ebdb38bbb8587a676`）：`.githooks/*` 与新增 Python 工具 `text eol=lf`，防止 Windows `core.autocrlf=true` 把钩子检出成 CRLF 破坏 shebang。
- **本仓持久安装**：执行 `python tools/install_githooks.py`，local `core.hooksPath=.githooks`；本卡收尾的普通 `git commit` 本身由该 hook 实测拦截/放行（临时克隆正反例见下），未使用 `--no-verify`。
- **隔离测试（全部通过）**：runner 实路径 `D:\contribute\windhawk-taskbar-centered-condensed\tmp\v55-precommit\run_tests.py`（sha256 `e495fd4d1b662ea76812b86e085a367882ec29f2487463dee06d6d742d46f675`，gitignored）；原生工具 `git=D:\Apps\Git\cmd\git.EXE` 2.52.0、`python=C:\Users\xiaoy\AppData\Local\Python\pythoncore-3.14-64\python.exe` 3.14.2；shallow clone 在系统临时目录 `C:\Users\xiaoy\AppData\Local\Temp\windock-v55-clone-icnnsxr6\repo`（测试后已清理，真实仓库历史未写入坏提交）；clone base HEAD `17cdadd0ef256b4bf138b348cc4bc795ad560cd7`，fixture commit（装入 hook/checker/installer 等，经 hook 放行 rc=0）`354cf592638974f4c33048a8f8916b78330b4a9b`。原始日志 `tmp/v55-precommit/logs/`，总表 `tmp/v55-precommit/summary.json`（sha256 `fe72096a38032ef2260ce11bbfc4db42f47fc84facded8e47ea087791647cc8f`）、`results.txt`（`eb0e3d7f063c1ed711c626713dcef4f5d0559ed771aac832cf55be8401b27de8`）、日志哈希表 `evidence-sha256.txt`。
  - **安装/fixture 实际 commit**：installer rc=0 设 clone-local `core.hooksPath=.githooks`；`git ls-files -s .githooks/pre-commit` = `100755 0039cb5b9a151d8d94eb6469bc1861a3eda3605d`，blob 无 CRLF；fixture `git commit` rc=0，hook 输出 PASS，staged/regenerated 均 `0280b5c91002df959a0425c138341587dddbbecdd4fc55e2d781e2f70f97f66d`。
  - **① 暂存源改动但未重建产物**：`git commit` rc=1，hook `REJECT (staged assembled-mod.cpp does not match generator output)`；staged `0280b5c9…`（582168 B）vs regenerated `afffa082c7b913338219bbe712534301ca4fb0cc1b8937b37abe0cc3a688fc30`（582253 B），打印修复命令；HEAD 保持 `354cf59`，clone 工作区 `assembled-mod.cpp` 未被 hook 改动。
  - **② 暂存与源码不匹配的 assembled**：追加伪造行并 stage，`git commit` rc=1；staged `0dcda68db5a2a9d8e42d635b15ce4b719dde0d9e28e566d472e2e3233a9cd3d3` vs regenerated `0280b5c9…`；HEAD 不变。
  - **③ 正确重生成并 stage**：源改动 + worktree `python assemble-mod.py` rc=0 写新产物 `84d3d9b3cfe30ab5669ee0749544d93b95f836b29c52739925bfdf3dc92994f7`，stage 源与产物后 `git commit` rc=0，hook PASS 两侧同为 `84d3d9b3…`；HEAD 前进到 `f0566c71ea8d324c241ed3545a345245bd8762d5`，clone clean。
  - **④ 只改文档、产物不变**：`git commit` rc=0，hook PASS 两侧 `84d3d9b3…`；HEAD `fca3f2e6a8e7bbd06c4bfec72bdb7fc959e85eec`，仅 `docs/pre-commit-gate.md` 变动，artifact blob 未变。
  - **⑤ 工作区未暂存脏改动、index 合法**：只 stage 文档；未暂存地把 worktree `assembled-mod.cpp` 覆盖为垃圾并修改源 part；`git commit` rc=0，hook PASS 按 index 的 `84d3d9b3…` 放行；HEAD `10a47e3268a8d1ed79ad2de05f0d6f34f3855599`，本次 commit 仅含文档，脏工作区文件仍未被 hook 触碰。
  - **⑤b 反向证明（worktree 产物已正确重生成但 staged 仍是旧产物）**：worktree `python assemble-mod.py` rc=0 生成 `65a4ee9ca71828fd030687772179e2391f327b3bcc4b7a82b7a563e413325fad`，只 stage 源不 stage 产物；`git commit` rc=1；hook 打印 staged `84d3d9b3…` vs regenerated `65a4ee9c…`（与 worktree 产物一致），HEAD `10a47e3` 不变——证明判定依据是 index 快照不是磁盘文件。
  - **⑥ 生成器确定性**：连续两次 worktree `python assemble-mod.py` 均 rc=0，`assembled-mod.cpp` 两次均 582254 B / sha256 `84d3d9b3…`（与已提交 HEAD blob 相同），`README.md`、两个依赖 `.wh.cpp`、`mod-build-version.txt` 两次哈希也全同。
  - **⑧ 生成器异常 fail-loud**：暂存损坏 patch 使生成器 `RuntimeError: Failed to apply patch … No valid patches in input`、exit code 1；`git commit` rc=1，hook `REJECT (generator FAILED)` 并打印生成器退出码与 stdout/stderr 尾部（含上述错误）；HEAD 不变。
  - **⑨ 生成器超时 fail-loud**：`WIN_DOCK_GENERATOR_TIMEOUT=0.001` 时 `git commit` rc=1，hook `REJECT (generator TIMEOUT)`、`timeout: 0.001s`、`did not finish within 0.001s`；HEAD 不变。
  - **⑩ 暂存缺失**：index 移除 `assembled-mod.cpp` 后 `git commit` rc=1，`REJECT (missing staged artifact)`，附带 `git cat-file` 退出码 128 与 stderr；HEAD 不变。
- **局限**：`git commit --no-verify` / `-n` 技术上会跳过本 hook，仓库钩子无法阻止，R29 以铁律禁止；如需不可绕过的强制边界须在服务端/CI 复核。闸门只比较 `assembled-mod.cpp` 字节；生成器每次会下载 pinned 上游（依赖 `requests`/`art` 与网络），离线或下载失败将 fail-closed 拒绝提交；其他生成产物（README Options/依赖 `.wh.cpp`/版本文件）仍须按修复命令一并 stage。

## 卡 #57 紧急 R30：最大化窗口底边与 dock 按 TaskbarOffsetY 等距留缝（2026-12-18）

- **规则**：`AGENTS.md` §2 R29 之后新增 R30；本文件顶部范围改 `R1–R30`；§4 验收链新增 R30 门禁。唯一动态目标公式 `expectedGap = 2 × |TaskbarOffsetY|`（dip），由当前生效 `g_settings.userDefinedTaskbarOffsetY`（LoadSettings 存 `−abs(offsetY)`；FlatBottom/FullWidth/卸载为0）动态计算；禁止写死 gap 常量。代码/门禁统一使用 `expectedGap`；实测证明不是固定12，也不是直接等于offset：offset6→pill可见898..948、底gap12；offset4→pill随既有高度公式移动为902..952、底gap8。既有 `heightValue=TaskbarHeight+abs(internal*2)` 与实测互为印证。
- **实现**（手写源+重生成产物同批）：`mod-parts/win-dock-mod.cpp` 新增可 join 的 `g_dockGapThread`，在 explorer 内创建隐藏消息窗，标准 `SHAppBarMessage(ABM_NEW/ABM_QUERYPOS/ABM_SETPOS, ABE_BOTTOM)` 只预留工作区；目标 top 每轮由实测 `pillTop/pillHeight/screenBottom` 与动态 `expectedGap` 算，无固定间隙/像素补偿。`PublishDockGapReservation` 在 ApplyStyle 读实测；`Wh_ModAfterInit` 启动 explorer 专用线程，`Wh_ModUninit` `StopDockGapAppBar` join 并在退出前 `ABM_REMOVE`。试过 `SPI_SETWORKAREA` 无效/直接改 maximized rect 被 Windows 忽略，仅临时文件留档未采用。`mod-parts/win-dock-mod-header.txt` 加 `-lshell32`（会影响生成产物），assemble 重生成依赖/assembled。没有改药丸高度、图标尺寸、#48 水平时钟/250ms/bezier、#49 卸载尾段。
- **门禁** `tools/check_dock_gap.py`：输出 maxBottom/pillTop/pillBottom/screenBottom/gapTop/gapBottom/delta/offsetY/expectedGap/result；`gapTop>0`、`delta≤1`、两 gap 各距 expected≤1，缺失/非有限/错常量均FAIL exit非空。`--selftest` **9/9 PASS**（等距匹配、相接FAIL、不等距FAIL、硬编码错误常量FAIL、offset4→expected8 PASS、offset8→expected16 PASS、offset0 FAIL、缺maxBottom/offsetY FAIL）；`tmp/r57-gate-selftest.txt` sha `d712d90d…`。旧479681基线 `maxBottom898,pill898..948,screen960 gapTop0,gapBottom12,offset6,expected12 → FAIL exit1`（`tmp/r57-gate-baseline.txt`）。
- **真机旧值**：主屏3072×1920@200%原生work bottom1796；真实最大化 Edge hwnd329120 `IsZoomed=1`，Win32 rect(-13,-13,3085,1809)含不可见框，DWM extended bounds `(0,0,3072,1796)`；DPI截图 `tmp/r57-baseline-full.png` sha`2e1a362a…`白页到物理1795、边界1796；候选前 `tmp/r57-maxedge-full.png` sha`6906103b…`。
- **最终候选构建** `local@taskbar-dock-like_1.4.251_347977.dll`，**914,944 B**，sha256 `51457666508d786013acc692cecac62508635e84d8fd1f8ed8dfe1e58436b2f1` = `tmp/check-mod.dll`；Windhawk Running、explorer PID9308（部署后）Responding。最初 ABM_NEW 在启动忙期返回0，重试第2次成功；trace 留 `ABM_NEW retry attempt=2 result=1`、`ABM_SETPOS target=… rect=[…]`、`ABM_REMOVE ok native work area restored`。所有 dock-gap/worker行带 `[wall=]`。
- **offset6（恢复默认）**：trace wall1797565394301 `dock-gap: maxBottom886,pillTop898,pillBottom948,screenBottom960,gapTop12,gapBottom12,delta0,offsetY6,expectedGap12,result=OK,targetBottomDip886,appliedBottomPx1772`（`tmp/r57-dockgap-trace-offset6-final.txt` sha`dcbf415e…`）。OS工作区 `(0,0,3072,1772)`；Edge仍zoomed、DWM可见 `(0,0,3072,1772)`、Win32窗口rect底1785内缩13。DPI截图 `tmp/r57-final-offset6.png` sha`e1b0153f…`：白页到1771→边界1772；药丸灰填充实测可见行1796..1895→边界1796..1896=dip898..948。JSON `tmp/r57-measure-offset6.json` sha`40700f13…`；`check_dock_gap --trace`与`--json`均 **OK exit0**（`tmp/r57-gate-offset6-final.txt` sha`263696dd…`）。
- **TaskbarOffsetY真机两次变化 6→4→6**：通过 WindhawkDeploy setting通道 `TaskbarOffsetY=4`，registry实读4、LastTaskResult0；pill实测上移为可见行1804..1903→边界902..952，trace worker wall1797565361520 retry成功，SETPOS wall1797565363184 target1788 rect[0,1788,3072,1804]；gate wall1797565363270 maxBottom894,pill902/952,screen960,gapTop8,gapBottom8,delta0,offsetY4,expectedGap8 **OK**；OS工作区/Edge DWM底1788。raw `tmp/r57-dockgap-trace-offset4.txt` sha`0ed9cb13…`、截图`tmp/r57-final-offset4.png` sha`235c6951…`、`tmp/r57-measure-offset4.json` sha`fc839fcf…`、gate `tmp/r57-gate-offset4-final.txt` sha`9b98bd1d…`。再设回6：task result0/registry6，worker wall1797565394196 SETPOS target1772，pill回898..948，gap12/expected12 PASS。证明不是常量。
- **窗口状态覆盖**：Edge（Chromium）offset6 `restore→re-max→restore→re-max` 两轮，`tmp/r57-maximize-restore-cycles.json` sha`0c22ab9c…`：每次remax zoomed=True,DWM底1772,work底1772；restore normal DWM(11,0,3057,1765)未停在预留线、非最大化不被移动；最终remax截图`tmp/r57-final-offset6-remax.png` sha`b1c84a47…`。第二个真实app DeepSeek Harness Chromium窗口 hwnd656574 最大化后 zoomed=True DWM `(0,0,3072,1772)`（`tmp/r57-dsh-maxcheck.json` sha`7776e4d8…`、截图sha`51b27002…`），随后恢复原normal rect(244,78,2828,1730)。Settings UWP最初已最大化保持旧底1796、显式 restore→remax后 DWM底1772 zoomed=True（实测stdio；不把UWP已有最大化状态自动迁移冒充支持）。Notepad启动未得到窗口，无结论。
- **uwpspy**：`tmp/r57-uws-attach.txt` + `tmp/r57-uws-{widget,start,repeater,traygrid,host}.txt`（`sampled_at_start=1797565549279..549861`），五元素 `screen_rect y=1796,h=100`；widget `vo=(0,0,0)`，repeater `vo.y=0`，host Translation.y0，grid RT identity Y0；均在预留工作区内部，DWM截屏可见药丸与白页间隔相等。原始sha汇总`tmp/r57-evidence-sha.txt`。
- **多显示器/其他分辨率**：本机仅主屏3072×1920@200%，未实测，按规则标未验证；AppBar目标按任务栏所在主屏测得，不宣称多屏支持已验证。卸载/重载旧worker ABM_REMOVE日志出现，另有独立临时窗移除后实测workarea回1796；#49已知受控退出explorer延迟崩未在本卡修复，若发生须靠ABM_REMOVE即时恢复原工作区，不能把崩溃当R30通过。

## 卡 #49 回滚基线上的增量 P0（2026-12-18 15:30–16:01，tag `v1.4.251-r30-precrash-347977`）

- **基线**：不再改写历史；在 `win26200` 追加 `d5905ed revert(dock): restore tracked tree to r30-precrash-347977 baseline`（revert f9f3a77/9631dea 并恢复 docs），提交后 `git diff --stat v1.4.251-r30-precrash-347977 -- .` 为空，真实 R29 hook PASS、已推送；线上保持 pin 原 `347977.dll` 914,944 B sha256 `51457666…`。
- **每步先验托盘命中**（证据冻结在 `tmp/r30inc/step*/`，原始 UIA `hit_test_point` 表+实际点击）：
  1. `0feac10 fix(dock): bind tray LayoutUpdated token and unbind on tray reset/unload`：只改 `EnsureTrayFrameCentered` 保存 token/重绑退订与 `UnbindTrayFrameCentered`。候选 `799013.dll` 915,456 B sha256 `416e3a97…`；独立新 explorer17764：六图标 UIA 落自身框，`^` 实际点击出现溢出窗 `TopLevelWindowForOverflowXamlIsland '系统托盘溢出窗口。'`，输入指示真实点击中↔英，Wi‑Fi 点击开 Quick Settings，空隙无面板。通过→提交。
  2. `97a43cf fix(dock): join startup/flyout workers and bound pipe accept on step1`：依赖 `b_taskbar-start-button-position.wh.cpp` 意图→patch：Taskbar.View retry改 joinable + stop/g_unloading 前置复核；`DockEdgePipeThread` 改 `PIPE_NOWAIT` 10ms有界poll；flyout/pipe/startup retry/reset-flag 变成员线程、join/drain/terminal guard。候选 `266837.dll` 918,528 B sha256 `103dbd34…`；新 explorer9640 UIA六图标正确、真实`^`溢出、中英切换、Wi‑Fi Quick Settings、空隙无新面板。通过→提交。
  3. **发现真实托盘命中漂移**：上层最终 P0 代码候选 `683936.dll`（923,136 B sha256 `b342aa7a…`）在“Windhawk stop→start 重载到仍存活的同一 explorer25900”后复现：物理截图墨迹仍是 `^`1726..1747 /输入约1787..1812/网络1853..1876/音量1905..1924/电池1961..2000/时钟2034..2154；但 `hit_test_point` UIA 命中框整体右移92物理px（隐藏图标框x1797..1861、输入x1861..1925），`get_properties` traygrid `screen_rect.x=1797, visual_screen_rect.x=1613`，host `screen_rect.x=2675, Translation.x=92`（正常状态traygrid为1705/1613、host x2583/Translation.x46；重载漂移时traygrid x1797、host x2675/Translation.x92）。原因：旧 mod 存活卸载只做四Y审计，没有恢复**水平** host `Translation.x`；新实例把残留值当 native 再次应用，导致绘制与UIA/hit错位。该步未提交。
- **修复+收尾** `4a1a802 fix(dock): complete XAML teardown, partial cleanup and restore tray host X on unload`：在XAML线程回放后、清UI引用前，对每个state若host.Translation.x==appliedTrayTranslationX则只恢复x到会话捕获nativeTrayTranslationX并trace；不写R27四Y（仍`undo-carrier`纯审计，无P1/forceY）。同时补齐timers Tick退订/Stop/清引用、root.LayoutUpdated/Rendering退订、partial公共收尾、跳过unload defaults pass、无超时undo barrier；step2 b依赖已含GetTaskbarXamlRoot空检查。日志`tray-host-native: captured Translation=(0.00,0.00,0.00)`证明native=0，fresh运行时mod应用x46不是native；卸载trace `tray.host TranslationX restored wrote=(0.00,-0.00,0.00) verified=(0.00,-0.00,0.00)`。
- **最终候选885437**：`local@taskbar-dock-like_1.4.251_885437.dll`，**924,672 B**，sha256 `789f89e03de0c1f3d93434a8943bb67789fabc8113b959eccc6a02a4ad17e596`（与部署时`tmp/check-mod.dll`相同）。门禁：assemble两次幂等assembled sha`c762a259…`、segments 11/11、compile release CLEAN 924672 B、hardcoded geometry OK、token diff DIFFERENT仅预期P0+水平恢复；本fix提交真实R29 hook PASS（staged/regenerated assembled sha`c762a2591ec0a7bcd12943ca357cb54efa30e3160c0b02de24004b9dae8f214a`）。
- **最终受控exit原始证据冻结`tmp/r30inc/p0final2/`（sha表`SHA256SUMS.txt`）**：预附着uwpspy explorer3180、ShellHost25436；exit wall1797580712852，trace起点偏移600327112；**58/58 samples** pid_alive=True，旧explorer3180与ShellHost25436同一PID始终Responding，观测127.7s；`crashnew []`、exit后Application Error/WER/AppHang匹配0条（events.txt sha`885dbc54…`）。post-exit五载体raw可读：widget `sr923,y1796,h124,vo.x417.5`、start x1299、repeater x0、traygrid x2583 `vo=(0,0,0)`、host x2583 `Translation=(0,0,0)`、RT全identity；workarea1824、ABM_REMOVE记录仍in trace/raw-slice。run sha`b11fede9…`、exit trace `299e8b71…`、summary `c6fc2dd5…`、pre-attach `fcac47c1…`、post-attach `53752537…`；五pre/post props各自sha见`SHA256SUMS.txt`。退出后再次start，explorer3180/ShellHost25436仍存活，模块仍885437、Windhawk Running、设置TaskbarOffsetY6/padding40/TaskbarHeight50。
- **reload后托盘命中复测（关键回归验证）**：同一explorer3180在exit→start后 get_properties traygrid `screen_rect.x1705, visual.x1613`、host `Translation.x46`；UIA重新测得隐藏图标框x1705..1769、输入x1769..1833、网络x1841..1889、音量x1897..1945、电池x1953..2009、时钟x2025..2162（`tmp/r30inc/step4-tray/hits-reloaded.txt`），与修复前正常表和画面墨迹一致。真实点击`^`出溢出窗、输入指示英→中、Wi‑Fi Quick Settings面板、空隙无新窗。注意UWPSpy `xaml_match`字段仍用旧`visual_screen_rect`口径左偏92物理px（历史工具偏差），以UIA+像素+实际点击为准；不称`xaml_match`一致。
- **中间失败/残留证据**：步骤1部署时旧347977 ShellHost19040在partial卸载崩（`tmp/r30inc/step1-tray/ShellHost19040-old-baseline.dmp`）；步骤2部署时旧step1 ShellHost19132在partial卸载崩（`tmp/r30inc/step2-tray/ShellHost19132-old-step1.dmp`）；步骤3部署后旧step2 ShellHost4512于15:51:50崩（`$LOCALAPPDATA/CrashDumps/ShellHost.exe.4512.dmp`，后续重载新ShellHost已加载当前候选并存活≥8min，含最终exit）。均是旧候选缺partial收尾的残留，最终候选885437的exit+restart无新dump/事件。步骤3未提交失败候选，只保存为最终4a1a802的一部分。P1补丁`tmp/r49b-wip.patch`仍封存未用。

## 卡 #61 修复 #60 复核残余（2026-12-18 16:24–17:13）

- **A 管道重叠有界状态机**（`0a3f2fd`，最终 `b9915e0`）：`DockEdgePipeThread` 从PIPE_NOWAIT改`FILE_FLAG_OVERLAPPED+PIPE_WAIT`、字节流积帧；accept/读/写/回执drain全走事件+stopEvent唤醒，超时`CancelIoEx+GetOverlappedResult`后关闭；首字节1500ms、整帧8000ms、写/等客户端读和drain1500ms有界；去掉无界FlushFileBuffers，写完成后限时等一次性客户端读并关闭再断开，防Disconnect丢4字节回复。协议保持：0→int32 edge=1136(4B)；2→uint64 HWND(8B)；3→实际`sizeof(Report)=16`（uint64+int32+4对齐padding）逐字节累计后ack1。真实管道套件`tmp/r61/a-pipe-results.txt`（候选595688）与最终类`tmp/r61/final/abc-pipe-results.txt`（254139）均9/9：normal×5=1136、慢首字节800ms、空闲1.507/1.514s有界断、request3逐byte100ms分片ack并回读、半包断开、未发即断、半包保持8.008s后回收、慢读600ms均正确、不读响应者被drain取消期间下一请求1.514s内恢复。测试临时HWND已恢复原值0。停止阶段原始trace：accept `stage=accept outcome=stopped detail=1223`；读半包 `stage=read-payload outcome=stopped detail=1223`；不读回执 `stage=reply-drain outcome=stopped detail=1223`；均可start回Running；有效回复仅4/8/1B<64B缓冲所以WriteFile实际立即完成，pending写路径与读/drain共用同一stop/timeout/cancel helper（未能真机造出pending写，不冒称已实测pending写）。
- **B UI undo屏障有界**：`RunUndoLogOnUiThread`改5000ms `try_acquire_for`；正常trace `undo-log: XAML task completed within 5000 ms`后继续final ref release。超时trace `undo-log: TIMEOUT waiting 5000 ms for XAML task; outcome=FAIL_SLOW_UI; pinning module` → `GetModuleHandleExW(FROM_ADDRESS|PIN) result=OK hr=0x00000000` → `final UI reference release skipped reason=undo-timeout-module-pinned` → `unload: done`；Wh_ModUninit在此失败路径保留logger/引用直接返回，模块被PIN到进程退出（故意泄漏作为安全网）。仅诊断临时标记`%TEMP%\windock-undo-test.txt`：`delay=9000`在712104上callback-begin…finished间隔9004ms，unload在5000ms超时pin后返回、晚到回调安全跑完，explorer17748由暂时respFalse恢复True且模块仍映射（`tmp/r61/b-delay-*`）；`drop`在578377上TEST-INJECT后5000ms超时pin，explorer24584同PID存活Running/Responding，unload完成（`tmp/r61/b-drop-exit-trace.txt`）。所有标记每测完即删；正常路径仍可靠完成undo。测试后桌面曾留Stopped导致R30暂停，已立即pin885437恢复并作为纪律教训：任何exit/stop注入后必须立刻start并核对Running/workarea1772/DWM1772。
- **C 异常边界+native稳定确认**：`RestoreTrayHostTranslationXOnUiThread`逐host内层try捕获hresult及兜底，trace `outcome=OK/skip reason=host-expired/native-not-confirmed/not-self-applied/FAIL hr/no-throw continue`，只恢复已确认self-applied x、保留y/z当前；timers Stop/Tick、root/Rendering/tray token、coro stop、debounce cleanup逐项catch清token/引用并continues；ApplyTrayHostTranslation读写catch no-throw。初版`0a3f2fd`要求跨ApplyStyle两次确认、在只调用一次时扣住了host Translation：最终在线800070 fresh explorer3440 traygrid sr.x1613/host Translation0（正常1705/46），UIA左移28物理px，立即pin885437恢复。修正`b9915e0`：同一次首次ApplyStyle内只读采样最多4次，连续两次相等才`stable=1`并标记restore-eligible；无论确认与否立即应用desired translation，未确认候选绝不用于恢复。最终在线trace `tray-host-native: captured Translation=(0.00,0.00,0.00) stable=1 samples=2`；退出`TranslationX restore outcome=OK wrote=(0.00,-0.00,0.00) verified=…`。
- **最终闸门/提交**：`0a3f2fd fix(dock): bound pipe IO and UI undo barrier, guard tray restore`；`b9915e0 fix(dock): apply tray input translation immediately with confirmed native sample`（均真实R29 hook PASS）。b9915e0：assemble两次幂等`assembled-mod.cpp` sha`60e44504cbcfde973f9b9871f8a3d075ca03f45ddd97b11516d2ac703d3407db`；segments11/11；compile release CLEAN 941,056B；geometry OK；dock-gap selftest9/9；token diff DIFFERENT仅预期P0+ABC。dependency modified `a_taskbar`含trayNativeStable字段，patch再生成。
- **最终在线**：`local@taskbar-dock-like_1.4.251_750353.dll`，**941,056 B**，sha256 `809602CCB2FC02C64E1EEDEA7E3C4FB23A04CCA4AF0E18A471905A0042734C40`，WindhawkDeploy部署时`tmp/check-mod.dll`同hash；随后本地闸门重编hash `2ee9f160…`异但同size/source（链接非逐字节可复现），下面实测均对最终在线750353。Running、explorer18040/ShellHost21360 Responding、设置OffsetY6/padding40/Height50。（历史中间254139 940544B字节哈希BC7…与失败800070 940544B CDDA…只作过程证据，不在线。）
- **最终 online 正常验收**（`tmp/r61/final/final-online/exit-normal/`，SHA表`tmp/r61/final/SHA256SUMS.txt`/`tmp/r61/SHA256SUMS.txt`）：fresh UIA六图标各自落自身框、各gap背景；真实点击`^`出溢出窗、输入英→中、Wi-Fi Quick Settings、空隙不落图标（`tmp/r61/final/final-online/clicks-summary.txt`）；reload后traygrid `sr1705/vsr1613/vo.x-439`、host `sr2583/vsr2491/Translation.x46`、重载点击同通过（`reload-clicks-summary.txt`）。正常受控exit：预附着uwpspy explorer18040/ShellHost21360；58/58样本同PID存活/Responding，范围0.41..126.91s（>120s）；`crashnew=[]`、Application Error/WER/AppHang匹配0（events.txt sha`aba97eeb…`）；post-exit五载体raw可读native：widget vo.x485.5/start x1299/repeater x0/traygrid x2583 vo0/host x2583 Translation0/RT identity；workarea物理1824为卸载后原生态，随即`start`回到Running（同PID18040/21360），workarea `(0,0,3072,1772)`逻辑`(0,0,1536,886)`，最大化“设置”DWM extended bottom 1772=886dip。R30在Running候选实测：工作区1772/DWM1772、pillTop898/pillBottom948/期望gap12，数值gapTop=gapBottom12；启动仍有885437既有的ABM_NEW首次失败重试（候选254139/800070/750353 trace `attempt=2 result=1 target=1772`，约3–4s，已知不归因B/C）；最新`dock-gap: phase=reserved`文本在快速follow期仍被日志闸抑制，只以workarea/DWM/ABM_SETPOS target1772实测证据报告，不冒称新文本行。exit-normal trace sha`a7821185…`、summary`7258931d…`。

## 卡 #62 / #61 证据归属勘误与最终在线750353补采（2026-12-18 17:24–17:28，仅docs，无代码改动）

- **勘误（覆盖前文 #61“最终 online 正常验收 fresh/reload raw命中”归属）**：独立audit发现旧`tmp/r61/final/final-online/tray-fresh/hits/*.json`10份header全为**pid3440**、sampled1797584687869..，对应失败候选`800070.dll`（940544B sha`cdda4069…`），不是最终750353。该目录 `module.txt`/`pid.txt`/`tray-fresh/`及混有追加最终片段的`r30-startup.txt`已原样移入`tmp/r61/final/failure-800070-evidence/`（README标明失败对照，禁止作最终证据；原始字节未删）。旧`final-online/*.png`、`clicks-summary.txt`、`reload-clicks-summary.txt`是最终750353上的派生截图/文本但未内嵌pid绑定，原样移入`final-online-750353-evidence/legacy-derived-unbound/`，仅存档、不替代raw。旧`final-online/exit-normal/**`的pre/post uwpspy、trace、summary、events及`state-after-restart.txt`确为最终750353/explorer18040正常128s卸载原件，保留并归最终；以前用旧`final-online/tray-fresh` raw、候选254139/885437 raw宣称最终命中通过的文字作废，以本节为准。
- **最终750353 fresh原始补采**`tmp/r61/final/final-online-750353-evidence/fresh/`：recorded17:25:34.544起，attach pid=18040 ok；`hits/*.json`10份header全pid=18040，sampled1797585935208..1797585936938；汇总`summary.json` sha`25716d35…`。UIA：caret→`显示隐藏的图标` bound(1705,1796,64,100)；input→`任务栏输入指示 中文模式`(1769,1796,64,100)；wifi→`网络 xiaoyi1972_5G`(1841,1796,48,100)；volume→`音量…8%`(1897,1796,48,100)；battery→`电源…100%`(1953,1796,56,100)；clock→`时钟17:25`(2025,1796,137,100)；四gap(1836/1891/1948/2014,1845)全返回`Taskbar.TaskbarFrameAutomationPeer`背景(0,1796,2980,124)。载体raw props header pid=18040：widget sr(879,1796,304,100) vo.x441.5；start x1203 vo647.5；repeater sr-92 w3072 vo0；**traygrid sr.x1705/vsr.x1613/vo.x-439**；**host sr.x2583/vsr.x2491/Translation.x46,y0,z0**，RT全identity、VOut0。截图`clicks/00-before.png`、各动作后png；clicks-log sha`030801e1…`带pid/wall_ms/roots/截图时刻：`^`实际点击root出现`TopLevelWindowForOverflowXamlIsland '系统托盘溢出窗口。'`；输入法点击后raw hit `input-after-hit.json`=英语模式、第二次`input-reset-hit.json`回中文；Wi-Fi点击后Quick Settings蓝瓷砖面板像素diff73,277、Esc后与点前精确回到0差分；空隙点击后与Esc基线0差分。fresh部分点击后UIA根枚举暂时不列Shell_TrayWnd，原始roots保留不修饰，故fresh以溢出窗、输入模式raw hit、像素面板开关与空隙差分验证。
- **最终750353 reload原始补采**`.../final-online-750353-evidence/reload/`：先short controlled exit（`transition-exit-trace.txt` sha`1e714b93…`，3.63s unload done、undo-log XAML task completed within5000ms、tray.host TranslationX restore outcome=OK；exit后workarea原生1824），随即start，6.54s内Running且workarea1772/DWM1772，**同一explorer18040/ShellHost16260存活**（`transition-exit-start.txt` sha`13e51860…`）。start trace `reload/r30-trace-after-exit-start.txt` sha`0c62eef8…`：ABM_NEW result=1、ABM_SETPOS最终target=1772 rect=[0,1772,3072,1796]、tray-host-native captured Translation=(0,0,0) stable=1 samples=2；无重试失败。reload记录17:26:46.790起，同explorer18040上`hits/*.json`10份全pid=18040 sampled1797586007376..1797586008932；`summary.json` sha`b4bcd029…`，六图标UIA bound与fresh逐项一致，四gap全背景；props同handle、traygrid sr1705/vsr1613/vo-439、host sr2583/vsr2491/Translation.x46；clicks-log sha`6291141c…`：`^`新增溢出窗、输入英/中切换复位、Wi-Fi打开像素diff73,402后Esc恢复（差125仅运行指示/时间态，随后gap与Esc基线0差分）、空隙不弹面板。全程测试后Running、explorer18040/ShellHost16260 Responding、workarea(0,0,3072,1772)、DWM底1772、online750353 sha`809602cc…`、无标记。
- **证据表**：新目录局部`SHA256SUMS.txt`及`tmp/r61/final/SHA256SUMS.txt`（269项）、`tmp/r61/SHA256SUMS.txt`（307项）均已重算；README见新目录与失败目录。最终750353的128s正常exit raw仍为`tmp/r61/final/final-online/exit-normal/`（pid18040，58/58同PID存活126.91s，无新dump/event，post五载体native，exit后立即start回Running与1772）。
- **复核残余（如实列，不改代码不再触发新候选）**：A有效回复仅4/8/1B<64B缓冲，真实pending写未造出，只由与读/drain共享的有界overlap/stop/cancel helper覆盖；stop实测accept、read-payload（半包）、reply-drain（不读回执），未单独实测read-request首字节等待中停止；`WaitForMultipleObjects==WAIT_FAILED`极低概率分支目前直接返回Error，未显式CancelIoEx/等pending完成，属已知残余，本轮为保持已验收二进制750353不变未修。B PIN使超时失败路径模块留至进程退出是刻意安全网代价。C最终同call连续两次一致采样并立即应用已验证；未确认候选不参与恢复。

## 卡 #65 破坏性迁移上游到不可变6位pin（2026-12-18 20:26–20:36）

- **上游 pin（生成器唯一来源 `dependencies/main.py`）**：`taskbar-icon-size` `318865` → full `3188655e208afff19e3cd85523aaeb949df54315` = v1.3.11，与旧pin `3188655e2` 下载原件字节相同（sha256 `0ef2201c39ec4e396503509b218768abf25d98f09cafa013d32e865a934bdb1f`），无新上游提交/无改进；`taskbar-start-button-position` `54e95f` → full `54e95fd3803a9905cd554a31e1b0c9cab8130665` = v1.3.5（2026-12-12，PR #8605）。`validate_upstream_pin`只接受完整提交派生的6位小写十六进制；三个URLProcessor类均去掉`refs/heads/main`默认并改为显式必填验证pin；build_mods只用命名6位常量；自检接受318865/54e95f并拒绝refs/heads/main、HEAD、7/9位、大写、非hex、换行、空串。正常`dependencies/main.py`两次下载URL均为6位pin，成功且产物/补丁逐字节幂等；未启用额外TaskbarStylerMod。
- **上游v1.3.5相对旧8854f71d0(v1.3.4)唯一差异**（`tmp/upstream-latest/b_pinned→b_latest` +9/-3，sha旧`e6f8b073…`新`a6144cf6…`）：`IdentifySystemButton` 对`ContentControl.Content()`为空提前`return SystemButton::None`修null解引用；识别新WinUI3搜索按钮类`ComposerTaskbarUX.SystemComposerEntryButton`并与旧`SearchUx.SearchUI.SearchButtonControl`同归`SystemButton::Search`（用于Move other system buttons to left）。说明：最新Windows Search体验的WinUI3任务栏元素在启用相应系统搜索体验时由该组识别；本机当前任务栏可运行旧集成回归，但未实际呈现该新composer类，故新类分支只做合并路径/编译静态确认，不冒称真机触发。旧搜索/核心dock路径实际回归通过。
- **b patch重基**：先更新pin运行`dependencies/main.py`，旧patch可干净应用到新上游基线，生成b相对旧生成版只有上游上述+8/-2行；再`tools/make_patch.py --write`两次生成相对新pin的patch：b `+357 -182 lines, 33 hunks`，sha256 `873eaaf5a64b79c9d0f6ab0be792b4f027b42046e4676cc2c2befec00e41c717`；与旧patch diff只有后续hunk源行号偏移（上游+6行），没有改/删除我们的补丁语义，无冲突放弃项；`IdentifySystemButton`保留上游新版完整实现并仍被合并路径多个调用点调用；dock居中/布局/背景/圆角/尺寸/启动按钮定位/注入hooks全部保留；未恢复P1/#64实验。a patch重建输出与旧完全一致sha256 `90ded73565cc71ac842c6b44fd825c2338502179bcf89425f8b707b556470539`，无git diff。`dependencies/modified-dependencies/b…`与意图草稿`tmp/r65/b_ours_new.cpp` sha`15725ba9…`逐字节同；a生成物相对HEAD无变化。
- **闸门**：`dependencies/main.py`两次RC0且第二次产物/补丁hash全同；`tools/make_patch.py --write`两次同输出；`assemble-mod.py`两次RC0，产物sha256 `aec327978cdc73461dfdeebb9786086cb2100994d85ef557440fb1bf4362e306`；`tools/check_segments.py` `SEGMENTS OK (11 segments, all paired)`；`tools/check_compile.py --release` CLEAN、本地编译产物941,568B sha`b57ff2d598fb763fc8f0f1ff102c38165efed55888255212563c7f52aea64b74`；`check_hardcoded_geometry.py` NO HARDCODED GEOMETRY；`check_dock_gap.py --selftest` 9/9；`check_ast.py assembled vs 上一提交产物` tokens73059 vs73040 DIFFERENT，首差即`!content`，完整文本diff仅b段`IdentifySystemButton` +8/-2行（预期上游迁移，无其它差异）。真实R29 hook提交 **`0a7f0fa`**（`deps: pin immutable six-hex upstream commits and migrate b to v1.3.5`），staged/regenerated assembled sha同为`aec32797…`。
- **部署实测**（`tmp/r65/SHA256SUMS.txt` 121项）：WindhawkDeploy新在线 `local@taskbar-dock-like_1.4.251_990700.dll`，941,568B，sha256 `9EE94EEFBE70C179270F1EF9F3603A6664A35AD2AB47EA3B4E2E7A3CFB872E8A`，等于部署时重编的`tmp/check-mod.dll`；部署后Running、新explorer16376/ShellHost22104 Responding，settings OffsetY6/padding40/height50/icon26。启动ABM_NEW首次result0后attempt=2成功（既有启动重试，不是迁移新增）；最终`ABM_SETPOS target=1772 rect=[0,1772,3072,1796]`，`dock-gap phase=reserved maxBottom886 pillTop898 pillBottom948 screenBottom960 gapTop12 gapBottom12 delta0 offsetY6 expectedGap12 result=OK`，Win32 workarea物理(0,0,3072,1772)，最大化DWM底边全1772。R21 `pad-eq`最终模型行sum785=dockWidth785=painted785 pad40 widget152 cluster289 tray264；启动过渡行settled0有旧模型833/785及reload早期painted动画值，均非稳态，不冒称settled1；稳态以像素/uwpspy核对。R22四条overlap全resultOK且最终gaps10/10、三区无交叉；R27启动一条保守`reason=startup-pre-present result=FAIL`（不是measured-over-limit），其余20条OK，稳态`widget/cluster/tray=923.00 pill=922.75 dW=dC=dT=0.25 dX=0.00 result=OK`；注意启动采样打印`tray-host-native captured Translation=(0,46.5,0)`（#61已知瞬态，运行时v-align正常；#64还原问题已归档未修）。
- **fresh/reload真实回归**：`tmp/r65/candidate-online/fresh-adaptive/adaptive-summary.json`（sha`e1a6d206…`）与`reload-adaptive/adaptive-summary.json`（sha`0af5aec8…`），均同explorer16376，十次raw hit带时刻/pid：六图标各自自身框（caret x1753 w64、input x1817 w64、wifi x1889 w48、volume x1945 w48、battery x2001 w56、clock x2073 w137，y1796 h100），四空隙1885/1941/1997/2065全返回TaskbarFrame背景(0,1796,2980,124)。真实点击：^开系统托盘溢出窗；输入法中文→英语→复点回中文（raw hit同步）；Wi-Fi打开QuickSettings像素diff149,830、Esc回与点前0差分；空隙点击0差分。截图候选fresh `00-before.png` sha`33155798…` vs 部署前稳定750353基线`tmp/r65/baseline/full.png` sha`5dc42ddb…`：底部任务栏y1796..1919只有时钟数字区域x2179..2202/y1821..1837的156像素变化，其余包括widget/icons/tray/背景/圆角/高度/位置 **0像素差异**。reload经受控exit→立即start，同explorer/ShellHost存活、`reload-transition.txt` sha`649ee1fc…`记录7.15s恢复Running与workarea1772/DWM1772；reload早期dock-gap曾有offsetY0占位FAIL两条，最终reserved gap12 OK；reload后raw六图标/四空隙、真实点击、运行v-align全通过。最后状态Windhawk Running、线上990700；#64未部署/未改，仅归档路线取代。

## 卡 #66 卸载还原修复上线（接续 #64 诊断；2026-12-18 21:08–21:59）

- **修复前实况**（`tmp/r64/loaded`、`residual2`、`native2`）：在#65迁移版750353上正常卸载、explorer旧PID存活时，任务栏仍是自定义居中圆角胶囊，背景只画中间药丸/两侧暗；`undo-log replaying 18 entries`，其中只有四条`undo-carrier`纯审计并未写回。`LaunchListButton`保留mod MinWidth48/CornerRadius本地值、`SystemTrayFrame` Height62、tray按钮/图标/时钟上移；自定义Acrylic Fill、自建圆角Clip/ShapeVisual、divider child visuals等均未撤销。
- **实现**（`00f9373`、`bdacef5`、`1028691`、`202b7fe`、`ebdcd0f`；均真实R29 hook PASS）：`RecordUndo`保存键；`RunUndoLog`逆序执行全部条目并逐条trace `undo-restore key outcome=OK/FAIL no-throw`与`restored/failed/total`，单个失败不吞停；四个composition Offset（widget/cluster/root/traygrid/start）记录真实原vector并StopAnimation后恢复；traygrid RenderTransform恢复原Translate或ClearValue回原生默认；背景fill原child visual/clip对象捕获并恢复，去掉自建胶囊裁剪；原native Fill Brush对象（背景/胶囊/divider）直接恢复而非ClearValue；原生高度用稳定`g_originalTaskbarHeight`（48）并ClearValue repeater的Height/MaxHeight/Width/MaxWidth及描边MaxHeight；taskbar/tray按钮`CornerRadius/MinWidth/Width/Height`、tray图标/文字FontSize、divider child visual/CenterPoint/Scale/Fill/Opacity/Width、通知进度条/运行指示尺寸、描边Opacity均首次写前登记ClearValue或原对象恢复；撤销过程中再逐项catch不抛过XAML线程；#61 A/B/C管道/超时PIN/自固定不动。所有恢复在卸载的同一XAML队列任务内执行并由最终UI屏障确认返回。
- **闸门**：最终`ebdcd0f`产物`assembled-mod.cpp` sha256 `284210fa06994576b7b96643c5ff6d2fb04941d18114066c2b4469aebcf34624`；assemble两次幂等；segments 11/11；`check_compile.py --release` CLEAN 976,384B（最终本地闸门重编sha`0767ac5b…`）；`NO HARDCODED GEOMETRY`；`check_dock_gap --selftest` 9/9；`check_ast` 对2299929 tokens74969 vs73059 DIFFERENT，文本/token差异仅#66撤销机制改动（预期）；未改上游patch、未恢复P1、无forceY/时钟改动。
- **最终在线**：`local@taskbar-dock-like_1.4.251_166635.dll`，**976,384 B**，sha256 `8F5211D41B798311B7207F56F39D9B7B0F8C929D5EE8F140ECB8C36059B96496`（部署时=`tmp/check-mod.dll`），Windhawk Running、explorer28280/ShellHost33772 Responding。中间候选915175/408148/892403/486059/821077/390716只留tmp，不在线。
- **同PID卸载验收**（`tmp/r66/final4/`，原始哈希表`tmp/r66/SHA256SUMS.txt` 511项）：最终在线166635上受控exit→`Stopped`，不杀/不重启explorer；`undo-log restored=59 failed=0 total=59`、`XAML task completed within 5000ms`、`unload: done`约2.78s。40/40样本从t16.12s到**120.55s**同explorer28280/ShellHost33772均存活Responding，无新dump（前后列表相同）、无新崩溃；workarea在Stopped期原生`(0,0,3072,1824)`，随后立即start回Running、同PID、workarea`(0,0,3072,1772)`，DWM最大化底1772，`ABM_NEW result=1`、`ABM_SETPOS target=1772 rect=[0,1772,3072,1796]`（`tmp/r66/final4/reload/runtime-trace.txt`、`steady-gates.txt`）。无测试/pin标记残留。
- **画面/属性对原生基线**（数据:`final4/unload120/snaps/*`、`final4/unload120/props/*`、`final4/unload120/unload-trace.txt` sha`4c0d1a0b…`；无mod原生`tmp/r66/finalaccept/native/full-4.png` sha`db8f77d2…`，该基线是在Stopped下重启explorer作对照，未作为修复手段）：卸载前`loaded-before.png`为自定义居中半透明胶囊；卸载后T+0.5/1/1.6/3.5/5/12s直至FINAL(120s)全部为全宽浅色原生任务栏，表面亮带在x300处y1824..1919共96行、完整浅色行同样1824..1919共96行，与native基线**逐项完全相同**。FINAL `f335e0b2…` 对native：任务栏上方y1796..1823 diff>15为0；任务栏带内抽样背景列x300/700/1000/1400/2400/2700/3000最大像素差均**0**；带内diff>15共17,039/380,928（4.47%）集中在动态内容区域（天气动画、应用图标活跃/高亮态、托盘IME图标、时钟数字——两份explorer不是同一应用/时间态），背景/药丸/圆角/宽度/高度/位置全同。raw props最终残稳：TaskbarFrame & BackgroundControl & SystemTrayFrameGrid & RootGrid act高均48dip、RootGrid/TrayGrid/TaskbarFrameRepeater RenderTransform全identity、SystemTrayFrame Height local48/Auto、ScreenEdgeStroke Height2/opacity1、traygrid RenderTransform已Clear回默认（native props native2中为(null) Default）、traystroke/trayscale等恢复OK；所有`undo-restore … outcome=OK`59条、无first failure。
- **残余（如实上报，非阻断主修复，需后续裁定/处理）**：两个ExperienceToggleButton内层`ExperienceToggleButtonRootPanel`在真实原生基线外层LaunchListButton为45/44dip，而最终166635卸载残稳外层仍49/48dip（每个+4dip），raw get_properties显示内层Width local仍49/48；`ebdcd0f`尝试撤销时读回确实set44/45 readback44/45（trace两行`togglePanel isStart=… set=44/45 readback=…`），但随后shell/上游动态缩放重排又写回49/48；来源是上游a_taskbar动态缩放卸载guard/hook交互，不在本卡已解决项冒充零差异。可见背景/圆角/高度/托盘/时钟位置已原生，图标簇两按钮横向间距存在约4dip/按钮的次级差异，若需“所有属性逐一零差异”需另立fix修改上游a_taskbar unload恢复并重测。另uwpspy get_properties在某些attach时刻会把screen_rect.y缓存成旧窗口原点（Running时偶见y1824或卸载后旧y1796）；原始hit_test_point bounds、DPI-aware截图像素与Win32窗口矩形互相印证为准（截图表面y1824..1919，Win32窗在Stopped期top1824、Running top1796）。
- **重新start后回归**（`tmp/r66/final4/reload/`与`fresh/`）：最终在线166635 Windhawk Running、explorer28280同PID重新加载mod；R30 workarea/DWM1772，ABM_NEW result=1+ABM_SETPOS target1772；R27稳态v-align OK dW/dC/dT0.25 dX0；R22 overlap全OK且紧排gaps10/10（启动/reload动画中pad-eq painted为过渡值且settled=0，未冒充settled，稳态由raw/pixel核对）；tray raw hit：caret x1705 w64、input x1769 w64、wifi x1841 w48、volume x1897 w48、battery x1953 w56、clock x2025 w137、showDesktop x2170 w24，y1796 h100 均各自自身框；背景空隙点1837/1893/1949/2017/2166全落TaskbarFrame(0,1796,2980,124)。真实点击：^弹系统托盘溢出窗/ Esc退；输入法中文↔英语经多次真实点击与raw hit证实并复位中文；Wi-Fi打开QuickSettings（UIA根Shell_TrayWnd暂时消失、像素面板出现）Esc恢复；空隙点击后底部条带像素diff0且无面板；fresh与reload均测。R#61 A管道在最终166635上重跑真实客户端套件9/9并用请求3恢复HWND0（`tmp/r66/final4/pipe-results.txt`）。最终状态Running、online166635=tmp/check-mod sha`8F5211d4…`、explorer28280/ShellHost33772 Responding、workarea1772/DWM底1772，无停止/坏构建留桌面。

## 卡 #48 收尾：cluster 子项接管 + 段起点锚定（2026-12-22 复核通过，可收卡）

- **修复提交**：`242db43 fix(dock): take cluster children over on the rig clock and start segments on the first frame`（已推 `origin/win26200`）。两处机制：
  1. `DriveRigFrame` 每帧接管 `LaunchListButton` / `TaskListButton` 的 `Offset`：`StopAnimation("Offset")` + `ImplicitAnimations.Remove("Offset")`（保留 `Opacity`），用与药丸相同的 `rawP` / `cubic-bezier(0.16,1,0.30,1)` / 250 ms 逐帧绝对写。消除 shell 333 ms 隐式 Offset 动画造成的最多 24 dip 滞后；动效仍在（`rawP` 0→1 有中间帧）。
  2. 段起点从「apply 时刻」改为「该段首个 `DriveRigFrame` 帧」：首帧 `rawP≈0`（此前 0.236–0.448，一帧吃掉约三分之一行程）；`kDockSlideMs`、曲线、`rawP` 公式未改，merge 语义不变。
- **验收数字（复核口径）**：
  - R26 四场景 12 次运行（idle/hover/out/move 各 3×10 s）相邻帧 Δ **0.000**，反向帧/整块跳变/多帧反弹全 0；
  - R24 三轮：反向帧/孤立离群/多帧反弹全 0；段长按 trace `now=`（`rig-arm`→`rawP=1.000`）为 **253/257/250/252/252/251/250/250 ms**；像素边界 `pl/pr/width = 399.500 / 1136.500 / 737.000`，与 trace `rig:` 差 0.000；
  - R21 三宽度 **785 / 833 / 881 dip**（`btn3b` 为 3 按钮态），`sum == dockWidth == painted` 差 0.00；
  - R22 盒间隙 10.00、墨迹间隙实测 109.0–109.5（widget→cluster）/ 32–50（cluster→tray），`OVERLAP` 0 次，墨迹落在各自绘制区间内；
  - R27 `dW/dC/dT/dX = 0.25/0.25/0.25/0.00`；
  - R30 `TaskbarOffsetY` 6↔4 联动：offset6 → `12/12/1772`、offset4 → `8/8/1788`（`expectedGap = 2×|offsetY|`），真实最大化 DWM 底与 `appliedBottomPx` 一致；
  - unload 还原：五元素 `Translation=0`、`RenderTransform=null`，原生 grid `2583 px = 1291.5 dip`（`1705 px` 是 mod 生效时位置），workarea 回 `3072×1824`，120 s 存活；reload 后同 explorer 复测；
  - tray fresh/reload 六类元素命中分类一致、空隙均落 `TaskbarFrame`；
  - 退出存活 120 s 通过（disable 通道：`Disabled=1` → 卸载 → 120 s 后 explorer/ShellHost 存活、workarea 1824 → `Disabled=0` reload）。
- **leader 口径裁定（裁定，不是规则改写）**：
  1. R24 的「段」按 trace 段计（`rig-arm` → `rawP=1.000`）；像素 motion-run（80–120 ms）只作诊断量——产品曲线前载 + 30 fps 尾巴亚像素，非跳帧；
  2. 「整块跳变 = 0」只在**非动画状态**统计；段内 `pl/pr/width/rel` 同向同步运动不计；
  3. hover 的「视觉反馈缺失」记**观察项**：确定证据是 A/B 截图 diff 522 px 全落在预览带与按钮之外；它不进 R26② 判据，位置锚点已由光标坐标 + UIA 矩形确认；
  4. R22 的「同刻 ≤33 ms」本轮未达标：用户 2026-12-22 裁定为**后续优化项，不阻塞验收**（几何等式独立成立）；
  5. tray fresh/reload 场景不同（终端/任务管理器 vs DSH），只宣称命中分类一致，不宣称坐标一致。
- **更正（2026-12-22 卡 #72，用户指令；推翻本节 R26②③④ 与裁定 3 的前提）**：上面「R26 四场景 12 次运行 Δ=0」**不构成悬停 / 移出 / 图标间移动的覆盖**——那 12 次录屏的指针是用 `SetCursorPos` 摆的，本机构建上它不足以触发任务栏 XAML 的 `PointerEntered`。卡 #68 的 2×2 同臂实测：`SetCursorPos` 时按钮矩形内 **0 px**、`mouse_event` 时 **4491–5006 px** 且出现缩略图预览，mod 开/关都一样。所以那些 Δ=0 只证明「静止画面不抖」；裁定 3 的「hover 视觉反馈缺失」观察项同时**作废**（真实注入下 mod 开着也有高亮与预览）。以卡 #72 的重测为准（`tmp/r72-pointer/`）。
- **残留与后续**：unload 后 `uwpspy attach(pid=explorer)` 仍可用——`hit_test_point` 只给宿主 rect，还原读数必须 `get_properties`（供 #66 类回归使用）；「悬停无视觉反馈是否本 mod 副作用（`CustomizeTaskbarBackground` / `TaskbarBackgroundOpacity`）」列为待查，已由 leader 另开卡，不在 #48 内——**已结论（卡 #68）：非 mod 副作用，是 `SetCursorPos` 手法不产生 hover；真实注入下 `CustomizeTaskbarBackground=1` 时高亮 5006 px、预览 135k px 都正常。**
- **线上最终构建**：`local@taskbar-dock-like_1.4.251_293616.dll`，**982,016 B**，sha256 `e3e987ee0829247c8a56ed227ee816a94a1a4773cebe5aaf7d6b37c80e6f03f0`；`Disabled=0`、Windhawk Running、workarea `3072×1772`（886 dip），`dock-gap` / `v-align` / `pad-eq` / `overlap` 四条门禁 OK（`dock-gap` wall `1797868955236`、`v-align` wall `1797869226341`、`overlap` wall `1797869226053`）。
- **证据目录**：`tmp/c48-acc/`（R24/R26 + 交付闸门）、`tmp/c48-acc2/`（R21/R22/R27 + tray fresh）、`tmp/c48-acc3/`（unload/reload + disable 通道）、`tmp/c48-acc4/`（hover 取证、unload props、R30 联动、tray ts）、`tmp/a48-audit/`（`REPORT.md` 与 `REPORT-round3.md` 两份独立复核）。
- **注意**：早期报告中的 400/1135/736、288/296/321/298/318 ms、「墨迹间隙 10.00」、tray 坐标一致等表述均已被复核更正，不要再引用旧值。

## 卡 #69 簇内「搜索」按钮过渡来回弹（2026-12-22，候选 1 上线；数字按 #70 独立复算口径更正）

- **症状**：#48 修好后整簇不抖，但簇内搜索格（`Taskbar.TaskbarExtensionElement[2]`，48 dip）在开/关过渡时相对邻居来回弹：峰值 **+21.75 / −24.50 dip**、摆幅 **46.25 dip**、一帧左跳 + 数帧缓回（复算口径，见下）。根因：`242db43` 的 per-child 接管只列了 `LaunchListButton`/`TaskListButton`，搜索格仍跟 shell 自己的 333 ms 隐式 `Offset`。
- **修复**：`IsClusterContentChild()` 作为唯一「簇内容」成员判据（把 `CalculateValidChildrenWidth` 里原来分散的四条判据——回收视图 `x/y < -1000` 或 `ActualWidth ≤ 0`、`Taskbar.AugmentedEntryPointButton`、含 tray frame 的子项、独占 section 的开始按钮——收口成一个函数，成员集合逐条等价），`CalculateValidChildrenWidth` 与 `DriveClusterChildren` 同源使用，于是搜索格（46 px 墨迹 / 约 48 dip 格）与两个 app 按钮**同参接管**；接管参数与 #48 完全一致（段首快照 `Offset.x` 为 `from`，`to = clusterLeft + (ActualOffset.x − layoutStart) − rootShift`，`EaseDockSlide(rawP)` 逐帧绝对写，`StopAnimation` + 只删 `ImplicitAnimations` 的 `Offset`）。托盘宿主（同 repeater 内 244.5 dip 的 `TaskbarExtensionElement`）由「包含 tray frame」排除，`clusterTrayFrame` 弱引用失效时该帧只接管 app 按钮。新增每帧 `rig-child:` trace（带墙钟）供三臂对齐。**未改** 250 ms / `cubic-bezier(0.16,1,0.30,1)`，未加补偿层，未读像素当时钟。
- **修复前数字（#70 复算口径，替代首轮报告）**：同驱动 3 轮 `search − taskview` 摆幅 **46.25 / 46.25 / 46.25 dip**（三轮完全一致），峰值偏移 **+21.75 dip**（展开，`before/r1` f79 单帧）与 **−24.50 dip**（收缩，`before/r1` f249 单帧，随后 f249–254 平台 6 帧、约 8–11 帧缓回，f262 才回位）；单帧最大步进 **24.50 dip**；`|Δ| ≥ 3 dip` 事件 **6 / 6 / 8**、反向帧 **1**。用户录屏（847 帧、3060×152、30 fps，自解 mp4）：摆幅 **44.0 dip**、`≥1 dip` 跳变 **90** 次、多帧反弹 **6** 次、反向 **10** 次（反向按 R26 口径：相邻 Δ 异号且都 >1 dip）。
- **首轮为何报小了（教训）**：事件帧里搜索墨迹被抛到与「开始」墨迹 **0 间隙粘连**（`before/r1` f249–254 的 blob `1178..1275` = Start 50 px + Search 48 px），按「离上一帧最近」跟踪会**丢掉这几帧**，而最大偏差恰好只存在于这几帧（当时 `r1` f255 就记为未匹配）。点名帧：`r1` f79–83、f248→249、f249–254、f255–262；`r2` f74 / f230；`r3` f72 / f312。教训升级为：**定位元素与跟踪墨迹必须用两条以上独立特征，事件帧的粘连要显式拆包，不能丢帧**。
- **另一处判据偏差（口径问题，非硬错）**：TaskView 的墨迹我按「强信号段」量成 39 px，完整墨迹是 52 px（右段 12 px 的像素偏差只有 55–59，弱信号）。它仍然是 TaskView、不是搜索格（身份结论不变），但 `search − taskview` 的**绝对值系统性偏 3.25 dip**（我稳态 −44.75 vs 复算 −48.00，f256 处 −65.25 vs −68.50）；摆幅/跳变/反向不受影响。表里绝对 dip 值不要与复算混用。
- **修复后数字（#70 复算）**：`rel = (search_c − tv_c)/2`，r1 744 / r2 746 / r3 750 / r4 738 帧，`span = 0.25 dip`（我报的 r3 0.5 复算为 0.25，差 0.25 dip 在容差内、归因于上述 TaskView 阈值），`max|Δrel| = 0.25 dip` → `|Δ|≥1 dip` 跳变 **0**、`|Δ|≥3 dip` 多帧反弹 **0**、反向帧 **0**；搜索墨迹单帧位移与整簇同步（`max|Δsearch|` 12.5–22.75 dip ≈ `max|Δstart|`，差 ≤0.5 dip），即**格内步进 0**，只剩整簇 250 ms 行程；稳态 5 段（idle / 指针在搜索格 / 应用图标 / 移出 / 图标间各 ≥10 s）span 0.00，`final/sanity` 444 帧 0.00。
- **回归（#70 复算）**：R26 12/12 段 `pl / pr / pill_width / (start_c−pl) / (search_c−pl)` 相邻帧 max|Δ| **0.000**、>0.5 dip 0、反向 0、整块跳变 0；R24 12 个**已完成**段 `now=` 段长 **250–261 ms**（250/250/251/251/252/252/253/257/259/259/260/261），反向帧 0、孤立离群 0、段外整块跳变 0（段内 5/3/6/4/7 帧属 `pl/pr/pw/簇/widget/tray` 同步运动，R24 明文排除），非运动项 `gap_wc/gap_ct` 相邻帧 `|Δ| ≤ 0.50 dip`；另有 **3 段 no-op 段**（183/192/189 ms、`rawP` 只到 0.73–0.77、`dLeft=dWidth=0`）未计入「12 段」口径（按 R24 ≥150 ms 不违规）。R21 三宽度 **785 / 833 / 881**（像素中心行 1570/1666/1762 px）：`pad-eq` 17 行里 **3 行 `settled=0` 且 `painted ≠ dockWidth`**（过渡行；按 #48 裁定「稳态只认 `settled=1`」，不计入稳态门禁），**稳态 14 行全部 `sum == dockWidth == painted`**；且**三宽度实际来自 `btn1 / btn2 / btn4`**——`btn3.png` 与 `btn2.png` 像素相同（第三个窗口没多出按钮），不能把 btn3 当第三档。R22 `gaps=10.00,10.00`、`OVERLAP` 0（17 行全 `result=OK`）、三宽度墨迹均在各自盒内。R27 `dW/dC/dT = 0.25/0.25/0.25`、`dX = 0.00`，但会话内 **154 行中 149 行 OK + 5 行 `result=FAIL reason=startup-pre-present`**（wall `1797873022186` / `1797873618351` / `1797873723874` / `1797873780071` / `1797875551732`）——按 R27 门禁语义它是启动早期的保守诊断标记、不是几何超限，但仍记 FAIL、不冒充 OK，「全 OK」的说法不成立。R30 6→`12/12/1772`、4→`8/8/1788`、回 6→`12/12/1772`，`result=OK`。
- **`rig-child` 的 `painted` 是什么（qualitative）**：它是**我们写入的值**，不是回读值——`painted = start + (target − start) * eased`，紧接着 `v.Offset({painted, …})`（`win-dock-mod.cpp` 里同一处）。所以：段首 `eased ≈ 0` → `painted == from`，与 `actual` 的差就是「该格此刻离目标多远」（复算 989 行里 40 行不等，最大 `|painted − actual| = 15.22 dip`；例 `seg=12 rawP=0.000 from=660.37 to=672.50 actual=672.50 painted=660.37`）；段内是 from→to 的插值中值；`rawP = 1` 后 `painted == to`，而本布局 `to == actual`（`to = clusterLeft + (ActualOffset.x − layoutStart) − rootShift` 在 `layoutStart == layoutNow` 时恒等于 `actual`），所以「`painted == to == actual`」**只在段内 settled 后成立**：我按 `rawP ≥ 0.999` 复算 28/28 行三者相等。自检口径已改成「**段内 settled 后相等 + 段首 `painted == from`**」，不再把段首差当失败。
- **uwpspy 臂盒差 48 px = 24 dip（标「未验证」，坐标空间已写清）**：我读的是 `handle 660957288`（path 尾部 `TaskbarFrameRepeater[1] > Taskbar.TaskbarExtensionElement[2]`，48 dip 宽）的 `get_properties`：`actual_offset.x = visual_offset.x = 672.5` dip（repeater/root 空间）、`visual_offset_sum.x = 626.5` dip（宿主原点 + 祖先 composition offset 之和）、`screen_rect == visual_screen_rect = {x:1253, w:96}` 物理 px（= 626.5..674.5 dip，`dpi_scale=2`，宿主 `Windows.UI.Composition.DesktopWindowContentBridge`）。复算的 `1301..1397 px`（650.5..698.5 dip）是「`actual 672.5` − `rootShift 22`」的映射，用的是**上一次会话**的 `rig:` 行（`cl=601.50 layout=623.50`）。差一格的直接原因是该采样发生在 **explorer 35176**（01:22 重启后的实例），而像素臂与那条 `rig:` 行属于 **explorer 34524**；采样瞬间没有录屏、也没有 `rig:` 行（idle 不产生），**无法同刻对齐**。所以这条采样只用于证明「类别 = `Taskbar.TaskbarExtensionElement`、宽 48 dip、`visual_offset == actual_offset`（该格没被二次动画）」，**位置不作几何结论**；该盒在自身会话里也不包含另一实例测到的搜索墨迹，说明它不能当绘制矩形用。**位置一项按「未验证」记，几何判定仍只认像素墨迹（R22 仲裁）。**
- **R26 的场景覆盖力（如实）**：`hover` / `out` 与 `idle` 在簇内**逐像素相同**（`regress/r26-hover-1` 361 帧与 idle 参考帧 `max diff = 0`；`after/hsearch` 与 `after/idle` 的差异**全部**落在托盘区一个 10×16 px 补丁 `x 2144..2154, y 61..77`，`x < 1700` 的差异为 0，该补丁在 `move` 段也独立出现）。所以「指针在 app 图标上 / 在图标间移动」这个**状态本身**只有驱动脚本 `SetCursorPos` 的证词（与卡 #68 同源，不是本卡缺陷）；数字 0 成立，但覆盖力按此表述，不当成像素证明。
- **未验证**：① **搜索 label 展开态**——本机当前配置下未达成：`SearchboxTaskbarMode = 0x1`、`SearchboxTaskbarModeCache = 0x1`（只读核实），`HKCU\Software\Microsoft\Windows\CurrentVersion\Search` 直接写入返回 Access denied（Owner = SYSTEM，同会话写其他 HKCU 键正常）；**没有尝试设置 UI 路径**，所以严格说法是「本机当前配置下不可达」，不是「不可达」；hover 对任务栏按钮无视觉反馈（簇内逐像素差 0，见上一条）；`SearchIconLabelText` 恒 `Collapsed`、宽 0。替代覆盖为「指针停在搜索格上的开/关过渡各 3 轮」（`after/r4-hover-search`，span 0.25 dip、跳变 0），**只能算补充，不算验证**（该态还会改变该格布局宽度，正是首轮丢帧的同类场景）。② uwpspy 臂位置（上一条）。
- **更正（2026-12-22 卡 #72；推翻本节「R26 的场景覆盖力」与「hover 对任务栏按钮无视觉反馈」两句）**：`hover / out 与 idle 逐像素相同` 不是「指针停上去也不变」，而是**驱动 `SetCursorPos` 根本没让任务栏进入 hover 态**（卡 #68 的 2×2：同臂 `SetCursorPos` 0 px / `mouse_event` 4491–5006 px，mod 开/关一样）。所以「`x < 1700` 的差异为 0」不能当覆盖证据，`SetCursorPos` 的证词也不算证据。本节搜索格的结论**不受影响**：卡 #72 用真实注入重测，悬停搜索格时格内 **7338 px** 变化、`search − taskview` span **0.50 dip**（含 3 轮开/关过渡）、跳变 ≥1 dip **0**、反向 **0**、反弹 **0**；`hover 对任务栏按钮无视觉反馈（簇内逐像素差 0）` 一句**作废**。
- **残余风险（#70 提出，本卡未处理）**：`after/r1` 段首两行出现 `now` 回跳 64 ms（`wall=…6314 now=…4175` → `wall=…6323 now=…4111`），该段前 6 帧 `rawP=0.000`。不是闪现，但 R25「单一时间源」应另开项追一次时钟来源与单调性。
- **闸门**：`assemble-mod.py` 两次幂等（assembled sha256 `ddf86edddbabeaae9a7deb1ba480a3ccf5031affaa77d442146abda4e13e3841`，644,022 B，= `928fe5e` blob = `HEAD` = 工作树）；`check_compile --release` CLEAN **986,112 B**；`check_segments.py` 11/11；`NO HARDCODED GEOMETRY`；`check_ast` 对 HEAD 前产物 76015 vs 75615 tokens DIFFERENT（首个差异在新增 `TaskbarState` 字段）。
- **线上**：验收数字采自 `local@taskbar-dock-like_1.4.251_586723.dll`（986,112 B，sha256 `97b96efe…`）；提交 `928fe5e` 后重新部署，最终在线 `local@taskbar-dock-like_1.4.251_768449.dll`，986,112 B，sha256 `7d4d93e3716b1c5234c5ccff8db1b8985f8c43c334d4450890815de4b228721e`（= 部署后 `tmp/check-mod.dll`，同源重编故字节不同）；`Disabled=0`、Windhawk Running、explorer 19020 / ShellHost 13360 Responding、workarea `3072×1772`（886 dip），四条门禁 OK。最终构建复采：`final/sanity` 15 s 稳态 0.00 dip；`final/cycle`（关/开一个 charmap 窗口，18 s，3 段）span 0.25 dip、跳变/反向/反弹 0、段长 `now=` 259/250/257 ms、段外整块跳变 0、帧↔trace 同刻误差 ≤17.4 ms。
- **证据目录**：`tmp/c69/fix1/`（报告 `REPORT.md`、并排逐帧表、帧条图、uwpspy 原文摘要、哈希表 `SHA256SUMS.txt`，14,038 帧）；独立复算 `tmp/a69-audit/REPORT.md`（卡 #70）。测试残留已清理（提权 Task Manager 经 `WindhawkDeploy` 标记分支校验镜像名后 `taskkill` 关闭，临时脚本改动已还原、未提交）。

## 卡 #72 真实注入输入重测 R26 四场景与搜索格 + 规则 R32 + `pad_right` 口径修正（2026-12-22 03:20–03:37，只读，未部署）

- **规则**：`AGENTS.md` §2 末尾新增 **R32 指针类场景必须用真实注入输入**（`mouse_event`/`SendInput` 强制、禁 `SetCursorPos`；每个指针场景必须附按钮矩形内像素变化 >0 + UIA 命中 + `GetCursorPos`；预览窗类名因构建而异，不得用单一历史类名当否定证据）。同批补了本节 #48 / #69 两处更正。
- **现场**：线上 `768449` 未动（`Disabled=0`、Windhawk Running、workarea `3072×1772`、四门禁 OK），explorer 19020 / ShellHost 13360 全程未重启；驱动全部 `mouse_event` 绝对注入 + 24 px 短跳，`grep` 证明脚本里没有 `SetCursorPos`。
- **重测规模**：19 次录制（idle / hover / out / move 各 3 次 × 12 s + `search-hover` 12 s + `search-cycle-1..3` 17 s + `pad_right` 口径修正后的复测 3 次：`idle-3-r2` / `out-2-r2` / 全新 `idle-1-r2`），30 fps 条带 3072×160，共 **7,035 帧**，每帧带 UTC 毫秒；三臂 + 同刻对齐最差 **24.5 ms = 0.73 帧**。
- **R26 结果**：四场景稳态六项 `pl/pr/width/cluster_rel/pad_left_p/pad_right_p`（后两项为修正后的「墨迹持续列」口径，见下条）相邻帧 `|Δ|` 最大 **0.000 dip**，反向帧 0、整块跳变（非动画态，按 2026-12-22 R24 修订以 `rig-arm`→`rawP=1.000` 切段）0、多帧反弹 0；**19/19 次运行全部 PASS**（原 #48 的「R26② 未验证」至此改为「已用注入输入重测 PASS：Δ=0.000、悬停证据 5006 px、UIA 27/27」）。悬停证据：hover 三次 ×3 采样 DSH 按钮矩形内 **5006 px**（Edge/Terminal/搜索格同帧 0）；out 移入 5001–5006 px、移出后 0；move 每步目标格 4999–5361 px；UIA 命中 **27/27**。
- **trace 臂**：idle 切片 0 行、hover 各 1 条 `gate: modelUnchanged=1 visualsHold=1`（+608/666/659 ms）、out 各 2 条、move 各 7 条（每步 1 条），全部早退、`rig:` 帧 **0**；search-hover 0 条 apply；search-cycle 各 2–3 段（开 +48 dip / 关 −48 dip，另有两轮出现 `dWidth=0` 的 no-op 段 307/312 ms）。
- **搜索格（#69 对象）**：悬停时格内 **7338 px**，UIA 最深命中 `AnimatedVisualPlayer/Icon 1275,1820,52×52`（祖先 `ToggleButton/搜索/SearchButton 1253,1796,96×100`）；`search − taskview` = **−44.75 dip**、span **0.50 dip**（1 px 量化下限）、跳变 ≥1 dip **0**、反向 **0**、反弹 **0**，三段过渡（段号/帧区间见报告）之外 block 0。
- **`pad_right` 口径修正（最终结论，无豁免）**：首轮的两处 2.0 dip 不是 dock 位移，而是**旧「末墨迹列」定义把托盘字形顶部 3 行（直段 20 行里只占 3 行）误并入药丸右缘**——`idle-3` f341（58.694→60.694）、`out-2` f132（60.694→58.694），变化像素都在 `x 2192..2202, y 1821..1837`。改为**墨迹持续列**（该列在直段 20 行里 ≥12 行有墨迹，即 ≥60%）后，同两帧 Δ=**0.000**（`pad_right` = 135.694 dip 恒定）；19 次运行整体 `pad_left_p/pad_right_p` 相邻帧 `max|Δ|`=**0.000 dip**、`>0.5 dip` 帧数 **0**；复测 `idle-3-r2` / `out-2-r2` / `idle-1-r2` 亦全 0.000。**绝对量口径变了（58.694→135.694 dip），只影响绝对值、不影响相邻帧 Δ**；旧列保留为诊断列 `old_pads`（`judge.json` / `metrics/*.csv`），旧读数留在 `padright-fix.tsv` 作缺陷证据。
- **方法结论**：**所有「末墨迹列」类指标必须先做持续性 / 形态学筛选**（本卡用「直段行墨迹行数 ≥60%」的门槛），否则托盘字形顶部那两三行会把药丸右缘的边界带偏 2 dip，看起来像 dock 位移。
- **证据**：`tmp/r72-pointer/`（`REPORT.md`、`judge.json`/`judge.txt`、`evidence.json`、`padright-fix.tsv` 逐帧 old/new `pad_right`、`trace/*.txt` + `*.segments.json`、`alignment.tsv`、`trace_summary.tsv`、`metrics/*.csv`、`frames/<run>/` 7,035 帧、`SHA256SUMS.txt` 81 文件 + 19 帧目录摘要）；帧目录约 3.4 GB，未压缩保留。
- **限制**：`SearchboxTaskbarMode=1`（只图标），搜索 label 展开态仍未覆盖；单机单屏 26200.10248；整块跳变的段边界按墙钟映射（±0.73 帧）。

## 卡 #74 开始按钮快速开→关 24 dip 回抖：六种机制实测与布局时序缺陷（2026-12-22，停手收束）

- **目标**：消除「快速开→关时开始按钮 24 dip 单帧回抖」。
- **根因链**：shell 在段内 arrange 时把 `LayoutLeftInRoot(start)` 整体平移 **+24 dip**（实测 `layout = (rootWidth − clusterWidth)/2` 精确成立：clusterW 241→647.50、289→623.50、337→599.50），而我们的 per-child 写入发生在 arrange 之前，该帧画出来的是布局基值（实测 `layout + rootShift`），**拿不到 arrange 之后的可写回调**。所以「再准的目标/反解/二次写」都落不到那一帧。
- **已试 6 种机制与实测判定**：
  1. **A′ 目标冻结**（提交 `6ea171b`）：段首冻结每个 child 的 `to`、内部 reflow 才 retarget。30 fps 逐帧屏幕单帧 **14.32 / 29.83 / 24.62 dip**（f2b1/b2/b3），反向帧 1–2、多帧反弹 1；真实 app **31.61 / 27.77 / 30.84 dip** 且含 **17.6 dip 弹回**。判不合格。
  2. **`d4b7b13` 布局空间修正**（rel/锚点改用开始按钮自身 `ActualOffset`）：稳态 `ttv == clusterLeft`（0.00 dip），段内 +24 跳变仍在。
  3. **A″ 每帧载体反解**（`R = clusterLeft − repeaterX − L*`）：稳态 0，段内跳变帧 `dcl` 由 **−23.9 跳到 +0.1**（单帧 ≈24 dip），不合格。
  4. **`LayoutUpdated` 二次写**（repeater 的 arrange 后回调里重写 child Offset + rootShift，绝对值）：探针 **0 行**触发 → 该回调不在 arrange 之后被调用，不可用。
  5. **Composition hold 动画**（段首 250 ms 同曲线 `Vector3KeyFrameAnimation` + 段末 `Forever` hold，每帧绝对写作兜底）：layout 跳变帧仍出现 ≈24 dip 位移（−23.1→+0.8、−24→+2.35）⇒ **layout 基值优先级高于动画**，判死。
  6. **前馈 predict**（`layoutUsed=(rootWidth−clusterW_target)/2`，两次：模型变化帧生效 / 延后 33 ms）：跳变帧 `dcl` **+24.00 / +29.53**（第 1 次）与 **+28.54 / +30.84**（第 2 次），两次都出现「预测早一帧」的反向 +24；n2b2 还留下 **+24 静态残差**（预测窗口关闭时 live 仍未等于预测值）。判死。
- **关键数据**：跳变帧 `dcl` **−23.9 → +0.1**；快关屏幕单帧 **14.32 / 29.83 / 24.62 dip**，真实 app **31.61 / 27.77 / 30.84 dip**（含 **17.6 dip 弹回**）；自然对照开 **20.86**、关 **36.23 dip**。**早期报告里的「4.18–4.34 dip」是 `rig-child` 相邻行（中位 8 ms）的 `painted` 增量，不是 30 fps 屏幕单帧步长，已作废**；「logo 相对药丸左缘恒 380 px」是探测器恒等式（`logo_l ≡ pill_l + 380`），不构成证据。
- **两个待决缺陷**：
  1. **24 dip 单帧跳变（本卡停在这里，未修）**；
  2. **`overlap-measured` 抓到加宽态真实重叠**：`cluster` 实测左缘 **553.3** 压进 `widget` 右缘 **567.5** = **重叠 14.2 dip**（另一试次 cluster 右缘 886.31 压 tray 左缘 876.5 = 9.81 dip）。旧 `overlap:` 打的是模型目标值，所以一直 `result=OK` 掩盖了它。这是**真 R22 违规、未修**。
- **门禁现状**：`overlap-measured:`（三 section 的 `TransformToVisual` 实测矩形 + `dcl`/`dtr`，重叠时 `result=OVERLAP`）目前只在探针 diff 里（`tmp/c74/fix3/hold-probe.patch`），**未并进产品**；是否把 measured 门禁并入产品列为待用户决定。
- **剩余设想（仅文字，未实施）**：① 把 cluster/widget/tray 统一到一个受控单一 carrier，从根上消掉多载体相位差；② 在 arrange 钩子（`SetWindowPos`/arrange hook）的同一调用栈内改写目标；③ 由我们驱动 shell 的布局目标（如设置 repeater 宽度）让 shell arrange 到我们的目标；④ 放弃 per-child 接管，只驱动药丸宽度/位置、cluster 相对布局交给 shell。**用户 2026-12-22 指示暂不开工**。
- **当前线上**：`local@taskbar-dock-like_1.4.251_275682.dll`（由 `d4b7b13` 重建）、`Disabled=0`、Windhawk Running、workarea 886 dip、`ttv == clusterLeft`（577.50/577.50）；工作树干净、无未提交改动、未开新卡。
- **证据**：`tmp/c74/fix3/hold-probe.patch`（`2ea9f6e1cb13`）、`tmp/c74/fix4/feedforward.patch`（`8e268b1c5b76`）、`tmp/c74/fix2/candidate-layout-rewrite.patch`（`34068f13ddf5`）、`tmp/c74/fix2/trials2/h1b*`、`tmp/c74/fix3/trials/m1b*`、`tmp/c74/fix4/trials/n1b*/n2b*` 同窗 trace；像素臂**未验证**（跟踪器不稳，未用于结论）。

### 追加（2026-12-22 15:0x）：⑦⑧ 两种机制与 #74 收束

- **⑦ arrange 钩子同栈改写（探针两轮）**：`dependencies/patches/b_taskbar-start-button-position.wh.cpp.patch` 的 `IUIElement_Arrange_Hook_StartButtonPosition` 里，在 `original()` 之后对命中接管集合的元素写 `Offset(to)` 与 `rootShift`（组合偏移绝对写、`thread_local` 防重入、本地快筛）。探针行 `arrange-write:` 每试次 **1–12 行**，`rectx − actual = 0.00`（rect 与 `ActualOffset` 同空间）。第一轮：跳变帧 `dcl` 由 −24 改善到 **0.00（p1b1）/ +3.6（p1b2、p1b3）**，但随后 **200 ms 的 +3~+5.8 → −7~−9 摆动带**仍在；第二轮（钩子内先 `StopAnimation` + 删隐式 `Offset`，再用 `rect.X` 现场解 `to/rootShift`）：`max|dcl|` **7.05–24.00**，摆动带未消。
- **⑧ arrange/Rendering epoch 协调（探针）**：Rendering 每 tick 递增 `g_frameEpoch`，arrange 写后置 `g_arrangeWroteEpoch`，Rendering 在两者相等时跳过 per-child/rootShift 写入。实测 **`render-skip` 三试次全 0** —— arrange 发生在 Rendering 之后、下一帧 Rendering 已是新 epoch，**同帧协调不可达**；画面回到持续 **+24 dip** 带，`max|dcl|` **28.09–70.00**。
- **结论**：**八种机制全部实测否定，24 dip 单帧跳变未修**。arrange 钩子是正确时机，但它与 Rendering 不在同一帧的可协调窗口内，无法只留一个写者。按用户 2026-12-22 指令收束 #74，不再探、不再改代码。
- **实测门禁给出的现状**：`overlap-measured` 稳态 **3/3 `OK`**（`dcl/dtr=0.00`、`gaps=10.00,10.00`）；过渡态 5 行中 **3 行 `OVERLAP`**、worst gap **−38.00**、`max|dtr|=48.00`、窗口约 **0.3–0.5 s**（tray 比 cluster 晚一个 apply 完成 arrange）。⇒ **过渡期可能闪现重叠**，属已知未修缺陷，与 24 dip 时序问题同源。
- **当前线上**：`local@taskbar-dock-like_1.4.251_426383.dll`（993,280 B，sha `c3ff136be3d4`，由 `306b926` 重建）、`Disabled=0`、Windhawk Running、workarea 886 dip、`overlap-measured` 在场（`cl=577.50 dcl=0.00 dtr=0.00 result=OK`）、`pad-eq settled=1 sum=785`、`v-align 0.25 OK`；HEAD `306b926`、工作树干净。
- **证据**：`tmp/c74/fix5/arrange-write.patch`（`eacd9e901e23`）、`tmp/c74/fix6/arrange-write2.patch`（`92acaf0136d7`）与 `tmp/c74/fix6/dcl-table.txt`（`9d46db6fc7eb`）、`tmp/c74/fix7/epoch-probe.patch`（`26a44b765d03`）与 `tmp/c74/fix7/dcl-table.txt`（`af0764720207`）、`tmp/c74/fix5|fix6|fix7/trials/` 同窗 trace 切片；`tmp/c76/overlap-classification.txt`（`c8bbf436e99f`）。
