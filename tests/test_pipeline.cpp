#include <gtest/gtest.h>

#include <chrono>
#include <thread>

#include "moving_average.hpp"
#include "safe_queue.hpp"

TEST(SafeQueue, GivesItemsBackInTheSameOrder)
{
    SafeQueue<int> queue(10);
    queue.push(1);
    queue.push(2);
    EXPECT_EQ(queue.pop(), 1);
    EXPECT_EQ(queue.pop(), 2);
}

TEST(SafeQueue, DropsTheOldestItemWhenFull)
{
    SafeQueue<int> queue(2);
    queue.push(1);
    queue.push(2);
    queue.push(3);
    EXPECT_EQ(queue.dropped(), 1u);
    EXPECT_EQ(queue.pop(), 2);
}

TEST(SafeQueue, StillGivesTheRemainingItemsAfterClosing)
{
    SafeQueue<int> queue(10);
    queue.push(7);
    queue.close();
    EXPECT_EQ(queue.pop(), 7);
    EXPECT_FALSE(queue.pop().has_value());
}

TEST(SafeQueue, ClosingWakesAWaitingThread)
{
    SafeQueue<int> queue(10);
    std::thread closer([&] {
        std::this_thread::sleep_for(std::chrono::milliseconds(20));
        queue.close();
    });
    EXPECT_FALSE(queue.pop().has_value());  // would hang forever without the wake-up
    closer.join();
}

TEST(SafeQueue, LosesNothingBetweenTwoThreads)
{
    const int count = 10000;
    SafeQueue<int> queue(count);
    std::thread producer([&] {
        for (int i = 0; i < count; ++i) {
            queue.push(i);
        }
        queue.close();
    });
    int expected = 0;
    while (const auto item = queue.pop()) {
        ASSERT_EQ(*item, expected++);
    }
    producer.join();
    EXPECT_EQ(expected, count);
}

TEST(MovingAverage, UsesOnlyTheLastValues)
{
    MovingAverage average(2);
    EXPECT_DOUBLE_EQ(average.add(10.0), 10.0);
    EXPECT_DOUBLE_EQ(average.add(20.0), 15.0);
    EXPECT_DOUBLE_EQ(average.add(30.0), 25.0);  // the 10 is forgotten
}
