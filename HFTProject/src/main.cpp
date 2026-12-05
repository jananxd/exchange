#include <iostream>

#include "OrderBook.h"

int main () {
    OrderBook jfc_order_book{"JFC"};

    jfc_order_book.add_bid(Order{.id = 2, .price = 10, .quantity = 5});
    jfc_order_book.add_bid(Order{.id = 1, .price = 30, .quantity = 5});
    jfc_order_book.add_bid(Order{.id = 3, .price = 30, .quantity = 5});

    std::cout << "Hello\n";
    std::cout << jfc_order_book;
    return 0;
}
