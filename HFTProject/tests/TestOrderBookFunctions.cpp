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

    return -1;
}