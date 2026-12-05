#include <iostream>

#include "OrderBook.h"

int main () {
    OrderBook jfc_order_book{"JFC"};
    jfc_order_book.add_bid(Order{1, 10, 5});

    std::cout << "Hello\n";
    std::cout << jfc_order_book;
    return 0;
}
