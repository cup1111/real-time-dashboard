#pragma once

#include <atomic>
#include <array>
#include <optional>

namespace Core {

/**
 * Lock-free ring buffer for single-producer single-consumer (SPSC) pattern.
 * Thread-safe without locks using atomic operations.
 * Fixed capacity, no dynamic allocation.
 * 
 * @tparam T Element type (must be trivially copyable for best performance)
 * @tparam Capacity Maximum number of elements
 */
template<typename T, size_t Capacity>
class LockFreeRingBuffer {
public:
    LockFreeRingBuffer() : head_(0), tail_(0) {
        static_assert(Capacity > 0, "Capacity must be greater than 0");
        static_assert((Capacity & (Capacity - 1)) == 0, "Capacity must be power of 2");
    }

    /**
     * Push element to the buffer (producer side).
     * @param item Element to push
     * @return true if successful, false if buffer is full
     */
    bool push(const T& item) {
        const size_t current_tail = tail_.load(std::memory_order_relaxed);
        const size_t next_tail = increment(current_tail);
        
        // Check if buffer is full
        if (next_tail == head_.load(std::memory_order_acquire)) {
            return false;
        }
        
        buffer_[current_tail] = item;
        tail_.store(next_tail, std::memory_order_release);
        return true;
    }

    /**
     * Try to pop element from the buffer (consumer side).
     * @param item Output parameter to receive the popped element
     * @return true if successful, false if buffer is empty
     */
    bool try_pop(T& item) {
        const size_t current_head = head_.load(std::memory_order_relaxed);
        
        // Check if buffer is empty
        if (current_head == tail_.load(std::memory_order_acquire)) {
            return false;
        }
        
        item = buffer_[current_head];
        head_.store(increment(current_head), std::memory_order_release);
        return true;
    }

    /**
     * Check if buffer is empty.
     * Note: This is a snapshot in time and may change immediately after return.
     */
    bool empty() const {
        return head_.load(std::memory_order_acquire) == tail_.load(std::memory_order_acquire);
    }

    /**
     * Get approximate size of elements in buffer.
     * Note: This is a snapshot and may be stale in concurrent environment.
     */
    size_t size() const {
        const size_t h = head_.load(std::memory_order_acquire);
        const size_t t = tail_.load(std::memory_order_acquire);
        return (t >= h) ? (t - h) : (Capacity - h + t);
    }

    /**
     * Get buffer capacity.
     */
    constexpr size_t capacity() const {
        return Capacity - 1; // One slot is reserved to distinguish full from empty
    }

private:
    /**
     * Increment index with wraparound using bitwise AND (requires power-of-2 capacity).
     */
    size_t increment(size_t idx) const {
        return (idx + 1) & (Capacity - 1);
    }

    std::array<T, Capacity> buffer_;
    
    // Separate cache lines to avoid false sharing
    alignas(64) std::atomic<size_t> head_;  // Consumer index
    alignas(64) std::atomic<size_t> tail_;  // Producer index
};

} // namespace Core

