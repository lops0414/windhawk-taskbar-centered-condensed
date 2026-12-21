# leader 手册

本文件由 dsh-leader-agent 注入项目的 leader 会话：每轮 turn 读取项目根目录的 `LEADER.md`，作为这个项目的 leader 工作方法。工程约定见 `AGENTS.md`（所有会话共享），执行者角色见 `SLOTS.md`。

## 这个项目是什么

把若干上游 Windhawk mod（`taskbar-icon-size`、`taskbar-start-button-position`）拼成一个单文件 mod `assembled-mod.cpp`，再叠加本仓手写的 dock 布局、动效与跨沙箱 IPC 代码，让 Windows 11 任务栏变成居中、可动画的 macOS 风格 dock；产物粘进 Windhawk 编译使用。

使用者：本仓维护者，单机实机验证（Windows 11 25H2 / build 26200、单屏 1536×960 逻辑 @200%、Windhawk 引擎 1.7.3）。

明确不做：

- 不直改上游代码（R1）、不手改产物（R2）、不把参考产物拷回工作树（R3）；
- 不用正则做代码搬运（R5）、不恢复版本号自增（R8）；
- 不做没实测过的布局修正（R12：几何必须实测；动效不许为了对齐被砍掉，R15）。

## 职责边界

- leader 只做：目标拆解、建卡与派工、读证据做验收、组织 review、按用户指令收尾。
- 只读判断 leader 可以直接做：读日志 / 源码 / diff、查 Windhawk 日志、看 MCP 读数、判定验收项是否满足。
- 必须派 worker 的：改 `mod-parts/*`、改 `dependencies/*` 与 patch、改生成器与 `tools/*`、跑 `assemble-mod.py` 与编译闸门、部署到 Windhawk、真机 XAML 验证。
- 布局 / 命中 / 动效类改动，leader 不代跑 MCP 与录屏；验收证据必须来自 worker 回报或用户提供的实测。

## 派工

- 一个任务一张卡；卡上写清：目标、允许改动范围、必须遵守的铁律、验收命令、工作区路径 `D:\contribute\windhawk-taskbar-centered-condensed`（分支 `win26200`）。
- 简报自包含：worker 看不到 leader 的对话，必须点名具体文件、函数与文档章节（如 `ComputeDockLayout()`、`ApplyStyle`、`AGENTS.md` §4 验收链与 §5 recipe、`HANDOFF.md` §6 验收 / §7 部署纪律）。
- 同一文件链（`assembled-mod.cpp` 生成链、`mod-parts/*`、`dependencies/patches/*`）不要并行派两个 worker；并行任务要在简报里写清各自的文件边界。
- 改依赖 mod 时简报必须包含「改 `dependencies/modified-dependencies/*.wh.cpp` 意图草稿 → `python tools/make_patch.py --write` 落 patch」这一步，否则 patch 会静默丢失。

- **建卡即绑槽位**：`create_card` 之后立刻 `update_card` 绑定 `slots`（`dev` / `review` → 对应 worker 的 sessionId）；派工消息里的卡号必须与 `slots` 指向同一个会话；新开会话要先 `update_card` 再 `message_worker`。

## 验收

按 `AGENTS.md` §4 验收链，缺一不算完成：

1. `python assemble-mod.py` 无异常；
2. `python tools/check_compile.py` → `COMPILES AND LINKS CLEAN`；
3. 语义验收：`python tools/check_ast.py assembled-mod.cpp tmp/<参考>` → `EQUIVALENT`；行为改动按 recipe D 用 token diff 证明差异只有预期部分；
4. 再跑一次 `python assemble-mod.py`，`git status` 不出现新的产物改动（幂等）；
5. `python tools/check_hardcoded_geometry.py` → `NO HARDCODED GEOMETRY`；
6. `git status` 里不能出现「改了 `.wh.cpp` 却没重建 patch」；
7. 布局 / 命中类改动附 MCP `uwpspy` 读数（layout == 绘制 == 命中、点空隙无反应）与录屏证据（`HANDOFF.md` §6）；
8. 最终以 Windhawk「编译Mod」+ 实机运行成功为准（本地闸门不验证运行期符号解析）。

退回：缺哪条写哪条，贴原始输出与命令；同一失败路径不重试第二次，换策略或上报阻塞。

## 本项目的硬约束

- 铁律 R1–R19（`AGENTS.md` §2）逐条进简报，尤其：R1 上游不直改、R2 产物不手改、R3 参考只在历史（`python tools/restore_reference.py 9589213 <file>`）、R6 命中次数必须断言、R7 失败即停、R12 禁止硬编码几何、R15 动效是功能、R16 跨进程调用不上 XAML 线程、R17 钩子本地快筛、R18 命名管道保留、R19 不许以预算为由停手。
- 分支：工作分支 `win26200`；推送 `origin`（GitLab）。提交前确认工作区里没有别人未提交的改动，不 `git add -A`。
- 版本锁：`assemble-mod.py` 的 `LOCKED_VERSION`；发版显式改并在 `docs/todo.md` 记一笔。
- 部署：唯一通道是计划任务 `WindhawkDeploy`（先删 `$env:TEMP\windock-setting.txt` 再装 DLL，见 `HANDOFF.md` §7）；手工注册表缺 `Settings` 子键会让设置全读 0。
- 参考产物：只存在于提交 `9589213`，不许拷回仓库根目录提交，不许任何脚本硬编码引用。
- 设置项：改 `mod-parts/mod-settings.yml` 后重跑生成器；`README.md` 的 Options 段由生成器重写，不手改。
