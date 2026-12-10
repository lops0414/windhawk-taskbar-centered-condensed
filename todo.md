> 维护守则见 `AGENTS.md`：文件角色地图、铁律 R1–R10、验收链、标准操作 recipe。**动手前先读它。**

描述：
assembled-mod.cpp是由运行assemble-mod.py得到，a_taskbar-icon-size.wh.cpp和b_taskbar-start-button-position.wh.cpp是由
运行main.py得到

约束：
禁止修改assembled-mod-used.cpp
禁止直接对assembled-mod.cpp、a_taskbar-icon-size.wh.cpp和b_taskbar-start-button-position.wh.cpp修改
你可以找到被合并进去的源文件进行修正错误，或者对assemble-mod.py生成器文件进行修改
禁止再任何脚本中硬编码引用assembled-mod-used.cpp，最后是要移除assembled-mod-used.cpp的，不准依赖它
（已执行：assembled-mod-used.cpp 与 assembled-mod-used-clean.cpp 都已移出工作树，只存在于提交 9589213；
 需要时用 python tools/restore_reference.py 9589213 <文件名>，详见 AGENTS.md §1.1）

注意：
首先先对assembled-mod-used.cpp使用clang系列工具清除掉所有Wh_Log(L".")，生成assembled-mod-used-clean.cpp, 避免你始终两文件对比收敛不了，还有要在生成器脚本暂时锁定版本
不然运行assemble-mod.py会增加@version 1.4.251版本号

目标：
直到运行assemble-mod.py生成的assembled-mod.cpp和目标assembled-mod-used-clean.cpp完全一致

后续摈弃生成器中的屎山正则替换，统一弄成.patch的形式直接对a_taskbar-icon-size.wh.cpp和b_taskbar-start-button-position.wh.cpp打补丁。
后续通过.patch直接生成等效的正则替换代码用于对齐原作者的正则替换方式

完成情况：
验收标准：python assemble-mod.py 生成的 assembled-mod.cpp 与你正在用的
assembled-mod-used.cpp 编译结果等效（不要求逐字节相同）。用 clang 词法流比对，
两边 token 数 30728、完全一致，因此可直接无缝替换。文本行数不同（5957 vs 5890）
只是因为未改动区域保留了上游的换行、缩进和注释。

验收记录：
- 2026-12-02：assembled-mod.cpp（sha256 50FB8DE5…B0D5，5957 行，@version 1.4.251）
  在 Windhawk 中「编译Mod」无报错、成功加载运行；编辑器显示 Ln 5957 与生成版一致，
  确认验证的是新产物而非旧的 assembled-mod-used.cpp（5890 行）。
- 回滚方式：python tools/restore_reference.py 9589213 assembled-mod-used.cpp 取出参考，
  全文粘回 Windhawk 重新编译即可。
- 2026-12-10：两个参考产物（assembled-mod-used.cpp / assembled-mod-used-clean.cpp）从工作树移除，
  仅保留在提交 9589213 的历史里；所有工具改为必须显式传参考路径，取用统一走
  tools/restore_reference.py（按字节写盘，避开 PowerShell 的 UTF-16 问题）。

工具（tools/）：
- restore_reference.py <commit> <path> [--out <file>]：从 git 历史按字节取出参考产物
  （默认落到 tmp/）；默认输出路径在 .gitignore 里。参考产物不在工作树，取它只走这个工具。
- check_ast.py <generated> <reference>：主验收（参考须显式给出，见上一条）。先尝试 clang 真 AST dump，本仓库缺
  Windhawk/C++/WinRT 头时自动降级为 clang -cc1 -dump-raw-tokens 的 token 流比对；
  比较前会先剥掉两边故意丢弃的 Wh_Log(L"."); 。逐 token 相等即 EQUIVALENT。
- make_patch.py [--write] [--reference <clean-ref>]：生成/重建 patch。默认以当前
  dependencies/modified-dependencies/*.wh.cpp 为准（避免手改被丢弃），--reference 才从参考整体重建。只把 token 流真的不同的 hunk 写进 patch，
  纯格式、纯注释、占位日志的 hunk 自动忽略；写完会自己 git apply --check 并验证
  打出来的文件与参考 token 一致。
- clean_dotlogs.py <input> <output>：一次性清掉参考产物里的 Wh_Log(L".");（clang
  -apply-replacements 做偏移安全删除），路径走命令行，脚本里没有 assembled-mod-used.cpp。
- align_parts.py [--write] <clean-ref>：从干净参考里把 6 个纯拼接段切回 mod-parts/*.cpp。
- check_assembled.py <generated> <target>：纯文本差异报告（诊断用，不是验收标准）。
- patch_to_regex.py <patch>：把 patch 的每个 hunk 生成等效的查找/替换步骤，已验证能
  逐字节重建打补丁后的文件（当前 a 1 步、b 19 步）。

patch 规模（只装真实代码改动）：
- a_taskbar-icon-size.wh.cpp.patch：+16 -6，1 个 hunk（LoadSettings 重写），忽略 389 个
  纯格式 hunk。
- b_taskbar-start-button-position.wh.cpp.patch：+95 -181，19 个 hunk（通知中心/控制中心
  支持、StartMenuUI 定位、重复 helper 删除等），忽略 229 个纯格式 hunk。

生成器现状：
- @version 由 assemble-mod.py 的 LOCKED_VERSION 锁定（可用 --version 覆盖），不再自增。
- 不插入 Wh_Log(L".")、不折叠空行、不重排缩进：格式一律沿用上游，patch 只改动代码。
- 两个依赖 mod 的流程：download → 通用改名 → 注入 mod-parts → 与装配期一致的符号替换
  → save → git apply patch。旧的 format_content 正则屎山已删除。
- mod-parts/{taskbar-states,g_settings,top-level-variables}.cpp 与 hooks/*.cpp 重新参与
  生成（由 inject_parts 注入），共享代码仍只有一份源文件。
- 改依赖 mod：直接改 dependencies/modified-dependencies/*.wh.cpp，再跑
  python tools/make_patch.py --write；改完用
  python tools/check_ast.py assembled-mod.cpp tmp/assembled-mod-used.cpp 验收
  （参考先用 restore_reference.py 取到 tmp/）。

功能改动记录（在共享 part 里，不走 .patch）：
- 2026-12-02：任务栏相关模块改为并行预加载。mod-parts/win-dock-mod.cpp 在
  Wh_ModInit 开头调用 PreloadModulesInParallel()（仅 explorer 模式），用 std::thread
  同时 LoadLibraryExW user32.dll / taskbar.dll(LOAD_LIBRARY_SEARCH_SYSTEM32) /
  dwmapi.dll，使后续各 mod init 里的 LoadLibraryEx 变成引用计数 +1，不再串行走加载器。
  线程创建失败时回退为同行内联加载；日志输出 "Preloaded x/3 modules in N ms"。
- 该改动落在 mod-parts（纯拼接段），两个依赖 mod 未变，因此 dependencies/patches/*
  不变；生成产物 6014 行、token 31015，相对上一版只有两处插入（helper + 调用），
  其余 token 流不动（+287 tokens）。
- 2026-12-02 的 Windhawk 编译/运行验证对应的是上一版（50FB8DE5…B0D5）；并行预加载这版
  还需要重新粘进 Windhawk 编译验证。
