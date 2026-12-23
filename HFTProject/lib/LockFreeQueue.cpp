#include <LockFreeQueue.h>
#include <OrderBook.h>

// TODO: ignore the warning for now, it's possible Order will have non-primitives value in the future.
LockFreeQueue::Node::Node(Order value) : m_value{std::move(value)} {
}

LockFreeQueue::LockFreeQueue() {
    const auto node{
        new Node{
            Order{
                .id = 0,
                .price = 0,
                .quantity = 0
            }
        }
    };
    m_head = node;
    m_tail = node;
}

void LockFreeQueue::push(Order order) {
    const auto node{new Node(order)};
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

    const auto prev_tail{m_tail.exchange(node)};
    prev_tail->next.exchange(node);
}

std::optional<Order> LockFreeQueue::pop() {
    // Dummy -> Order 1 -> Order 2 -> Order 3
    // Pop: Order 1 -> Order 2 -> Order 3
    // Pop: Order 2 -> Order 3
    // Pop: Order 3
    // Pop: Dummy

    // we assume that when the next is nullptr then the current head is dummy
    const auto current_head_next{m_head->next.load()};

    if (current_head_next == nullptr) {
        return std::nullopt;
    }

    // we store the previous head pointer
    const auto previous_head = m_head;
    m_head = current_head_next;

    const auto data{std::move(*current_head_next).get_data()};
    // cleanup the previous head
    delete previous_head;
    return data;
}

LockFreeQueue::Node &LockFreeQueue::head() const {
    return *m_head;
}

LockFreeQueue::Node &LockFreeQueue::tail() const {
    return *m_tail;
}

const Order &LockFreeQueue::Node::value() const {
    return m_value;
}

LockFreeQueue::~LockFreeQueue() {
    auto head{m_head};
    while (head != nullptr) {
        auto next_head{head->next.load()};
        delete head;
        head = next_head;
    }
}
