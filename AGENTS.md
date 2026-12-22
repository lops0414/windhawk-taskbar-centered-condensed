# AGENTS.md — 本仓库的操作守则

给任何在本仓库干活的 agent（含未来的我）：**动手前读完本文件**，再读 `docs/todo.md` 的「完成情况 / 功能改动记录」。

本仓库目标：把若干上游 Windhawk mod 拼成一个单文件 mod，且**可复现、可验证、差异显式**。

---

## 1. 文件角色与生成链

| 路径 | 角色 | 唯一正确入口 |
| --- | --- | --- |
| `dependencies/patches/*.wh.cpp.patch` | **唯一真源**：相对 pinned 上游的语义差异 | `python tools/make_patch.py --write` |
| `dependencies/modified-dependencies/*.wh.cpp` | 生成产物（上游 + 本仓差异） | ❌ 手改只是意图草稿，必须立刻重建 patch |
| `mod-parts/*.cpp`、`mod-parts/hooks/*.cpp` | 手写共享源（注入依赖 mod / 被装配器拼接） | ✅ 直接编辑 |
| `mod-parts/mod-settings.yml`、`win-dock-mod-header.txt`、`mod-build-version.txt` | 设置项 / 头模板 / 版本锁 | 改 yml 或头模板后重跑生成器；版本只改 `assemble-mod.py` 的 `LOCKED_VERSION` 或 `--version` |
| `assembled-mod.cpp`、`README.md` 的 Options 段 | 产物 | `python assemble-mod.py` |
| `tools/*.py` | 工具，每个自带自检，改动必须保留 | ✅ 直接编辑 |
| `utils/` | 单 TU 异步日志（`log.hpp` / `redirect.hpp`）；**禁** `std::mutex` / `condition_variable` / 环形队列；进 mod 的文件由 `assemble-mod.py` 的**显式列表**决定，禁 glob | 见 [`utils/README.md`](utils/README.md) |
| `docs/*.md` | 设计细节写这里，不要塞进本文件 | ✅ 直接编辑 |
| `tmp/` | 忽略目录，草稿与探测文件 | — |

生成链：

```
dependencies/main.py: download(pin) → apply_generic_renames → inject_parts → 装配期同款字面替换 → save → git apply patch
assemble-mod.py:      header(README + mod-settings) + 两个依赖 mod + mod-parts → 两处全局字面替换 → assembled-mod.cpp
```

### 1.1 参考快照（不在工作树里）

`assembled-mod-used.cpp` 与清理版 `assembled-mod-used-clean.cpp` 只存在于提交 `9589213`，按字节取出、放 `tmp/`，**不要拷回仓库根目录提交，也不要让任何脚本把它们当默认路径**：

```bash
python tools/restore_reference.py 9589213 assembled-mod-used.cpp --out tmp/assembled-mod-used.cpp
python tools/clean_dotlogs.py tmp/assembled-mod-used.cpp tmp/assembled-mod-used-clean.cpp
```

相关设计文档：跨沙箱 IPC 见 [`docs/cross-sandbox-ipc.md`](docs/cross-sandbox-ipc.md)，单一时间源见 [`docs/dock-animation-timebase.md`](docs/dock-animation-timebase.md)。

---

## 2. 铁律

- **R1 上游不得直改**：`download()` 的结果一律不改；一切上游差异只进 `dependencies/patches/*.wh.cpp.patch`。
- **R2 产物不得手改**：`assembled-mod.cpp`、两个依赖 `.wh.cpp`、`mod-build-version.txt`、`README.md` 的 Options 段、历史参考副本都是产物；改了立刻重生成，不许手改停留在产物里。
- **R3 参考只在历史**：两个 `assembled-mod-used*.cpp` 仅存在于提交 `9589213`；只用 `tools/restore_reference.py` 按字节取，不许拷回仓库根目录提交，不许任何脚本把它们当默认路径，`assembled-mod-used.cpp` 永久冻结。
- **R4 patch 只装语义改动**：格式 / 注释 / 空行 / 缩进 / 占位日志不进 patch；一律由 `tools/make_patch.py` 的 clang token 流过滤生成，禁止手工塞。
- **R5 禁止新增正则屎山**（见 §3）。
- **R6 命中次数必须断言**：所有 `re.sub` 改代码处用 `re.subn` 并检查 `count == 1`，否则抛异常；禁止静默跳过。
- **R7 失败即停**：下载失败、patch 缺失、`git apply` 失败、断言不成立，全部抛异常中止；禁止 `try/except` 吞掉后打印一行继续。
- **R8 版本锁**：不得恢复自动自增版本号；发版显式改 `LOCKED_VERSION` 或传 `--version`，并在 `docs/todo.md` 记一笔。
- **R9 验收口径**：语义（token）等价 ≥ 文本等价；文本不同必须能证明「只差格式」或「只差本次预期改动」。
- **R10 提交前跑完整验证链**，并把结果写进 commit message。
- **R11 预算充足，随便花**：不为省 token 或时间跳过验证；编译闸门、token 比对、幂等、patch 同步一次都不能省。
- **R12 禁止硬编码几何**：三组件（widget / taskbar / tray）的宽、高、起点一律 XAML API 实测（`ActualWidth()` / `ActualHeight()` / `ActualOffset()` / `TransformToVisual()`），不许 `= 152` / `= 216` / `= 74` 这类字面量。门禁 `python tools/check_hardcoded_geometry.py` → `NO HARDCODED GEOMETRY`。例外仅两类：`0` 初始化与 `last*Width = 1` 这类缓存哨兵；`kWidgetOverlapCorrection` / `kWidgetPanelNudge` 这类**具名**偏移修正（不是宽高）。
- **R13 工具脚本一律静默运行**：agent / 计划任务 / 钩子调起的脚本都要 `wscript tools\run_silent.vbs "python tools\xxx.py"`（隐藏 + 等退出码），不许闪控制台；要看输出就重定向到文件。
- **R14 截图必须声明 DPI 感知**：面板 3072×1920、缩放 200%，mod 布局坐标是逻辑像素 1536×960；统一 `powershell -ExecutionPolicy Bypass -File tools\screenshot.ps1`（先 `SetProcessDPIAware()` 再读 Bounds / `CopyFromScreen`），输出物理像素。
- **R15 动效是功能，不许为对齐砍掉**：禁止把 `StartAnimation` 改成直接 `Offset(...)`；修漂移只能改机制——① 目标没变就不重启动画（`g_lastAppliedOffsets` 这类门必须真的写入）；② 动画显式 `Duration`；③ 查是否每帧从当前位置重起导致永远追不上。时长与曲线（250 ms / `cubic-bezier(0.16,1,0.30,1)`）是**产品行为，不是补偿手段**。验收必须附「动效仍在」的证据。
- **R16 跨进程调用禁止出现在 XAML 线程**：UIA 查询、命名管道读写、`EnumWindows` + 逐个 `OpenProcess` 全放工作线程，XAML 线程只读 `std::atomic`；每个阻塞 helper 加 `if (OnUiThread()) return <安全默认值>;` 硬闸。（否则通知中心 / 右键菜单 / IME 全弹不出来，2026-12-11 实测）
- **R17 窗口钩子必须本地快筛**：`SetWindowPos` / `DwmSetWindowAttribute` 每窗口每帧都被调用；禁在钩子里 `Wh_GetIntSetting`（改原子缓存，`ApplyStyle` 刷新）、`OpenProcess` / `QueryFullProcessImageName`（先 `GetClassNameW` 本地判类）、`Wh_Log`。
- **R18 命名管道必须保留**：flyout 定位依赖它；方向是**客户端主动拉**（工作线程），explorer 只当服务端；`ResolveDockRightEdge()` 这类被钩子调用的函数不得自己连管道。
- **R19 禁止以「上下文快满 / 预算不够」停手**：先做完最小可验证步骤，需要时 `context_compact` 后继续，长期线索写 `docs/todo.md` / commit message；只有真被外部条件阻塞才停，且说清阻塞点。
- **R20 动效验收只认逐帧表与帧条**：必须给逐帧表（帧号 + 实测值 + 当帧目标值 + 过冲 / 回退量）与帧条图；禁止用中位数 / min / max / swing 等聚合统计收口，禁止用「量测伪影」解释跳过。有偏离帧就列帧号与偏离量，由 leader 判定。
- **R21 药丸宽度是硬等式，不许用「墨迹内缩」偷偷改宽度或落点**：

  ```
  dockWidth = padding * 2 + widgetWidth + clusterWidth + trayWidth
  dockLeft  = (rootWidth - dockWidth) / 2
  ```

  - `padding` 就是 `TaskbarBackgroundHorizontalPadding`（当前 40），不是它的变体；四项宽度一律实测并打印；
  - 落点只能是布局边：widget 起点 = `dockLeft + padding`，托盘右缘 = `dockLeft + dockWidth − padding`；
  - **禁止** `dockWidth -= widgetInkInset + trayInkInset` / `widget.targetStart -= widgetInkInset` / `pillRight += trayInkInset` 这类用可见墨迹内缩回填宽度或落点的补偿——墨迹内缩只允许当 trace 诊断量，不参与几何计算；
  - 门禁每次 apply 打 `pad-eq: pad=… widget=… cluster=… tray=… sum=… dockWidth=… painted=…`，要求 `sum == dockWidth`（≤0.5 dip）且 `painted` 与 `dockWidth` 差 ≤1 dip；**1 窗 / 2 窗 / 3 窗三种内容宽度都必须成立**，任一不成立即不合格、不许部署。
- **R22 分区不得重叠，且必须按顺序紧排**：widget / cluster / tray 的**绘制矩形**（`visual_screen_rect`）在**任何时刻**（稳态与过渡逐帧）都不得相交，且必须从 `dockLeft + padding` 起依次紧排：
  - `widget.right ≤ cluster.left`、`cluster.right ≤ tray.left`（间隙 ≥ 0）；
  - 任一分区位置变化都要按「前一区右缘 + 既定间隙」推导，禁止写死或各自从 dockLeft 推；
  - 门禁每次 apply 打 `overlap: widget=[l,r] cluster=[l,r] tray=[l,r] gaps=… result=OK|OVERLAP`，四组数来自实测（uwpspy 或 mod 等价测量）；
  - **任何一帧重叠即判不合格、不许部署**，并报告重叠的两个分区与量；禁用 z 序遮挡蒙过去（绘制顺序不改变几何重叠这个事实）；
  - **口径仲裁（2026-12-17）**：`visual_screen_rect` 只有在与像素墨迹一致时才能当绘制矩形。若它与墨迹矛盾
    （典型：墨迹落在它自己的区间之外），必须先解释载体——本机实测托盘的 paint 由 detached paint surface 绘制，
    位置 = `layout + grid.RenderTransform`，**不含** grid 的 composition offset、**不含**宿主 `Translation`——
    再**以像素墨迹为最终裁判**（R23「矛盾时以像素为准」）。判定的最低证据：三个分区的墨迹范围与所声明的
    绘制区间对齐（≤1 dip），且 `widget 墨迹右缘 ≤ cluster 墨迹左缘`、`cluster 墨迹右缘 ≤ tray 墨迹左缘`；
    只给 rect 读数而不给墨迹范围的 R22 结论一律视为**未验证**。
- **R23 动效 / 位置类结论必须三重互证**（缺一不算通过，互相矛盾时以像素为准）：① 30 fps 录屏解帧逐帧量目标量，给完整帧表（帧号 + 数值 + 相邻帧 Δ）与帧条图；② 同一时间段的 mod trace（`pad-eq:` / `overlap:` / `rig:` / `rig-arm:` / `v-align:` 等），要能看到它算的端点与实际写入值；③ uwpspy `screen_rect` / `visual_screen_rect` / `get_properties` 读到的布局与合成偏移。三份必须能对上**同一时刻**（给出时间戳 / 帧号对应）；不一致先解释来源（`TransformToVisual` 混入祖先偏移、`Visual.Offset()` 只返回 base 值），再判定合格与否；只测一边就收口 = **未验证**。

  **执行细则（2026-12-17 用户裁定「不信你们的数字」，自此按字面执行）**：

  1. **三臂各自留下原始工件**，并给路径 + 帧数/行数 + `sha256`：像素臂 = **录屏 mp4 或帧目录本身**（≥30 fps）+ 分析脚本 + CSV（只给 CSV 不给录屏/帧 = 不可复算）；trace 臂 = 从 trace 文件切出**同一时间窗**的片段（路径 + 行号范围 + `sha256`），行内必须带可换算的墙钟时间；uwpspy 臂 = `get_properties` / `screen_rect` / `visual_screen_rect` 的**原始输出文本**（每行带采样时刻），不是转述。
  2. **同刻对齐表**：录屏起始墙钟 → 帧号 ↔ trace 行号 ↔ uwpspy 采样时刻，三者误差 ≤1 帧（33 ms）；给不出对齐表的结论作废。
  3. **结论数字必须由第二个会话独立复算**：出结论的人不得是唯一计算者；复核者只读原始工件、用独立脚本重算。任一被判数字与复算差 **>0.5 dip** 或计数类别不同 → 该结论记「**不可信**」，不得进验收、不得标 ✅。
  4. **禁止**：只给结论/计数不给原始工件；用 mod 自己的 trace 当像素证据；用聚合统计（中位数 / min / max / swing）代替逐帧；原始工件丢失时用「之前测过」代替重测。
  5. **缺原始工件 = 未验证**。每条结论必须标三臂状态，例如 `像素：tmp/c48-idle-1.mp4 + .csv (sha256 12f3…)`、`trace：行 1201-1480`、`uwpspy：tmp/uws-idle.txt`。
- **R24 零闪现跳帧，全 dock 范围**：药丸（左 / 右 / 宽度）、widget、cluster（含开始按钮）、托盘与时钟、以及它们之间的组合关系，在收缩与展开**两个方向各 ≥3 次**录屏中都不许闪现：
  - 静止态与**非运动项**（`pad_left` / `pad_right` / 两个 `gap`）：相邻帧 `|Δ| ≤2 dip`（静止抖动按 ≤1 dip 判）；
  - **孤立离群帧 = 0**：`|v[i]−v[i−1]| > 1` 且 `|v[i]−v[i+1]| > 1` 且 `|v[i+1]−v[i−1]| ≤ 1`，不论幅度一律判闪现；
  - **运动项**（`pl` / `pill_right` / `pill_width` / 各分区边缘）另按三条判：**反向帧 = 0**（相邻两帧位移方向相反且都 >1 dip）、**过短段 = 0**（任何一段 <150 ms 即判）——250 ms 的 ease-out 在 30 fps 下首帧本来就走 7–19 dip，所以「≤2 dip/帧」不适用于运动项；
  - 被测清单必须覆盖 `pl`、`pill_right`、`pill_width`、`widget_left/right`、`cluster_left/right`、`tray_left/right`、`clock_right` 与两个 `gap`；另加 **整块跳变 = 0**（仅统计非动画状态：静止/稳态；动画段内 `pl/pr/pill_width` 与 `cluster_rel` 同向同步运动不算整块跳变；动画段以 trace 段 `rig-arm`→`rawP=1.000` 为界）；
  - 交付必须给每项「`>2 dip` 帧数」与「孤立离群帧数」（全为 0）、带逐帧 Δ 列的帧表、超限帧的帧号 + 数值 + 对应 trace；禁止用「抗锯齿 / 采样错位」解释跳帧而不修。
- **R25 单一时间源：整条 dock 的位置只能由一个时钟推导**：

  ```
  pillLeft(t), pillWidth(t) = eval(我们自己写的 keyframe: pFrom/pTo/start/dur/curve, t)
  widgetLeft  = pillLeft(t) + padding
  clusterLeft = widgetLeft + widgetWidth  + widgetGap
  trayLeft    = clusterLeft + clusterWidth + clusterGap
  trayRight   = pillLeft(t) + pillWidth(t) − padding
  ```

  禁止 `TransformToVisual` / 像素采样 / `visual.Offset()` 回读当时钟（只回 base 值或混祖先偏移，历史闭环全因此失败）；三个宽度取**当前 model 值、段内冻结**；每帧对载体做**一次绝对写**（不写增量、不写补偿）；**禁止再把 shell layout 当基准**（不吸收 layout 步进、不重 arm 吸收跳变 = 追动画）；位置与宽度动画必须**同曲线、同 start**；居中布局下药丸左缘由 `(rootWidth − pillWidth)/2` 天然与宽度同步，不需要额外对齐；**禁止为对齐改动效时长或曲线**（R15）。门禁：任意两个被测元素相对距离整段漂移 ≤0.5 dip，且 R24 三判据全 0；不满足说明还有人在读外部量。
- **R26 空闲 / 悬停期零抛动**（由 `feedback_record/bounce_heavy_issue.mp4` 实测追加：整条药丸每 ~1.17 s 抛动一次，`|dpl|` 最大 81 dip、摆幅 105 dip、反转 39 次，却躲过了 R24「单帧孤立离群」定义），下列任一非 0 即不合格：
  1. **反向帧 = 0**（相邻两帧位移方向相反且都 >1 dip，不论幅度与持续帧数）；
  2. **整块跳变 = 0**（同一帧 ≥2 项同时跳变 >2 dip）；
  3. **非运动项 `>2 dip` 帧数 = 0**，且非动画状态（① 空闲不动 ② 指针停在 cluster 的 app 图标上 ③ 指针移出 ④ 指针在 cluster 图标间移动，各 ≥3 次、每次 ≥10 s）下 `pl / pill_right / pill_width / cluster_rel / pad_left / pad_right` 相邻帧 `|Δ|` 必须 ≤0.5 dip。

  补充：**多帧反弹同样算抛动**——出现 ≥3 dip 的跳变后又回落，不论跨 1 帧还是多帧一律不合格。实现判据时必须**向后看到该段动画结束或至少 10 帧（330 ms）**（取较长者）：跳变帧 `|v[i]−v[i−1]| ≥ 3 dip` 之后，若后续帧落到跳变前值 `v[i−1]` 的 ±1 dip 之内，即记 1 个多帧反弹；只看 6 帧会漏掉 7–8 帧才回落的抛动（2026-12-17 实测）。禁止用「hover 是 shell 的行为」解释：位置只由我们的时钟推导，hover 期间不得触发新段；hover 改变了被测量的 model 量时按 R25 冻结 model。
- **R27 三大组件必须与药丸垂直对齐，且从 mod 启动起全程成立**：

  ```
  sectionCenterY = (visual_screen_rect.top + visual_screen_rect.bottom) / 2   // dip
  dW / dC / dT   = |widget / cluster / tray 中心 − 药丸中心|
  dX             = 三个 sectionCenterY 之间的互差
  ```

  - 判据：`dW / dC / dT / dX` 全部 ≤1 dip（保留两位小数，禁止取整后报 PASS）；托盘图标墨迹不对称不构成豁免，以元素 `screen_rect` 中心为准，质心只作辅助诊断；
  - 时间轴五段，缺一不合格：① **首次 `ApplyStyle` 后的第一帧**就 ≤1 dip（不许先错位、等一次动画归位）；② 启动 0–5 s 每 0.5 s 采样 ≥10 点（shell 会重建托盘子树与 repeater，必须每次重断言）；③ 稳态 ≥10 s 逐帧 Δ = 0；④ 每次重排后复测（开 / 关程序各 ≥3 轮、指针进出 cluster、1/2/3 窗、改 `TaskbarBackgroundHorizontalPadding`）；⑤ 卸载后 `RenderTransform.Y` / `Translation.y` / `composition Offset.y` 必须还原（undo 日志 + 卸载后 uwpspy 各证一次）；
  - 三个分区载体各不相同：widget 面板 `Offset.y`、cluster repeater、托盘 host `Translation.y` + grid `RenderTransform.Y`（本机历史：paint inset 6、host −6、grid +6）；**禁止一个常量套三处**；
  - 禁止改药丸高度 / 图标尺寸凑对齐、用 z 序或裁剪遮挡、用一次动画补回首帧错位；
  - 门禁每次 apply 打 `v-align: widget=… cluster=… tray=… pill=… dW=… dC=… dT=… dX=… result=OK|FAIL`（FAIL 时附各载体实际写入值），并附 uwpspy 读数与 30 fps 逐帧表；任一行几何超限不许部署；
  - 门禁语义（2026-12-18 用户裁定，仅澄清，不改其他判据）：保留 `result=OK|FAIL`；`reason=startup-pre-present` 是启动早期“尚未被像素证明”的保守诊断标记，仍记 `FAIL`、不得冒充 `OK`，但**不算几何超限**；`reason=measured-over-limit` 才是几何超限。R23 三臂 / 缺臂=未验证 / 不得凭豁免判通过照旧；
  - 与 R21 / R22 冲突时以几何等式与紧排为准（垂直对齐不得改变宽度等式与水平紧排）。

- **R28 `assembled-mod.cpp` 必须分段标注来源**（2026-12-17 用户指令）：最终产物是把 header、两个依赖 mod、
  6 个 `mod-parts` 段与 2 个 `utils` 头文件拼成一个 TU，所以**每一个拼接段都必须被来源注释夹住**，
  让人打开单个文件就能看出「这一段来自哪个源文件、是不是上游内容、是否经 patch 合并」。格式（**注释文字全部英文**，
  不允许出现中文）：

  ```cpp
  //------- source: <repo-relative path> | upstream: <yes|no> (<detail>) -------
  ... 该段的原文，内容一字不改 ...
  //------- end: <repo-relative path> -------
  ```

  - `<detail>` 取值固定：
    - 依赖 mod（`dependencies/modified-dependencies/*.cpp`）→ `yes (upstream source + dependencies/patches/<file>.patch)`；
    - `mod-parts/*.cpp`、`utils/*.hpp` → `no (hand-written in this repository)`；
    - header（`mod-parts/win-dock-mod-header.txt`）→ `no (generated header: README + mod settings substituted)`；
  - 路径一律写**仓库相对路径**（正斜杠），不用绝对路径、不用文件名简称；
  - 起止标记必须**成对且数量相等**：每个 start 之后、下一个 start 之前必须有一个对应的 end，`end` 的路径与它夹住的那一段 start 完全一致；
  - 标记由 `assemble-mod.py` 生成，**手改产物里的标记等于改产物（R2）**；重跑生成器后标记必须逐字节相同（幂等）；
  - 标记只增加注释行，**不得改变任何代码内容、顺序或空白**；token 流不得因它变化（`check_ast.py` 仍按 recipe D 判）；
  - 门禁：`python assemble-mod.py` 之后
    ① 统计 `//------- source:` 与 `//------- end:` 行数相等且等于拼接段数（当前 11：header 1 + 依赖 mod 2 + `mod-parts` 6 + `utils` 2，段数变化时同步更新）；
    ② 标记内无 CJK 字符；
    ③ 连跑两次生成器产物逐字节一致（幂等）；
    ④ `python tools/check_compile.py --release` = `COMPILES AND LINKS CLEAN`。
    任一不成立即不合格。

- **R29 提交时暂存产物必须与生成器一致**（2026-12-18 用户指令，pre-commit 硬闸门）：每次普通 `git commit` 前，
  `.githooks/pre-commit` 调用 `tools/check_generated_commit.py`，必须先把暂存区 index 的完整快照导出到隔离临时目录
  （`git checkout-index --all --prefix=<temp>/`，不得在真实工作树运行生成器），用同一份暂存源码运行仓库
  `assemble-mod.py`；staged `assembled-mod.cpp`（`git cat-file blob :assembled-mod.cpp`）的 SHA-256 必须与生成结果
  **逐字节一致**。不得用工作区未暂存文件代替 index；不一致、暂存缺失、生成器异常或超时一律非零退出拒绝提交，
  并打印两侧 SHA-256 与修复命令。修复流程：重跑 `python assemble-mod.py`，把 regenerated `assembled-mod.cpp`
  （以及其他有变化的生成产物）与对应源改动一起 `git add` 后重新 commit。钩子通过本仓
  `core.hooksPath=.githooks` 持久启用（其他 clone 运行 `python tools/install_githooks.py` 或
  `git config --local core.hooksPath .githooks`），hook/checker 随仓库提交；**不得用 `--no-verify` 绕过该铁律**
  （仓库钩子本身无法从技术上阻止 `--no-verify`，它是团队铁律禁令，不是安全边界）。验证必须含正反例与真实
  `git commit` 触发（临时克隆/隔离目录，不污染真实历史）；操作细节见
  [`docs/pre-commit-gate.md`](docs/pre-commit-gate.md)。

- **R30 最大化应用窗口底边与 dock 上下等距，且间距由 `TaskbarOffsetY` 动态推导**（2026-12-18 用户紧急指令及纠正）：
  - 定义（同屏实测 dip）：`maxBottom` = 最大化 app 窗口**可见**底边（用 DWM extended frame bounds，并以 DPI-aware 像素一致核实，排除不可见阴影/边框）；`pillTop`/`pillBottom` = dock 药丸实际可见上/下边界（边界约定：最后可见行+1，物理像素÷缩放为 dip）；`screenBottom` = 该屏画面下边界。
  - `gapTop = pillTop − maxBottom`；`gapBottom = screenBottom − pillBottom`；`delta = |gapTop − gapBottom|`。
  - **唯一目标公式**：`expectedGap = targetGap = 2 × |TaskbarOffsetY|`（dip）。`TaskbarOffsetY` 取**当前生效设置**（`g_settings.userDefinedTaskbarOffsetY` 内部为 `−abs(offsetY)` 时还原正数；`FlatTaskbarBottomCorners`/`FullWidthTaskbarBackground`/卸载忽略时为0）。本机默认6→expectedGap 12；实测 offset4→pill移到902..952、gapTop=gapBottom=8；offset6→898..948、12。**禁止任何写死的 gap 数字（6/12/24等）或固定像素补偿**；实现必须由该设置与实测 pill/screen 边界动态推导 `desiredMaxBottom = pillTop − expectedGap`。
  - 判据（保留两位小数，禁止先取整）：`gapTop > 0`（真实隔开，不贴不叠）；`delta ≤ 1 dip`；且 `|gapTop − expectedGap| ≤ 1 dip`、`|gapBottom − expectedGap| ≤ 1 dip`。任一不满足或测量缺失=FAIL。最大化窗可见内容不得触/盖 dock；非最大化窗不误移；不得改药丸/图标尺寸、z序/裁剪/假遮罩、硬编码间隙。
  - 机制最小实现：标准 AppBar 只预留工作区，让系统/应用自行计算最大化 bounds；不得直接伪造或覆盖最小化状态。必须处理最大化/还原/重复最大化、不同真实最大化 app；本机只有主屏3072×1920@200%，多显示器/其他分辨率未实测须如实标未验证。卸载或停用必须 `ABM_REMOVE` 恢复原生工作区（无额外预留时原生 work bottom 1796）。
  - 验收门禁可执行可复算：mod trace `dock-gap: … maxBottom=… pillTop=… pillBottom=… screenBottom=… gapTop=… gapBottom=… delta=… offsetY=… expectedGap=… result=OK|FAIL`（墙钟前缀）和/或 `python tools/check_dock_gap.py --trace … | --json … | --offset-y … --max-bottom … --pill-top … --pill-bottom … --screen-bottom …`，输出同名字段；PASS exit0，`gapTop≤0`、`delta>1`、`|gap−expectedGap|>1` 或测缺失均 FAIL exit非0。`--selftest` 必须覆盖合法等距+匹配 expected、相接、不等距、硬编码错误常量/offset不匹配、至少两个不同 offset（4/8 动态 expected8/16）与缺测。须真机改 `TaskbarOffsetY` 至少两次（如6→4→恢复6）验证窗口间距/门禁随设置联动，不改 TaskbarHeight/图标尺寸。

- **R31 卡片与槽位必须同步（2026-12-22 用户指令）**：
  - 每建一张任务卡，必须在**同一步**把执行槽位绑定到实际干活的 worker 会话（`update_card` 的 `slots`，槽位名取 `SLOTS.md`）；
  - 开工前核对 `list_cards` 的 `slots` 与 `list_workers` 的挂卡是否一致；槽位为空或绑错会话的卡视为**未派工**，不得开工、不得验收；
  - 换人、换阶段（dev → review）时同一步更新槽位，不许事后补。

- **R32 指针类场景必须用真实注入输入（2026-12-22 用户指令；由卡 #68 的 2×2 实测追加）**：
  - 任何「悬停 / 移出 / 图标间移动」类验收，指针位移必须用 `mouse_event`/`SendInput` 的真实注入（落点前先做一次 20–40 px 的短跳更稳），**禁用 `SetCursorPos`**：它只把光标图像挪过去，不足以触发任务栏 XAML 的 `PointerEntered`。同一臂、同一构建各测两次的实测：`SetCursorPos` 时按钮矩形内 **0 px** 变化，`mouse_event` 时 **4491–5006 px**（maxd 21–35）且出现缩略图预览弹窗。所以 `SetCursorPos` 得到的「Δ=0」只证明静止画面不抖，**不构成悬停 / 移出 / 图标间移动场景的覆盖**，该场景记**未验证**。
  - 每个指针类场景必须附「悬停确实发生」的像素证据：指针所在按钮矩形内像素变化 **>0**（本机 96×100 按钮 4491–5006 px；预览弹窗 135k px，93% 落在弹窗框内，同尺寸左右平移 423 px 的对照框为 0%），并给 UIA 命中读数（指针落在 `Taskbar.TaskListButtonAutomationPeer` 的 `bounding_rectangle` 内）与 `GetCursorPos` 实测坐标；三者缺一即未验证。
  - 预览 / 浮层窗口类名因构建而异：本机 26200 是 `Xaml_WindowedPopupClass`（标题「主机弹出窗口」）+ `ThumbnailDeviceHelperWnd`，**不存在** `TaskListThumbnailWnd`；不得用单一历史类名（`TaskListThumbnailWnd`、`*ToolTip*`）或某次 `find` 0 节点当「没有预览 / 没有视觉反馈」的否定证据。本机任务栏 XAML 岛不可 attach（`uwpspy attach` 只得到 HomeView 与文件资源管理器两个 WinUI3 根），UIA 命中是当前可用的命中臂。
  - 报告必须写明驱动方式（注入 API、起点/落点物理坐标、短跳距离）与该场景「指针确实在目标上」的证据；缺任一按未验证处理。

- **R33 不得动 `lnkfile` / `.lnk` 关联（2026-12-22 P0 事故后追加）**：
  - 任何脚本、工具、诊断步骤**禁止**删除、重命名、覆盖 `HKCR\lnkfile` 及其子键（`CLSID` / `shellex` / `NeverShowExt` / `IsShortcut`），也禁止删 `.lnk` 的默认值或 `HKCU\Software\Classes\lnkfile`；
  - `IsShortcut` 的唯一正确形态是**空 REG_SZ**（写成 `1` / `yes` 与缺失同效，都会让 `.lnk` 报 `ERROR_NO_ASSOCIATION 1155`）；需要检查时只读、只 `Write-Warning`，**不得自动修**；
  - 修复必须走最小写入：`New-ItemProperty -Path 'HKLM:\SOFTWARE\Classes\lnkfile' -Name 'IsShortcut' -Value '' -PropertyType String -Force`，**禁止**用 `Remove-Item -Recurse` / `reg delete` 重建键（会连带删掉 `CLSID` / `shellex` / `NeverShowExt`，那时 `.lnk` 连 `IShellLink` 解析都不成立）；
  - 事故背景（2026-12-22 约 09:46–10:00）：机器级 `IsShortcut` 丢失导致全系统 `.lnk` 失效，根因**未确认**；本仓代码经清查无任何 `HKCR` / `Software\Classes` 写入（`tools/deploy_windhawk.ps1` 只写 `HKLM:\SOFTWARE\Windhawk\…`；`mod-parts` 仅两处 `RegOpenKeyExW(..., KEY_READ, ...)` 只读查询：`mod-parts/top-level-variables.cpp:9`、`mod-parts/utils-apply-style-helpers.cpp:11`）。详见 `docs/todo.md` §10.1。

---

## 3. 生成器里的正则：允许什么、禁止什么

**只允许两类**：① `apply_generic_renames()` 的逐符号改名（`g_settings`→`g_settings_<mod>`、`LoadSettings()`、`ApplySettings(`、`HookTaskbarDllSymbols()`、`Wh_Mod*`、`g_taskbarViewDllLoaded`）；② 装配期同款字面替换（`LoadLibrary(L`→`GetModuleHandle(L`、`Wh_SetFunctionHookT`→`SetFunctionHook`），且必须在 `render_before_patch()` 与 `assemble-mod.py` 两处同源。

**禁止**：用 `re.sub` 做代码搬运 / 插入 / 删除；`re.DOTALL` 贪婪匹配函数体（按第一个 `}` 猜边界）；无断言的 `re.sub`。需要「正则形式」时用 `python tools/patch_to_regex.py dependencies/patches/<x>.wh.cpp.patch --out tmp/regex_x.py` 由 patch 反向生成（游标定位，避免替换全部匹配），不要手写。

---

## 4. 验收链（缺一不算完成）

1. `python assemble-mod.py` 无异常；再跑一次，`git status` 不出现新的产物改动（**幂等**）；
   产物里的分段来源标记按 R28 成对、段数一致（`python tools/check_segments.py assembled-mod.cpp`）；
2. `python tools/check_compile.py` → `COMPILES AND LINKS CLEAN`（clang `-fsyntax-only` + 真链接出 `tmp/check-mod.dll`，抓跨模块签名不匹配与缺库）；
3. 语义验收：取参考（§1）后 `python tools/check_ast.py assembled-mod.cpp tmp/assembled-mod-used.cpp` → `EQUIVALENT`；行为改动按 recipe D；
4. `python tools/check_hardcoded_geometry.py` → `NO HARDCODED GEOMETRY`；
5. `git status` 里不能出现「改了 `.wh.cpp` 却没重建 patch」；
6. 布局 / 命中 / 动效类改动附 MCP `uwpspy` 读数与录屏证据（R23），最终以 Windhawk「编译 Mod」+ 实机运行为准；
7. `python tools/check_assembled.py` 只是文本诊断（`TEXT-DIFFERS` 正常），**不是**验收标准；
8. R30：`python tools/check_dock_gap.py --selftest` 全绿；真实最大化 app 的 DPI-aware 截图+Win32/DWM visible rect+uwpspy/trace+`dock-gap:`/`check_dock_gap.py` PASS（exit0），并在真机切换 `TaskbarOffsetY` 至少两次证明 gap 与 expectedGap 联动；任何 gapTop≤0、等距/expected 超1dip 或测量缺失即 FAIL，不得验收。卸载/停用后工作区恢复原生值。

---

## 5. 标准操作（recipe）

**A. 改共享代码**：编辑 `mod-parts/…` → `python assemble-mod.py` → `python tools/check_compile.py`（必须先绿）→ 取参考后 `python tools/check_ast.py assembled-mod.cpp tmp/assembled-mod-used.cpp`。

**B. 改依赖 mod**：先把「想要的最终内容」落在 `dependencies/modified-dependencies/*.wh.cpp`（意图草稿）→ **立刻** `python tools/make_patch.py --write` 落 patch → 重生成 + 编译闸门。跳过第二步就会在下次生成时静默丢失改动。

**C. 换上游 pin / 整体重建 patch**：改 `dependencies/main.py` 的 `hash_sha` → 取参考并 `clean_dotlogs.py` 得到 clean 版 → `python tools/make_patch.py --reference tmp/assembled-mod-used-clean.cpp --write` → 重生成 + 编译 + `check_ast` 应重新等价 → 人工 review `git diff dependencies/patches`。

**D. 行为改动**：`check_compile` 必须先 CLEAN；允许 `check_ast` 报 `DIFFERENT`，但必须用 clang token diff 证明差异只有预期部分（写上一版产物用 Python 按字节写，PowerShell 的 `>` 会写成 UTF-16）。

**E. 重对齐 6 个拼接段**（明确需要时才用，会整段覆盖 `mod-parts`）：取参考 + `clean_dotlogs.py` → `python tools/align_parts.py --write tmp/assembled-mod-used-clean.cpp`。

---

## 6. 已知陷阱

- **PowerShell 重定向写 UTF-16**：`git show … > file` 会写坏，clang / python 读不了；要按字节写就用 Python 的 `open(..., "wb")` 或 `[System.IO.File]::WriteAllBytes`。
- **换行**：仓库按 LF 存；Python 写文件一律 `newline='\n'`（Windows 文本模式默认写 CRLF）。
- **并行预加载**：`PreloadModulesInParallel()` 在 `Wh_ModInit` 里用 `std::thread` + `LoadLibraryExW`；出现启动卡死先去掉它恢复串行。
- **占位日志 `Wh_Log(L".");`** 是刻意移除的调试杂音，不要加回生成器。
- **本地编译闸门**复用 `D:\Apps\Windhawk\Compiler` 的 clang++ 与 `compile_flags.txt`、`include/windhawk_api.h` 和 mod 头里的 `@compilerOptions` 库；`--no-link` 只跑语法阶段；它**不验证运行期符号解析**。
- **链接库要跟上游同步**：`@compilerOptions` 只在 `mod-parts/win-dock-mod-header.txt`，上游新增 API（如 `VerQueryValueW` 要 `-lversion`）必须补进这一行。
- **改注入用的 part 会让 patch 反向生效**：part 与生成文件必须同步改，否则 patch 会把 part 改动当差异写进去、下次生成反而撤销。
- **跨模块耦合**：两个依赖 mod 同处一个 TU 且互相引用符号（b 引用 a 的 `…_Original` 与 `HookTaskbarViewDllSymbols`）；新代码优先各自自带声明。
- **符号核对**：`tools/list_expected_symbols.py` 列符号、`tools/check_symbols.py` 拿 PDB publics 核对；它只读 publics，`private:` 成员与 `consume_*` shim 会误报，只能当诊断。
- **换 pin 移植 fork 增量**用三方合并：`git merge-file -p --diff3 新base 旧base 旧fork`，只处理冲突块。
- **clang 不在 PATH**：`check_ast.py` 依次查 `--clang`、`$CLANG`、PATH、常规定位，全找不到 **exit 2 报错**；要弱校验才加 `--text-only`。

---

## 7. 提交规范与设计取舍

- 分开提交：工具 / 生成器 / parts / 产物 / 文档，不要一个大 commit；不要 `git add -A`；commit message 用英文祈使句，正文写清「改了什么 + 怎么验证的」；推送 `git push origin main`（origin 指 GitLab）。
- 为什么这套设计：上游追 `main` + 正则做文本手术 + 版本自增是**抗漂移但不可复现、会静默失配**的；本仓刻意反其道——pin 上游 + 锁版本（可复现）、patch 显式化（可 review）、token 级验收（不靠肉眼）、命中失败就抛（不静默通过）。代价是「追上游」从自动变成显式操作（recipe C），这是 fork 该付的代价，别为省事改回 R1/R5。

---

## 8. 布局模型（widget / taskbar / tray）

`ApplyStyle` 只负责把算好的偏移套到三个组件上；**位置计算全部在 `ComputeDockLayout()`**（`mod-parts/win-dock-mod.cpp`），改布局时先读它，不要回 `ApplyStyle` 加临时修正。

三个组件都靠 **composition offset** 摆放，偏移相对各自的**布局槽位**（只有 shell 知道槽位），所以只能给相对偏移：

- `clusterWidth` = repeater 子项**跨度**（`max(right) − min(left)`，不是逐项 `ActualWidth` 相加）；`cluster` 默认起点用第一个非小组件子项的 `ActualOffset().x`（shell 不总居中，用 `root/2 − cluster/2` 会差 22 px）；
- `trayContentWidth` = 托盘子项之和；`trayGapWithWidget = TrayTaskGap + widgetWidth + (有小组件 ? kWidgetOverlapCorrection + TrayTaskGap : 0)`；`trayWidth = trayContentWidth + trayGapWithWidget`；
- `widgetWidth` = `Taskbar.TaskListButtonPanel` 的 `ActualWidth()`（本机 152）；外层 `Taskbar.AugmentedEntryPointButton` 是 216，多出的 64 是面板 `Margin: 6,0,58,0` 的右边距，**不能**当内容宽度；
- `widget.defaultStart` = **面板**的 `ActualOffset().x`（本机实测 **6**）；**不要**再加 host 的 `Margin`（44），会左偏 44 px；
- `kWidgetOverlapCorrection = -6` 是 shell 让小组件与托盘重叠的 6 px，保留具名，不要写裸 `-6`；`static_cast<int>` / `static_cast<unsigned int>` 是**刻意**复现旧截断行为，改类型前先确认不会抖；
- `WidgetLeftmost` 开着时 `trayGapWithWidget` 只等于 `TrayTaskGap`（小组件已在最左，不能再预留它的宽度），且 `dockWidth` 要加上「领先的小组件 + 其间隙」，否则托盘会从 dock 右边戳出去；
- **簇的位置只走 repeater 的 composition offset，arrange hook 纯透传**（同时用 arrange delta 与 offset 会双位移，shell 又会周期性把 offset 抹 0）；`g_taskbarClusterDeltaX` 仅历史遗留；
- 运行时用 `layout:` 日志核对：`layout: root=… cluster=… trayContent=… widget=… showDesktop=… | trayGapWithWidget=… trayWidth=… dock=… dockLeft=… | offsets tray=… cluster=… widget=…`；
- 实测基准（1536 宽屏、`WidgetLeftmost` 开、簇 353、托盘内容 244.5、面板 152）：`trayGap=10 trayWidth=254 dock=849 dockLeft=343.5`，内容区小组件 385.5..537.5 / 簇 545.5..898.5 / 托盘 908.5..1153.0，右内容边缘 1152.5；
- 重构等价性验证：用 Python 同时模拟旧内联表达式与新 `DockLayout`，20 万组随机输入（含小数宽度、有 / 无小组件、多种屏宽）必须 0 mismatch。

---

## 9. 无头 XAML 探索（替代手动 UWP Spy）

不要靠截图或手工点树猜几何——mod 自己就在 explorer.exe 里，有完整 WinRT 访问权，让它自己 dump：

```bash
python -c "import os,tempfile;open(os.path.join(tempfile.gettempdir(),'windock-dump-tree'),'w').close()"  # 上膛
# 触发一次 apply 后日志出现 xaml-dump: begin / xaml: <depth>|<class>|<name>|x=..|w=..|setw=..|margin=..|padding=.. / end
python tools/xaml_tree.py <log> [--max-depth N] [--json]   # == geometry == 段直接列 widgetDefaultStart 的候选组合
```

约定：`setw` / `seth` 是 XAML 的 `Width` / `Height`，未设置记 `-1`；`ActualOffset` 可能含也可能不含元素自己的 `Margin`，且 host button 的 offset 会被动画，判默认起点以 `TransformToVisual` 或候选枚举为准；dump 是一次性的（消费标记文件），不污染常态日志。

<!-- dsh-leader-agent:conventions:start -->
# 仓库工程约定

本节由 dsh-leader-agent 写入，作为目标项目的工程约束。它是骨架不是全部——项目特有的规则（架构不变式、目录拓扑、发布流程）在项目自己的文档里定义。

## 沟通与表达

- 注释和日志优先中文，保留专业术语；面向用户的文案遵循项目既有语言约定。
- 报告结论先行，给必要的证据与限制；不写「看起来正确」这类无法核验的判断，缺证据就说缺证据。
- 事实、推断与未验证项分开陈述；未知写未知，不用印象代替核验。
- 完整表达必要的 tradeoff 与风险，不用简洁压掉失败与阻塞。

## 注释纪律

- 默认不写注释，只在 WHY 不明显时补一句。
- 不解释代码做了什么，不引用任务背景或变更历史。
- 注释与被注释代码同生共死；删除代码时一并删除失效注释。
- 对齐文件既有注释密度与措辞风格。

## 代码风格

- 类型安全：不用 `any`，优先 `interface`，类型导入一律用 `import type`。
- 穷尽 `switch` 收口：closed union 的默认分支以 `never` 参数断言收口。
- 禁新增 `as unknown` / `<unknown>` 断言；改用类型收窄或边界校验，存量只减不增。
- `try` 只包可能抛出的那一条语句，避免 `catch` 波及无关失败。
- 平行结构保持对称：无解释的不对称视为漏抽取信号——补解释或合并。
- 标记约定：`FIXME`（阻断发布）、`TODO`（尽快处理）、`XXX`（低优先级优化）。
- 所有工具调用走原生 tool call 形式，不用文本标记模拟协议。

## 失败处理

- 配置错误与未知异常大声报错（Fail Loud），严禁静默吞错。
- 空 `catch` 必须在单行注释中写明吞没原因。
- 输入校验放在系统边界（用户输入、外部 API），内部假设不做重复防御。

## 工程判断

- 新需求先检验前提，再选实施；选解决根因的最小完整改动，不做投机泛化。
- 不为一次性操作创建抽象，不为不可能发生的场景加防御。
- 改动前先搜索既有实现，复用已有模式，最小化变更范围。
- 不做范围外的事：不顺手改无关代码，不新建不必要的文件。
- 结构取舍有多种合理解法时，先写清楚真实用法与所有权归属，再决定形态。
- 本仓未发布时，正确的基础优先于兼容垫片：重命名、改盘上格式在同一次改动内更新全部引用，不留兼容层与迁移路径。

## 状态与数据

- 状态管理遵循宿主与项目既有方案，不另建第二套状态源。
- 单一写入者原则：共享写入优先消除，确实必须共享时明确串行机制。
- 任何送入模型的数据必须能从 session log 重建；新增模型可见输入时同步补对应记录。
- 源码与产物分离：静态检查与测试解析源码，消费构建产物的检查显式声明依赖。

## 用户可见文本

- 用户可见文本走项目的国际化 key，双语文件同步维护，禁止硬编码。
- 新增文案同时补齐所有语言，缺失译文在交付前补上。

## 测试与验证

- 写测试按行为驱动：先固定期望行为，再写实现。
- 本地只跑覆盖改动面的最小证据链，不盲目跑全量套件。
- 严禁真实调用付费模型 API：运行时与工具用录制回放或脚本化替身。
- 不 mock 状态层与组件内部：状态层测纯函数，UI 基于真实 store 渲染。
- 重大缺陷修复必须固化永久回归用例，并在同批改动中记录原因。
- 测试失败就说失败并附输出；没验证就说没验证，不制造全绿假象。

## 提交与交付

- 提交前先修复再暂存最后提交；保持每个提交自洽，不把无关改动混进来。
- 推送前确认变更文件集与影响面，按改动范围选择最小验证证据。
- 独立变更拆开提交；修复引入的提交先于其传播。
- 改写历史一律 `--force-with-lease`，禁止裸 force-push。
- 不跳过 hooks、不绕过签名；hook 失败时排查并修复根因。
- 交付边界是「实现 + 验证 + 提交 + 发起评审」；合并与发布需要用户明确指令。
<!-- dsh-leader-agent:conventions:end -->
