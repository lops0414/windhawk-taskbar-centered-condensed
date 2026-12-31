# utils/ — 异步日志

| 文件 | 作用 |
| --- | --- |
| `log.hpp` | 无锁无界异步日志：`utils::log(...)`，带 `.to(path)` 与 `.via(sink)` 属性 |
| `redirect.hpp` | 把 `Wh_Log` 重定向到 `utils::log`，现有调用自动变异步 |

## 同步原语

**没有 `std::mutex`，没有 `std::condition_variable`，也没有环形队列。**

- 每个生产者线程持有独立的无锁 Treiber 栈（`ProducerSlot`），单次 `compare_exchange_weak` 入栈，热路径无共享锁竞争；
- worker 接管新注册槽位到私有 RAII 容器（`ownedSlots_`），单次 `exchange` 取走整栈、**反转链表**恢复 FIFO 顺序并用 RAII 消费，线程退出时通过 `thread_local` 守卫标记退役并在排空后自动回收槽位；
- worker 用 `std::atomic<unsigned>::wait()` / `notify_one()` 阻塞唤醒；`Enqueue` 与 `Shutdown` 用单原子生命周期计数 + RAII 守卫及原子状态机同步，消除关闭竞态；
- 文件句柄由 move-only RAII（`UniqueHandle`）管理，按指针快路径 + `wcscmp` 去重，仅缓存成功打开的句柄。

**无界**：生产者快于 worker 时队列会增长，这是刻意的取舍——丢日志比多占内存更糟。

## 用法

```cpp
utils::log(L"layout: root=%f cluster=%f", root, cluster);   // 默认 sink：Wh_Log
utils::log(L"apply: %d", n).to(tracePath);                  // 写文件
utils::log(L"raw: %s", text).via([](const wchar_t* line) {  // 自定义 sink
    Wh_Log(L"%s", line);
});
```

调用线程只做格式化（零 I/O），行在临时对象析构时入队。卸载时必须调 `utils::log_shutdown()`
（worker 线程不能比 DLL 活得久），已在 `Wh_ModUninit` 里。

## 为什么不用 std::mutex

这些日志调用出现在窗口钩子里（`SetWindowPos` 每个窗口每帧都调，见 AGENTS.md R17），
锁竞争会让钩子变慢；原子操作 + 信号量把单次调用的代价压到几条指令。