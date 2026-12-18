#include <LockFreeQueue.h>
#include <OrderBook.h>

// TODO: ignore the warning for now, it's possible Order will have non-primitives value in the future.
LockFreeQueue::Node::Node(Order value): m_value{std::move(value)} {

}

void LockFreeQueue::push(Order order) {
    // const auto node {std::make_shared<Node>(order)};
    const auto node {new Node(order)};
    // Push: Order 1
    // head=Order 1, next=nullptr
    // current_tail=Order 1, next=nullptr

    // Push: Order 2
    // head=Order 1, next=Order 2
    // current_tail=Order 1, next=Order 2
    // next_tail=Order 2, next=nullptr

    // Push: Order 3
    // head=Order 1
    // current_tail=Order 2, next=Order 3
    // next_tail=Order 3, next=nullptr

    if (m_head == nullptr) {
        m_head = node;
    }

    if (m_tail == nullptr) {
        m_tail = node;
    } else {
        const auto prev_tail {m_tail.exchange(node)};
        prev_tail->next = node;
    }
}

std::optional<Order> LockFreeQueue::pop() {
    // Order 1 -> Order 2 -> Order 3
    // Pop: Order 2 -> Order 3
    // Pop: Order 3
    if (m_head == nullptr) {
        return std::nullopt;
    }

    const auto previous_head {m_head};

    if (previous_head->next != nullptr) {
        m_head = previous_head->next;
    } else {
        m_head = nullptr;
        m_tail = nullptr;
    }

    const auto data {std::move(*previous_head).get_data()};
    delete previous_head;
    return data;
}

LockFreeQueue::Node& LockFreeQueue::head() const {
    return *m_head;
}

LockFreeQueue::Node& LockFreeQueue::tail() const {
    return *m_tail;
}

const Order& LockFreeQueue::Node::value() const {
    return m_value;
}

LockFreeQueue::~LockFreeQueue() {
    // TODO: implement me to traverse the queue and cleanup each node.

    auto head {m_head};
    while (head != nullptr) {
        const auto next_head {head->next};
        delete head;
        head = next_head;
    }
}
