#ifndef HFT_LOCKFREEQUEUE_H
#define HFT_LOCKFREEQUEUE_H

#include <OrderBook.h>
#include <memory>
#include <optional>

class LockFreeQueue {
    class Node {
    private:
        Order m_value{};

    public:
        explicit Node(Order value);

        std::shared_ptr<Node> next{nullptr};

        [[nodiscard]] const Order& value() const;

        // ignore the warning for now since it's possible `Order` will have non primitives later.
        Order get_data() && {
            return std::move(m_value);
        }
    };

private:
    std::shared_ptr<Node> m_head{nullptr};
    std::shared_ptr<Node> m_tail{nullptr};

public:
    void push(Order order);
    std::optional<Order> pop();

    [[nodiscard]] std::shared_ptr<Node> head() const;
    [[nodiscard]] std::shared_ptr<Node> tail() const;
};


#endif //HFT_LOCKFREEQUEUE_H
