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