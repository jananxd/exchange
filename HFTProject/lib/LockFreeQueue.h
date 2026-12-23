#ifndef HFT_LOCKFREEQUEUE_H
#define HFT_LOCKFREEQUEUE_H

#include <OrderBook.h>
#include <memory>
#include <optional>
#include <atomic>

class LockFreeQueue {
    class Node {
    private:
        Order m_value{};

    public:
        explicit Node(Order value);

        std::atomic<Node *> next{};

        [[nodiscard]] const Order &value() const;

        // ignore the warning for now since it's possible `Order` will have non primitives later.
        Order get_data() && {
            return std::move(m_value);
        }
    };

private:
    // we add a default Node* to implement the Michael-Scott Queue
    Node *m_head{nullptr};
    std::atomic<Node *> m_tail{nullptr};

public:
    void push(Order order);

    std::optional<Order> pop();

    LockFreeQueue();

    ~LockFreeQueue();

    LockFreeQueue(const LockFreeQueue &) = delete;

    LockFreeQueue &operator=(const LockFreeQueue &) = delete;

    LockFreeQueue(LockFreeQueue &&) = delete;

    LockFreeQueue &operator=(LockFreeQueue &&) = delete;

    [[nodiscard]] Node &head() const;

    [[nodiscard]] Node &tail() const;
};


#endif //HFT_LOCKFREEQUEUE_H
