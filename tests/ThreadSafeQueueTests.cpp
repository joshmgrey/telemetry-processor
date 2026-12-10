#include <gtest/gtest.h>

#include <atomic>
#include <thread>
#include <vector>

#include "ThreadSafeQueue.h"

TEST(ThreadSafeQueueTests, PopReturnsItemsInOrder) {
    ThreadSafeQueue<int> q;
    q.push(1);
    q.push(2);
    EXPECT_EQ(q.pop(), 1);
    EXPECT_EQ(q.pop(), 2);
}

TEST(ThreadSafeQueueTests, PopReturnsNulloptAfterCloseWhenEmpty) {
    ThreadSafeQueue<int> q;
    q.close();
    EXPECT_FALSE(q.pop().has_value());
}

TEST(ThreadSafeQueueTests, PushAfterCloseIsIgnored) {
    ThreadSafeQueue<int> q;
    q.close();
    q.push(42);
    EXPECT_FALSE(q.pop().has_value());
}

TEST(ThreadSafeQueueTests, ConcurrentProducersAndConsumersLoseNothing) {
    ThreadSafeQueue<int> q;
    constexpr int producers = 4, perProducer = 1000;
    std::atomic<long long> sum{0};
    std::atomic<int> count{0};

    std::vector<std::thread> consumers;

    for (int i = 0; i < 3; ++i) {
        consumers.emplace_back([&] {
            while (auto item = q.pop()) {
                sum += *item;
                ++count;
            }
        });
    }

    std::vector<std::thread> prods;
    for (int p = 0; p < producers; ++p) {
        prods.emplace_back([&] {
            for (int i = 1; i <= perProducer; ++i) q.push(i);
        });
    }
    for (auto& t : prods) t.join();
    q.close();
    for (auto& t : consumers) t.join();

    EXPECT_EQ(count, producers * perProducer);
    EXPECT_EQ(sum, static_cast<long long>(producers) * perProducer * (perProducer + 1) / 2);
}