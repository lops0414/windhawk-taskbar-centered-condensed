# dock 动画的单一时间源（R25 的设计说明）

本文说明 `mod-parts/win-dock-mod.cpp` 里 dock 水平动画的**唯一时间源**设计：为什么所有位置必须由一个
时钟推导、不能用外部量（shell 的 layout、像素、`Visual.Offset()`）当基准，以及怎么验证。

配套铁律：`AGENTS.md` §2 的 **R25**（必须遵守）、R21（药丸宽度等式）、R22（分区紧排不重叠）、
R24（零闪现跳帧）、R23（三重互证）、R15（动效不许砍）。

---

## 1. 结论先说

```
唯一时钟 = 药丸几何动画（我们自己写入的 keyframe：pFrom / pTo / start / dur / curve）
pillLeft(t), pillWidth(t) = eval(该 keyframe, t)        // 算我们自己的值，不读系统

widgetLeft  = pillLeft(t) + padding
clusterLeft = widgetLeft + widgetWidth  + widgetGap
trayLeft    = clusterLeft + clusterWidth + clusterGap
trayRight   = pillLeft(t) + pillWidth(t) − padding
```

三个分区与药丸边缘互为**解析函数**，所以任意两个元素之间的相对距离在整段过程中**恒为常数**；
不存在「谁追谁」，也就不存在回弹、闪现、首帧跳变。

## 2. 为什么不能用外部量当基准

`AGENTS.md` §8 已经写明：三个组件是靠 composition offset 摆放的，偏移相对各自的**布局槽位**，而槽位
只有 shell 知道。于是历史上所有「读一个量、再补另一个量」的方案都会踩下面三类坑（都在 2026-12-13 ~
2026-12-15 实测过）：

| 外部量 | 实际行为 | 后果 |
| --- | --- | --- |
| `TransformToVisual(root)` | 混入祖先 composition 偏移；同一 apply 里能给出 −28.38 而实际是 411.5；跨 visual 树还可能返回 `1.#INF` | 用它对账会把「合成后的值」当「布局值」，永远差一帧 |
| `Visual.Offset()` | 只返回**基值**，不含正在跑的动画当前值 | 读到的永远是动画起点/终点，不是当前帧 |
| `TryGetAnimationController().Progress()` | 在本机这条 offset 动画上**恒为 0** | 用它算进度会让元素停在 `from`（曾把 widget 甩到药丸外） |
| shell 的 layout（`ActualOffset` 链） | 在**两次 apply 之间**瞬跳（实测 575.5 ↔ 551.5，24 dip） | 我们只在下一个 apply 才看到它，那一帧画面已经错了；之后补回来就成了「先跳 24、再用 200 ms 抹平」的回弹 |
| 像素/截图像素 | 每帧一次截屏不可行，且有半透明、抗锯齿、描边干扰 | 不能当时钟 |

2026-12-15 用户对这条路线下的判定是「**我们不是龟兔赛跑**」——追 shell 的动画本身就是错的方向。

## 3. 实现要点

1. **药丸的位置动画与宽度动画必须同曲线、同 start**。居中布局下
   `pillLeft(t) = (rootWidth − pillWidth(t)) / 2`，两者天然同步，不需要额外对齐；
2. **药丸宽度由 R21 的等式决定**：`dockWidth = padding*2 + widgetWidth + clusterWidth + trayWidth`
   （四项实测，禁止墨迹内缩补偿）；
3. 段内 `widgetWidth / clusterWidth / trayWidth` **冻结**在当前 model 值，不随 shell 的 layout 变化；
4. 每帧对三类载体各做**一次绝对写**（写推导值，不是增量、不是补偿值）；禁止 tick 里写增量；
5. **不再吸收 shell 的 layout 跳变**：我们不拿它当基准，它跳它的，我们的坐标系由 `pillLeft(t)` 定义；
6. 段结束时（`t ≥ start + dur`）三者同时落在 model 端点，随后不再写。

## 4. 验证方法（三重互证，见 R23）

1. **录屏逐帧**（30 fps）量 11 个量：`pl`、`pill_right`、`pill_width`、`widget_left`、`widget_right`、
   `cluster_left`、`cluster_right`、`tray_left`、`tray_right`、`clock_right`、以及两个 `gap`；
2. **mod trace**：每帧一行 `rig:` 打出由时钟推导的 11 个值 + 两个 gap，用于和录屏逐帧对齐；
3. **uwpspy**：稳态与关键过渡帧用 `screen_rect` / `visual_screen_rect` 读布局与合成偏移。

判定：
- 任意两个被测元素之间的**相对距离**在整段内漂移 ≤0.5 dip；
- R24 的三条闪现判据（孤立离群帧、反向帧、过短段）全为 0；
- 非运动项（`pad_left`/`pad_right`/两个 `gap`）相邻帧 `|Δ| ≤2 dip`；
- `pad-eq` 的 `sum == dockWidth == painted`、R22 的两个 gap 为正。

## 5. 常见误用（写在这里避免重复踩）

- ❌ 「读 layout、算差值、把差值吸收进 `from`」——仍然是追外部量；layout 在 apply 之间跳，我们只能事后补。
- ❌ 「tick 里读 layout 判变化再重 arm」——消费级实现里 layout 只在 apply 边界变，判据永不触发（实测
  3 s 场景里 `rearm` 行数为 0）。
- ❌ 「用药丸的 `Visual.Offset()` 求当前值」——只拿到基值。
- ❌ 「为了对齐把 250 ms 拉长、或把 `cubic-bezier` 换线性」——那是拿产品行为当补偿手段，违反 R15。
- ✅ 「把 `pillLeft(t)`/`pillWidth(t)` 当唯一输入，其余全部推导」——这才是 R25。
