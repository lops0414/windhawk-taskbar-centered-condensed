# AGENTS.md — 本仓库的操作守则

给任何在本仓库里干活的 agent（包括未来的我）。**动手之前先读完本文件**，再读 `todo.md` 的「完成情况 / 功能改动记录」。

本仓库的目标：把若干上游 Windhawk mod 拼成一个单文件 mod，并且**可复现、可验证、差异显式**。

---

## 1. 文件角色地图（谁生成、谁能改）

| 路径 | 角色 | 能手改吗 | 唯一正确入口 |
| --- | --- | --- | --- |
| `assembled-mod-used.cpp` | **冻结参考**：正在使用的 mod 产物，**已从工作树移除**，只存在于 git 历史 | ❌ | `python tools/restore_reference.py 9589213 assembled-mod-used.cpp`（见 §1.1） |
| `assembled-mod-used-clean.cpp` | 参考的清理版（去掉 `Wh_Log(L".");`），验收与 patch 基准，**已从工作树移除** | ❌ | 先取原始参考：`python tools/restore_reference.py 9589213 assembled-mod-used.cpp`，再 `python tools/clean_dotlogs.py tmp/assembled-mod-used.cpp tmp/assembled-mod-used-clean.cpp` |
| `dependencies/patches/*.wh.cpp.patch` | **唯一真源**：相对 pinned 上游的语义差异 | ✅（优先用工具重建） | `python tools/make_patch.py --write` |
| `dependencies/main.py` | 依赖 mod 生成器：下载 pin → 通用改名 → 注入 parts → 装配期同款符号替换 → 保存 → `git apply` patch | ✅ 谨慎 | 见 §5 recipes |
| `dependencies/modified-dependencies/*.wh.cpp` | 生成产物（= 上游 + 本仓差异） | ❌ 直接改只是"意图草稿"，必须立刻重建 patch | recipe B |
| `mod-parts/*.cpp`、`mod-parts/hooks/*.cpp` | 手写共享源（注入进依赖 mod，或被装配器拼接） | ✅ | 直接编辑 |
| `mod-parts/mod-settings.yml` | 设置项定义，驱动 `README.md` 的 Options 表 | ✅ | 改完跑生成器 |
| `mod-parts/win-dock-mod-header.txt` | mod 头模板（`{read_me_contents}` / `{mod_settings}` / `{version_code}`） | ✅ | 同上 |
| `mod-parts/mod-build-version.txt` | 版本号，锁定值 | ❌ 由生成器写 | 改 `assemble-mod.py` 的 `LOCKED_VERSION` 或 `--version` |
| `assembled-mod.cpp` | 最终产物（粘进 Windhawk 编译验证） | ❌ | `python assemble-mod.py` |
| `README.md` | 生成器每次都重写 Options 段 | ⚠️ 只在 Options 段以外可手改 | 改 `mod-settings.yml` |
| `tools/*.py` | 工具，每个都自带自检 | ✅ | 改动时必须保留自检逻辑 |
| `tmp/` | 忽略目录，草稿/探测文件放这里 | — | — |

生成链：

```
dependencies/main.py:  download(pin) → apply_generic_renames → inject_parts
                       → 装配期同款字面替换 → save → git apply patch
assemble-mod.py:       header(README + mod-settings) + 两个依赖 mod + 6 个 mod-parts
                       → 两处全局字面替换 → assembled-mod.cpp
```

### 1.1 参考快照（不在工作树里）

两个参考产物已经从工作树移除，需要时必须从 git 历史取，**不要把它们拷回仓库根目录提交**：

```bash
# 推荐：按字节写出（PowerShell 的 > 重定向会写成 UTF-16，见 §6）
python tools/restore_reference.py 9589213 assembled-mod-used.cpp            # -> tmp/assembled-mod-used.cpp
python tools/restore_reference.py 9589213 assembled-mod-used-clean.cpp      # -> tmp/assembled-mod-used-clean.cpp
python tools/restore_reference.py 9589213 assembled-mod-used.cpp --out tmp/ref.cpp   # 指定输出

# 等价的原生写法（注意编码）
git show 9589213:assembled-mod-used-clean.cpp
```

`9589213` 是"参考产物最后存在的提交"（`docs: add AGENTS.md maintenance rules`）。历史不可变，这个哈希长期有效；`tmp/` 已在 `.gitignore` 里，取出来放那儿即可。

---

## 2. 铁律

- **R1 上游不得直改**：凡是"拉取来的内容"（`download()` 的结果），一律不许直接改；一切上游差异必须落在 `dependencies/patches/*.wh.cpp.patch`。
- **R2 产物不得手改**：`assembled-mod.cpp`、两个 `.wh.cpp`、`mod-build-version.txt`、`README.md` 的 Options 段，以及从历史取出的参考副本都是产物。改了立刻重生成，不许让手改停留在产物里。
- **R3 参考只在历史里**：`assembled-mod-used.cpp` / `assembled-mod-used-clean.cpp` 已从工作树移除，仅存在于提交 `9589213`（见 §1.1）。不许把它们拷回仓库根目录并提交；不许任何脚本把它们当默认路径——所有工具必须显式传参，取用一律走 `tools/restore_reference.py`。`assembled-mod-used.cpp` 本身永久冻结、永不修改。
- **R4 patch 只装语义改动**：格式、注释、空行、缩进、占位日志一律不进 patch。`tools/make_patch.py` 用 clang token 流过滤，禁止手工往 patch 里塞这类行。
- **R5 禁止新增正则屎山**：见 §3。
- **R6 命中次数必须断言**：所有 `re.sub` 改代码的地方用 `re.subn` 并检查 `count == 1`，否则抛异常。禁止静默跳过。
- **R7 失败即停**：下载失败、patch 缺失、`git apply` 失败、断言不成立，全部抛异常中止。禁止 `try/except` 吞掉后打印一行继续（旧版生成器就是靠吞异常显得"构建成功"）。
- **R8 版本锁**：不得恢复自动自增版本号；发版时显式改 `LOCKED_VERSION` 或传 `--version`，并在 `todo.md` 记一笔。
- **R9 验收口径**：**语义（token）等价 ≥ 文本等价**。文本不同是允许的，但必须能证明"只差格式"或"只差本次预期改动"。
- **R10 提交前跑完整验证链**，并把结果写进 commit message。

---

## 3. 生成器里的正则：允许什么、禁止什么

**允许的两类（仅此两类）**

1. `apply_generic_renames()` 的逐符号改名：`g_settings`→`g_settings_<mod>`、`LoadSettings()`、`ApplySettings(`、`HookTaskbarDllSymbols()`、`Wh_ModInit/AfterInit/BeforeUninit/Uninit`、`Wh_ModSettingsChanged`、`g_taskbarViewDllLoaded`。目的是防止拼接后符号冲突。
2. 装配期同款字面替换：`LoadLibrary(L`→`GetModuleHandle(L`、`WindhawkUtils::Wh_SetFunctionHookT`→`SetFunctionHook`。**必须在 `render_before_patch()` 与 `assemble-mod.py` 两处保持同源**，否则 patch 会对不上。

**禁止**

- 用 `re.sub` 做代码搬运 / 插入 / 删除（旧 `format_content` 那套：整段替换函数体、删重复 helper、往文件里塞几百行字符串）。
- `re.DOTALL` 贪婪匹配函数体（`r"void Foo\(\) \{.*?}"` 这种按第一个 `}` 猜边界）。
- 无断言的 `re.sub`（命中 0 次也不报错）。

**需要"正则形式"时**

```bash
python tools/patch_to_regex.py dependencies/patches/<x>.wh.cpp.patch --out tmp/regex_x.py
```

由 patch 反向生成等价的查找/替换步骤（用游标定位，避免 `re.sub` 替换全部匹配）。当前 a = 1 步、b = 19 步，且已验证能逐字节重建打补丁后的文件。**不要手写这类代码。**

---

## 4. 验收链（缺一不算完成）

1. `python assemble-mod.py` 成功，无异常；
2. 先取参考（§1.1），再 `python tools/check_ast.py assembled-mod.cpp tmp/assembled-mod-used.cpp` → **EQUIVALENT**（若本次改动本来就改行为，见 recipe D）。注意：只要仓库当前的产物里已经含行为改动（例如并行预加载），这条相对"在用 mod"就会报 `DIFFERENT`，此时改用 recipe D 的 token diff 证明差异仍只有那几处，并把结论写进 commit message；
3. **幂等**：再跑一次 `python assemble-mod.py`，`git status` 不出现新的产物改动；
4. `git status` 里不能出现"改了 `.wh.cpp` 却没重建 patch"；
5. `python tools/check_assembled.py` 只是文本诊断，**不是**验收标准；
6. 最终以 Windhawk「编译Mod」成功为准——token 等价不等于编译通过（预处理器/宏续行层面仍可能有差）。

---

## 5. 标准操作（recipe）

**A. 改共享代码（parts / 设置 / 头模板）**

```bash
# 编辑 mod-parts/...
python assemble-mod.py
# 参考不在工作树里，先取一次（§1.1），之后复用 tmp/ 里的副本
python tools/restore_reference.py 9589213 assembled-mod-used.cpp
python tools/check_ast.py assembled-mod.cpp tmp/assembled-mod-used.cpp
```

**B. 改两个依赖 mod（patch 管理）**

```bash
# 1) 先把"想要的最终内容"落在生成文件上（这是意图草稿，不是真源）
#    编辑 dependencies/modified-dependencies/a_taskbar-icon-size.wh.cpp 或 b_taskbar-start-button-position.wh.cpp
# 2) 立刻把差异落成 patch（默认模式以当前 .wh.cpp 为准）
python tools/make_patch.py --write
# 3) 重生成 + 验收
python assemble-mod.py
python tools/check_ast.py assembled-mod.cpp tmp/assembled-mod-used.cpp
```

不要跳过第 2 步：`.wh.cpp` 是产物，patch 才是真源，忘了重建就会在下次生成时丢掉你的改动（`make_patch.py` 默认以当前文件为准，就是为了避免"悄悄丢弃"）。

**C. 换上游 pin / 整体重建 patch**

```bash
# 1) 改 dependencies/main.py 的 build_mods() 里的 hash_sha
# 2) 取参考并整体重建两个 patch
python tools/restore_reference.py 9589213 assembled-mod-used.cpp
python tools/clean_dotlogs.py tmp/assembled-mod-used.cpp tmp/assembled-mod-used-clean.cpp
python tools/make_patch.py --reference tmp/assembled-mod-used-clean.cpp --write
# 3) 重生成 + 语义验收（此时输出应当重新等价于在用 mod）
python assemble-mod.py
python tools/check_ast.py assembled-mod.cpp tmp/assembled-mod-used-clean.cpp
# 4) 人工 review patch 的语义增量
git diff dependencies/patches
```

**D. 行为改动（本次就是要改变行为）**

允许 `check_ast` 报 DIFFERENT，但必须证明差异只有预期部分：

```python
# 用 python 取上一版产物并做 clang token diff（PowerShell 的 > 会写成 UTF-16，见 §6）
# 只允许出现预期的 insert/replace opcode，其余 token 流必须完全一致
```

**E. 重建 clean 参考 / 拼接段**

```bash
# 从历史取原始参考，再清理成比对基准（两条产物都落 tmp/）
python tools/restore_reference.py 9589213 assembled-mod-used.cpp
python tools/clean_dotlogs.py tmp/assembled-mod-used.cpp tmp/assembled-mod-used-clean.cpp

# 只在明确要重新对齐 6 个拼接段时用，会整段覆盖 mod-parts
python tools/align_parts.py --write tmp/assembled-mod-used-clean.cpp
```

---

## 6. 已知陷阱

- **PowerShell 重定向**：`git show ... > file` 写出 UTF-16，clang/python 会读坏。要写字节用 Python（`open(...,"wb")`），或 `New-Object System.Text.UTF8Encoding($false)`。
- **换行**：仓库按 LF 存。Python 写文件一律 `newline='\n'`；`save()` 已经这么做。
- **Windows 文本模式**：`open(..., "w")` 在 Windows 上会把 `\n` 写成 CRLF，别依赖默认行为。
- **`check_assembled.py`**：只报文本差异，`TEXT-DIFFERS` 是正常现象。
- **并行预加载**：`PreloadModulesInParallel()` 在 `Wh_ModInit` 里用 `std::thread` + `LoadLibraryExW`。若出现启动卡死（理论上只在调用线程持加载器锁时发生），第一件事是去掉这个调用恢复串行。
- **占位日志**：`Wh_Log(L".");` 是刻意移除的调试杂音；不要把它们加回生成器。
- **取参考产物**：只用 `python tools/restore_reference.py <commit> <path> [--out <file>]`；它按字节写文件，能避开 PowerShell 的 UTF-16 坑。参考产物不要拷回仓库根目录提交。
- **clang 不在 PATH**：`check_ast.py` 依次从 `--clang <path>`、`$CLANG`、PATH、常规定位（`~/opt/llvm/bin/clang.exe`、`C:\Program Files\LLVM\bin\clang.exe` 等）查找 clang；全找不到时**直接 exit 2 报错**，不会静默降级。要临时用弱校验才加 `--text-only`。
- **把上一版产物存成 UTF-8 文件**：`git show HEAD:assembled-mod.cpp > tmp/x.cpp` 在 PowerShell 下会写成 UTF-16，必须用 Python 或 `[System.IO.File]::WriteAllBytes`。

---

## 7. 提交规范

- 分开提交：工具 / 生成器 / parts / 产物 / 文档，不要一个大 commit。
- 不要 `git add -A`：产物和草稿容易混进同一个 commit。
- commit message 用英文祈使句，正文写清"改了什么 + 怎么验证的"。
- 推送：`origin` 指向 GitLab（HTTPS），`git push origin main`。

---

## 8. 出坑备忘（为什么是这套设计）

上游原作者的做法是：`hash_sha="refs/heads/main"`（永远追最新）+ 用正则替换做文本手术 + 每次构建自增版本号。这套东西**抗漂移**（正则按内容锚定，上游挪了行号也命中），但**不可复现、会静默失配**：上游一改，正则命中 0 次也不报错，生成器"成功"输出一份错的 mod。

本仓库刻意反过来做：

1. **pin 上游**（`c4d4cec` / `862ba36`）+ 锁版本 → 可复现；
2. **patch 显式化差异** → 改了什么一眼可 review；
3. **token 级语义验收** → 不靠肉眼看 diff；
4. **命中失败就抛** → 不让错误静默通过。

维护代价是"追上游"从自动变成显式操作（recipe C）。这是 fork 该付的代价，别为了省事把 R1/R5 改回去。
