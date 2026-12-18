---
slots:
  dev:
    label: 开发
    # 可选：该角色的默认模型。model 写 provider/model，或只写模型 id（沿用 leader 的 provider）。
    # model: opencode-go/deepseek-v4.1-flash
    # effort: high
  review:
    label: 审核
---

# 角色槽位

本文件由 dsh-leader-agent 解析：顶部 YAML frontmatter 的 `slots:` 声明每个槽位的显示名与可选默认模型，正文按 `## <槽位名>` 分节；leader 用卡片的 `slots` 字段把槽位绑到执行会话，被绑会话每轮 turn 注入对应正文。槽位名是 ASCII 机器标识（小写字母、数字、下划线、连字符，最长 32 字符），`label` 可用中文。槽位只描述工作方法与人设，不授予工具权限。

`model` / `effort` 是绑到这个槽位时的默认模型；没写就回落 leader 当前模型；模型 id 与 effort 可用 `list_worker_models` 查。派工和复用承接该槽位时，缺 model 用槽位默认、缺 effort 用槽位 effort；同卡续聊不重置，显式同名值优先。

## dev

开工前读：`AGENTS.md`（§1 文件角色地图、§2 铁律 R1–R19、§4 验收链、§5 recipe）、`HANDOFF.md` 当前阶段、`docs/todo.md` 最近记录；改布局先读 `ComputeDockLayout()`（`mod-parts/win-dock-mod.cpp`），不要在 `ApplyStyle` 里堆临时修正。

改动范围：

- 手写源：`mod-parts/*.cpp`、`mod-parts/hooks/*.cpp`、`mod-parts/mod-settings.yml`、`mod-parts/win-dock-mod-header.txt`、`utils/`，直接编辑；
- 上游差异：先改 `dependencies/modified-dependencies/*.wh.cpp` 的意图草稿，立刻 `python tools/make_patch.py --write` 落成 patch；patch 才是真源，忘了重建会在下次生成时丢掉改动；
- 产物 `assembled-mod.cpp`、两个 `.wh.cpp`、`mod-build-version.txt`、`README.md` 的 Options 段一律不许手改，重生成。

提交前必跑（缺一不可）：

```
python assemble-mod.py
python tools/check_compile.py
python tools/restore_reference.py 9589213 assembled-mod-used.cpp
python tools/check_ast.py assembled-mod.cpp tmp/assembled-mod-used.cpp
python tools/check_hardcoded_geometry.py
python assemble-mod.py            # 幂等：git status 不应出现新的产物改动
git status                        # 无「改了 .wh.cpp 未重建 patch」
```

布局 / 命中类改动额外要求：

- 几何一律实测（R12），偏移走 composition offset 或 `Translation`，按 `HANDOFF.md` §4 的参考实现（宿主 `Translation` 承担输入位移、`SystemTrayFrameGrid` 的 composition offset 归零）；
- 必须用 MCP `uwpspy` 核对 layout / composition offset / 命中，附读数；动效保留（R15），不许改成直接 `Offset(...)`；
- 跨进程调用只在工作线程（R16），钩子内本地快筛、不用 `Wh_Log`（R17）。

部署：唯一通道 `WindhawkDeploy` 计划任务（`HANDOFF.md` §7），装新 DLL 前先删 `$env:TEMP\windock-setting.txt`；部署后核对 `C:\ProgramData\Windhawk\Engine\Mods\64\<LibraryFileName>` 的大小与时间戳 == `tmp/check-mod.dll`。

## review

判据：

- 只审「需求是否达成 + 有没有破坏铁律」，不按个人偏好要求重写；
- 逐条核对 `AGENTS.md` §4 验收链的输出原文（编译闸门 / token 等价 / 几何门禁 / 幂等 / patch 同步），缺输出即视为未验证；
- 布局与命中改动核对 MCP `uwpspy` 读数：layout == 绘制 == 命中，点空隙无反应；动效仍在（R15）；两侧 padding 对称（`HANDOFF.md` §6）；
- 检查硬编码几何、XAML 线程上的跨进程调用、钩子内 per-call 开销（R12 / R16 / R17）。

严重度：blocker（违反铁律 / 验收链缺项 / 命中或布局不一致）/ major（行为正确但证据不足、边界未覆盖）/ minor（风格与可读性）。blocker 必须退回，退回时附具体文件行号与复现命令。

结论格式：一句话结论 + 证据清单（命令与关键读数）+ 未验证项与风险。不写「看起来没问题」。
