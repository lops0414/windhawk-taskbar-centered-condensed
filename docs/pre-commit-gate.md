# Pre-commit 生成产物硬闸门（card #55 / AGENTS.md R29）

本闸门是 [`AGENTS.md`](../AGENTS.md) §2 **R29** 的实现。普通 `git commit` 前强制校验：**暂存区（index）里的 `assembled-mod.cpp` 原始字节 SHA-256** 必须等于从**同一份 index 完整快照**重新运行 `assemble-mod.py` 得到的 `assembled-mod.cpp` 字节 SHA-256。不一致、暂存缺失、生成器非零退出/超时/未产出文件时一律非零拒绝提交。

## 文件

| 路径 | 职责 |
| --- | --- |
| `.githooks/pre-commit` | Git 钩子入口（POSIX sh，LF，index 中模式 `100755`）。定位 worktree 与可用 Python 3，然后 `exec` 检查器。支持 `WIN_DOCK_PYTHON` 覆盖解释器。 |
| `tools/check_generated_commit.py` | 闸门实现，仅用 Python 标准库。用 `git cat-file blob :assembled-mod.cpp` 读暂存原始字节；`git checkout-index --all --prefix=<temp>/` 导出 index 全量快照到系统临时目录；用 `sys.executable` 在快照内运行仓库 `assemble-mod.py`；比较两个 SHA-256。 |
| `tools/install_githooks.py` | 最小安装脚本：只执行 `git config --local core.hooksPath .githooks` 并回读校验，不写全局配置。 |
| `.gitattributes` | 让钩子与新增 Python 工具在 Windows `core.autocrlf=true` 下仍按 LF 检出（CRLF 会破坏 sh 的 shebang）。 |
| `docs/pre-commit-gate.md` | 本文档：用法、判定口径、环境变量、修复命令与局限。 |

## 判定流程（fail-closed）

1. 读取暂存 blob：`git cat-file blob :assembled-mod.cpp`，失败即拒绝（没有暂存产物）。
2. 在系统临时目录创建空目录，在仓库根目录执行 `git checkout-index --all --prefix=<temp>/`，导出的是 **index 全量快照**，不是工作区。若临时目录意外落在 worktree 内直接报错拒绝。
3. 以 `cwd=<temp>`、`[sys.executable, "<temp>/assemble-mod.py"]` 运行生成器。子进程环境移除 `GIT_DIR` / `GIT_WORK_TREE` / `GIT_INDEX_FILE` 等仓库定位变量，并设置 `GIT_CEILING_DIRECTORIES`，使生成器内部的 `git apply` 只作用于临时快照，不会触碰真实仓库或索引。真实工作树里的 `assembled-mod.cpp`、`mod-parts/`、`README.md` 等都不会被改写。
4. 生成器退出码非零、超时、启动失败，或没有写出 `assembled-mod.cpp`：拒绝，并打印退出码、stdout/stderr 尾部摘要。
5. 分别计算暂存 blob 与快照生成文件的 SHA-256，不一致则拒绝并打印两侧 SHA-256、字节数与修复命令；一致才 exit 0 放行。
6. 临时快照退出时自动清理。

判定只认 index。工作区未暂存的修改（包括对 `assembled-mod.cpp` 或源文件的修改）不参与判定；反之工作区磁盘文件看起来正确、index 里是旧产物也会被拒绝。

## 安装（每个 clone 一次）

```powershell
python tools/install_githooks.py
# 等价手工命令：
git config --local core.hooksPath .githooks
```

验证：

```powershell
git config --local --get core.hooksPath   # 应输出 .githooks
python tools/check_generated_commit.py    # 直接运行检查器，0 = 当前 index 一致
```

不写全局配置、不引入新依赖。钩子与检查器作为跟踪文件提交进仓库后，其他 clone 才有完整工具链：钩子和检查器从工作区/版本库检出文件执行，`assemble-mod.py` 则必须存在于暂存快照中（未跟踪/未暂存进 index 会报 `missing generator in index`）。其他 clone 拉取提交后执行上面安装命令即可持久启用；新建 worktree 提交时同样读取 repository-local 的 `core.hooksPath=.githooks`。

## 环境与依赖

- Python 3（`tools/check_generated_commit.py` 只用标准库；钩子按 `python3` → `python` → `py -3` 顺序找可用解释器）。可用 `WIN_DOCK_PYTHON=<python.exe 路径>` 指定。
- 生成器自身的运行依赖与原仓库一致：`requests`、`art`，并能访问 `assemble-mod.py` / `dependencies/main.py` 里固定的 pinned `raw.githubusercontent.com` 上游 URL。生成器每次都会下载 pinned 上游并应用 `dependencies/patches/*.patch`。离线或上游下载失败会按 fail-closed 拒绝提交，不会回退为比较工作区文件。
- `WIN_DOCK_GENERATOR_TIMEOUT`：生成器超时秒数，默认 `300`，必须为正有限数；非法值直接报错拒绝。

## 被拒绝时怎么修

从仓库工作区执行（确认工作区里只有你打算提交的源改动）：

```powershell
python assemble-mod.py
git add assembled-mod.cpp
git commit
```

生成器还会重写其他产物：若 `git status` 显示 `README.md`、`dependencies/modified-dependencies/*.wh.cpp` 或 `mod-parts/mod-build-version.txt` 有变化，按 R2 一并 `git add` 这些明确路径。注意闸门按 index 重新生成：若工作区混有未暂存的源改动，先整理暂存区（只暂存本次提交的源），再运行生成器，否则新生成的产物会包含未暂存改动而继续不匹配。

反例输出示例（实测）：

```
pre-commit generated-artifact gate: REJECT (staged assembled-mod.cpp does not match generator output)
  staged index blob sha256:      <staged-sha> (<n> bytes)
  regenerated from index sha256: <generated-sha> (<m> bytes)
  ...
Fix (run from the repository worktree):
  python assemble-mod.py
  git add assembled-mod.cpp
  git commit
```

## 局限与绕过

- **`--no-verify` / `-n` 可绕过（技术局限）**：`git commit --no-verify` 会跳过所有 pre-commit 钩子，包括本闸门；仓库内钩子无法从技术上阻止，除非服务端/CI 再校验一次。**R29 铁律禁止使用 `--no-verify` 绕过该闸门并交付坏产物。** 同样，`git commit-tree` 等底层 plumbing 不跑钩子。
- 本闸门只比较 `assembled-mod.cpp` 字节；其他生成产物（README Options、依赖 `.wh.cpp`、版本文件）是否同步仍依赖仓库验收链/人工 `git add`，不在本闸门比较范围内。
- 钩子内会真实运行完整生成器（含网络下载、patch、装配）；每次正常提交约数秒，取决于网络。生成器失败/超时会拒绝提交而不是放行。
- 在 Windows Git Bash + Git for Windows 2.52.0 下实测；脚本本身为 POSIX sh + 跨平台 Python，但其他平台未在本卡实测。
- 自测全部在临时克隆中执行，未在真实仓库历史里制造坏提交；详见 `docs/todo.md` 卡 #55 记录。
