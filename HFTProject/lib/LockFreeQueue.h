#ifndef HFT_LOCKFREEQUEUE_H
#define HFT_LOCKFREEQUEUE_H

#include <memory>
#include <optional>
#include <atomic>


template <class T>
class LockFreeQueue {
    class Node {
    private:
        T m_value{};

    public:
        explicit Node(T value);

        std::atomic<Node *> next{};

        [[nodiscard]] const T &value() const;

        // ignore the warning for now since it's possible `Order` will have non primitives later.
        T get_data() && {
            return std::move(m_value);
        }
    };

private:
    // we add a default Node* to implement the Michael-Scott Queue
    Node *m_head{nullptr};
    std::atomic<Node *> m_tail{nullptr};

public:
    void push(T value);

    std::optional<T> pop();

    LockFreeQueue();

    ~LockFreeQueue();

    LockFreeQueue(const LockFreeQueue &) = delete;

    LockFreeQueue &operator=(const LockFreeQueue &) = delete;

    LockFreeQueue(LockFreeQueue &&) = delete;

    LockFreeQueue &operator=(LockFreeQueue &&) = delete;

    [[nodiscard]] Node &head() const;

    [[nodiscard]] Node &tail() const;
};


#include <LockFreeQueue.tpp>
#endif //HFT_LOCKFREEQUEUE_H
