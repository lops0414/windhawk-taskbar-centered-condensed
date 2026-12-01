描述：
assembled-mod.cpp是由运行assemble-mod.py得到，a_taskbar-icon-size.wh.cpp和b_taskbar-start-button-position.wh.cpp是由
运行main.py得到

约束：
禁止修改assembled-mod-used.cpp
禁止直接对assembled-mod.cpp、a_taskbar-icon-size.wh.cpp和b_taskbar-start-button-position.wh.cpp修改
你可以找到被合并进去的源文件进行修正错误，或者对assemble-mod.py生成器文件进行修改
禁止再任何脚本中硬编码引用assembled-mod-used.cpp，最后是要移除assembled-mod-used.cpp的，不准依赖它

注意：
首先先对assembled-mod-used.cpp使用clang系列工具清除掉所有Wh_Log(L".")，生成assembled-mod-used-clean.cpp, 避免你始终两文件对比收敛不了，还有要在生成器脚本暂时锁定版本
不然运行assemble-mod.py会增加@version 1.4.251版本号

目标：
直到运行assemble-mod.py生成的assembled-mod.cpp和目标assembled-mod-used-clean.cpp完全一致

后续摈弃生成器中的屎山正则替换，统一弄成.patch的形式直接对a_taskbar-icon-size.wh.cpp和b_taskbar-start-button-position.wh.cpp打补丁。
后续通过.patch直接生成等效的正则替换代码用于对齐原作者的正则替换方式

完成情况：
目标已达成：python assemble-mod.py 生成的 assembled-mod.cpp 与 assembled-mod-used-clean.cpp
逐字节一致（sha256 5707ebfb…b4f9），连续两次运行结果不变。

工具（tools/）：
- clean_dotlogs.py <input> <output>：一次性把参考产物里的 Wh_Log(L"."); 全部清掉，借
  clang-apply-replacements 做偏移安全删除并保留原始行布局；路径全部走命令行，脚本里
  没有 assembled-mod-used.cpp 字面量。
- align_parts.py [--write]：从干净目标里把 6 个纯拼接段切回 mod-parts/*.cpp。
- check_assembled.py：逐字节比对 assembled-mod.cpp 与干净目标，按段统计 hunk。
- make_patch.py [--write]：从「下载+通用改名」的中间态与当前 .wh.cpp 重新生成 patch。
- patch_to_regex.py <patch>：把 patch 的每个 hunk 生成等效的正则替换步骤，已验证
  能逐字节重建打补丁后的文件（a 80 步、b 37 步）。

生成器现状：
- @version 由 assemble-mod.py 的 LOCKED_VERSION 锁定（可用 --version 覆盖），不再自增。
- 不再插入 Wh_Log(L".")；不再折叠空行；段与段之间按参考产物用单个换行连接。
- 两个依赖 mod 改为 patch 驱动（dependencies/patches/*.wh.cpp.patch），download →
  通用改名 → save → git apply patch；旧的 format_content 正则屎山已删除。
- 副作用：只服务于旧正则流程的 mod-parts/{taskbar-states,g_settings,top-level-variables}.cpp
  与 mod-parts/hooks/*.cpp 现在不再参与生成（内容已固化进 patch）。要改这两块内容时，
  直接改 dependencies/modified-dependencies/*.wh.cpp 后运行 tools/make_patch.py --write。
