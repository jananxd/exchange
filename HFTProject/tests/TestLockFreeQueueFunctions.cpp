#include <string>
#include <LockFreeQueue.h>
#include <cassert>
#include <iostream>

int main(int argc, char *argv[]) {
    if (argc < 2) {
        return -1;
    }

    const std::string op(argv[1]);

    if (op == "push") {
        auto lock_free_queue{LockFreeQueue{}};
        lock_free_queue.push(Order{.id = 1, .price = 10, .quantity = 30});

        // head and tail should have the same value
        assert(lock_free_queue.head().value().id == 1);
        assert(lock_free_queue.tail().value().id == 1);

        lock_free_queue.push(Order{.id = 2, .price = 10, .quantity = 30});
        assert(lock_free_queue.head().value().id == 1);
        assert(lock_free_queue.head().next.load()->value().id == 2);
        assert(lock_free_queue.tail().value().id == 2);

        lock_free_queue.push(Order{.id = 3, .price = 10, .quantity = 30});
        assert(lock_free_queue.head().value().id == 1);
        assert(lock_free_queue.head().next.load()->value().id == 2);
        assert(lock_free_queue.head().next.load()->next.load()->value().id == 3);
        assert(lock_free_queue.tail().value().id == 3);

        return 0;
    }

    if (op == "pop") {
        auto lock_free_queue{LockFreeQueue{}};
        lock_free_queue.push(Order{.id = 1, .price = 10, .quantity = 30});
        lock_free_queue.push(Order{.id = 2, .price = 10, .quantity = 30});
        lock_free_queue.push(Order{.id = 3, .price = 10, .quantity = 30});

        const auto first_order {lock_free_queue.pop()};
        std::cout << "first_order_id: " << first_order.value().id << std::endl;
        assert(first_order.has_value() && first_order.value().id == 1);

        const auto second_order {lock_free_queue.pop() };
        std::cout << "second_order_id: " << second_order.value().id << std::endl;
        assert(second_order.has_value() && second_order.value().id == 2);

        const auto third_order {lock_free_queue.pop() };
        std::cout << "third_order_id: " << third_order.value().id << std::endl;
        assert(third_order.has_value() && third_order.value().id == 3);

        return 0;
    }

    return -1;
}
