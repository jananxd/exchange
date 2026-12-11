#include <iostream>

#include <OrderBook.h>
#include <chrono>

int main () {
    OrderBook jfc_order_book{"JFC"};

    const auto now = std::chrono::system_clock::now();

    jfc_order_book.add_bid(Order{.id = 2, .price = 10, .quantity = 5, .created_at = now });
    jfc_order_book.add_bid(Order{.id = 1, .price = 30, .quantity = 5, .created_at = now });
    jfc_order_book.add_bid(Order{.id = 3, .price = 30, .quantity = 5, .created_at = now });

    jfc_order_book.add_ask(Order{.id = 4, .price = 100, .quantity = 5, .created_at = now });
    jfc_order_book.add_ask(Order{.id = 5, .price = 20, .quantity = 5, .created_at = now });
    jfc_order_book.add_ask(Order{.id = 6, .price = 30, .quantity = 5, .created_at = now });

    std::cout << "Hello\n";
    std::cout << jfc_order_book;

    std::cout << "------------------\n";
    std::cout << "Best Bids \n";

    const std::vector<Order>* best_bid_orders{ jfc_order_book.best_bid() };

    if (best_bid_orders != nullptr) {
        for (const auto order : *best_bid_orders) {
            std::cout << "ID: " << order.id << ", Quantity: " << order.quantity << "\n";
        }
    }


    return 0;
}
