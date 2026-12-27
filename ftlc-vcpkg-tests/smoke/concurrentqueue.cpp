#if __has_include(<concurrentqueue/moodycamel/concurrentqueue.h>)
#include <concurrentqueue/moodycamel/concurrentqueue.h>
#elif __has_include(<moodycamel/concurrentqueue.h>)
#include <moodycamel/concurrentqueue.h>
#else
#include <concurrentqueue/concurrentqueue.h>
#endif
#include <thread>
#include <vector>
#include <atomic>
#include "check.h"
int main() { moodycamel::ConcurrentQueue<int> q; std::atomic<long> sum{0}; std::atomic<int> n{0}; std::vector<std::thread> t; for (int i = 0; i < 3; i++) t.emplace_back([&, i] { for (int k = 0; k < 20000; k++) q.enqueue(i * 20000 + k); }); for (int i = 0; i < 3; i++) t.emplace_back([&] { int x; while (n < 60000) if (q.try_dequeue(x)) { sum += x; n++; } }); for (auto& x : t) x.join(); CHECK(sum == 59999L * 60000 / 2); printf("%ld\n", sum.load()); }
