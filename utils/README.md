# utils/ — 异步日志

| 文件 | 作用 |
| --- | --- |
| `log.hpp` | 无锁无界异步日志：`utils::log(...)`，带 `.to(path)` 与 `.via(sink)` 属性 |
| `redirect.hpp` | 把 `Wh_Log` 重定向到 `utils::log`，现有调用自动变异步 |

## 同步原语

**没有 `std::mutex`，没有 `std::condition_variable`，也没有环形队列。**

- 生产者把节点 `push` 到无锁 Treiber 栈，一次 `compare_exchange_weak`；
- worker 用一次 `exchange` 取走整栈，**反转链表**恢复 FIFO 顺序后写出（先取整批再反转，
  比逐节点取更省，且突发不会乱序）；
- worker 用 `std::binary_semaphore` 睡眠，50 ms 超时兜住「drain 与 wait 之间入队」的竞态；
- 文件句柄表只有 worker 碰，天然无需同步。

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