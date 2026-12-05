#include "OrderBook.h"

#include <assert.h>


bool OrderBook::add_bid(Order order)  {
    const auto it = m_bids.find(order.price);
    std::vector<Order>* orders;

    if (it != m_bids.end()) {
        orders = &it->second;
    } else {
        orders = &m_bids[order.price];
    }

    for (const auto& stored_order : *orders) {
        assert(stored_order.id != order.id);
    }

    orders->push_back(order);

    return true;
}

OrderBook::OrderBook(std::string symbol) : m_symbol{symbol}  {
}

std::ostream& operator<< (std::ostream& out, const OrderBook& order_book) {
    for (const auto& [price,value] : order_book.m_bids) {
        out << "Price: " << price << "\n";

        for (const Order order : value) {
            out << "OrderId:"<< order.id << ", Quantity:" << order.quantity << "\n";
        }

        out << "----- \n";
    }

    return out;
}
