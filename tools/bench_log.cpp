#include <windows.h>
#include <string>
#include <vector>
#include <functional>
#include <thread>
#include <atomic>
#include <chrono>
#include <semaphore>
#include <unordered_map>
#include <deque>
#include <new>
#define Wh_Log(...) ((void)0)
#include "utils/log.hpp"
#include <cstdio>

static double RunOne(int threads, int perThread) {
    using clock = std::chrono::steady_clock;
    std::atomic<int> ready{0};
    auto start = clock::now();
    std::vector<std::thread> pool;
    for (int t = 0; t < threads; t++) {
        pool.emplace_back([&] {
            ready++;
            while (ready.load() < threads) {}
            for (int i = 0; i < perThread; i++) {
                utils::log(L"bench line %d for thread measurement", i);
            }
        });
    }
    for (auto& th : pool) th.join();
    auto end = clock::now();
    double ns = std::chrono::duration<double, std::nano>(end - start).count();
    return ns / (threads * perThread);
}

int main() {
    RunOne(1, 1000);  // warm up
    for (int round = 0; round < 3; round++) {
        double one = RunOne(1, 100000);
        double four = RunOne(4, 50000);
        printf("round %d: 1 thread %.1f ns/op | 4 threads %.1f ns/op\n", round + 1, one, four);
    }
    utils::log_shutdown();
    return 0;
}