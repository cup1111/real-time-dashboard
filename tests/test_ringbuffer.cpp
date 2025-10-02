#include "core/RingBuffer.h"
#include <gtest/gtest.h>
#include <thread>
#include <vector>

using namespace Core;

// Test basic push and pop operations
TEST(LockFreeRingBufferTest, BasicPushPop) {
    LockFreeRingBuffer<int, 16> buffer;
    
    // Initially empty
    EXPECT_TRUE(buffer.empty());
    EXPECT_EQ(buffer.size(), 0);
    
    // Push some items
    EXPECT_TRUE(buffer.push(1));
    EXPECT_TRUE(buffer.push(2));
    EXPECT_TRUE(buffer.push(3));
    
    EXPECT_FALSE(buffer.empty());
    EXPECT_EQ(buffer.size(), 3);
    
    // Pop items
    int value;
    EXPECT_TRUE(buffer.try_pop(value));
    EXPECT_EQ(value, 1);
    
    EXPECT_TRUE(buffer.try_pop(value));
    EXPECT_EQ(value, 2);
    
    EXPECT_TRUE(buffer.try_pop(value));
    EXPECT_EQ(value, 3);
    
    EXPECT_TRUE(buffer.empty());
}

// Test buffer full condition
TEST(LockFreeRingBufferTest, BufferFull) {
    LockFreeRingBuffer<int, 8> buffer;
    
    // Fill buffer (capacity is size - 1 due to implementation)
    for (int i = 0; i < 7; ++i) {
        EXPECT_TRUE(buffer.push(i));
    }
    
    // Buffer should be full now
    EXPECT_FALSE(buffer.push(999));
    
    // Pop one item
    int value;
    EXPECT_TRUE(buffer.try_pop(value));
    EXPECT_EQ(value, 0);
    
    // Now we can push again
    EXPECT_TRUE(buffer.push(100));
}

// Test empty buffer pop
TEST(LockFreeRingBufferTest, EmptyPop) {
    LockFreeRingBuffer<int, 16> buffer;
    
    int value = 999;
    EXPECT_FALSE(buffer.try_pop(value));
    EXPECT_EQ(value, 999); // Value should be unchanged
}

// Test FIFO ordering
TEST(LockFreeRingBufferTest, FIFOOrdering) {
    LockFreeRingBuffer<int, 32> buffer;
    
    // Push sequence
    for (int i = 0; i < 20; ++i) {
        EXPECT_TRUE(buffer.push(i * 10));
    }
    
    // Pop and verify order
    for (int i = 0; i < 20; ++i) {
        int value;
        EXPECT_TRUE(buffer.try_pop(value));
        EXPECT_EQ(value, i * 10);
    }
}

// Test with custom struct
struct TestSample {
    int id;
    double value;
    
    bool operator==(const TestSample& other) const {
        return id == other.id && value == other.value;
    }
};

TEST(LockFreeRingBufferTest, CustomStruct) {
    LockFreeRingBuffer<TestSample, 16> buffer;
    
    TestSample sample1{1, 1.5};
    TestSample sample2{2, 2.5};
    
    EXPECT_TRUE(buffer.push(sample1));
    EXPECT_TRUE(buffer.push(sample2));
    
    TestSample result;
    EXPECT_TRUE(buffer.try_pop(result));
    EXPECT_EQ(result, sample1);
    
    EXPECT_TRUE(buffer.try_pop(result));
    EXPECT_EQ(result, sample2);
}

// Test thread safety with single producer and single consumer
TEST(LockFreeRingBufferTest, ThreadSafety) {
    LockFreeRingBuffer<int, 1024> buffer;
    const int NUM_ITEMS = 10000;
    
    // Producer thread
    std::thread producer([&buffer]() {
        for (int i = 0; i < NUM_ITEMS; ++i) {
            while (!buffer.push(i)) {
                std::this_thread::yield();
            }
        }
    });
    
    // Consumer thread
    std::vector<int> consumed;
    consumed.reserve(NUM_ITEMS);
    
    std::thread consumer([&buffer, &consumed]() {
        int value;
        for (int i = 0; i < NUM_ITEMS; ++i) {
            while (!buffer.try_pop(value)) {
                std::this_thread::yield();
            }
            consumed.push_back(value);
        }
    });
    
    producer.join();
    consumer.join();
    
    // Verify all items received in order
    EXPECT_EQ(consumed.size(), NUM_ITEMS);
    for (int i = 0; i < NUM_ITEMS; ++i) {
        EXPECT_EQ(consumed[i], i);
    }
    
    EXPECT_TRUE(buffer.empty());
}

// Test capacity
TEST(LockFreeRingBufferTest, Capacity) {
    LockFreeRingBuffer<int, 16> buffer;
    EXPECT_EQ(buffer.capacity(), 15); // One slot reserved
    
    LockFreeRingBuffer<int, 64> buffer2;
    EXPECT_EQ(buffer2.capacity(), 63);
}

// Stress test with rapid push/pop
TEST(LockFreeRingBufferTest, StressTest) {
    LockFreeRingBuffer<int, 256> buffer;
    const int NUM_ITERATIONS = 100000;
    
    std::thread producer([&buffer]() {
        for (int i = 0; i < NUM_ITERATIONS; ++i) {
            while (!buffer.push(i)) {
                std::this_thread::yield();
            }
        }
    });
    
    std::thread consumer([&buffer]() {
        int value;
        int expected = 0;
        for (int i = 0; i < NUM_ITERATIONS; ++i) {
            while (!buffer.try_pop(value)) {
                std::this_thread::yield();
            }
            EXPECT_EQ(value, expected++);
        }
    });
    
    producer.join();
    consumer.join();
}

