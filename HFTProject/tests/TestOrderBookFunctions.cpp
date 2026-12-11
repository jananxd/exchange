#include <string>
#include <OrderBook.h>
#include <cassert>

int main(int argc, char* argv[]) {
    if (argc < 2) {
        return -1;
    }

    const std::string op(argv[1]);

    if (op == "add_bid") {
        OrderBook order_book {"JFC"};
        const auto& bids { order_book.bids() };
        assert(bids.empty());
        order_book.add_bid({ .id=1, .price = 30, .quantity = 5 });
        assert(bids.size() == 1);

        return 0;
    }

    if (op == "add_ask") {
        OrderBook order_book {"JFC"};
        const auto& asks { order_book.asks() };
        assert(asks.empty());
        order_book.add_ask({ .id=1, .price = 30, .quantity = 5 });
        assert(asks.size() == 1);

        return 0;
    }

    if (op == "best_bid") {
        OrderBook order_book {"JFC"};
        order_book.add_bid({ .id=1, .price = 10, .quantity = 5 });
        order_book.add_bid({ .id=2, .price = 30, .quantity = 5 });
        order_book.add_bid({ .id=3, .price = 10, .quantity = 5 });
        order_book.add_bid({ .id=4, .price = 30, .quantity = 5 });


        const auto best_bid { order_book.best_bid()};
        assert(best_bid != nullptr);
        auto it { best_bid->begin()};
        assert(it->id == 2);

        ++it;

        assert(it->id == 4);

        return 0;
    }

    if (op == "best_ask") {
        OrderBook order_book {"JFC"};
        order_book.add_ask({ .id=1, .price = 30, .quantity = 5 });
        order_book.add_ask({ .id=2, .price = 10, .quantity = 5 });
        order_book.add_ask({ .id=3, .price = 30, .quantity = 5 });
        order_book.add_ask({ .id=4, .price = 10, .quantity = 5 });

        const auto best_ask { order_book.best_ask()};
        assert(best_ask != nullptr);
        auto it { best_ask->begin()};
        assert(it->id == 2);

        ++it;

        assert(it->id == 4);

        return 0;
    }


    return -1;
}