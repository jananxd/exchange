#include "OrderBook.h"


bool OrderBook::add_bid(Order order)  {
    const auto it = m_bids.find(order.id);

    if (it != m_bids.end()) {
        it->second.push_back(order);
    } else {
        m_bids[order.id].push_back(order);
    }

    return true;
}

OrderBook::OrderBook(std::string symbol) : m_symbol{symbol}  {
}

std::ostream& operator<< (std::ostream& out, const OrderBook& order_book) {
    for (const auto& [_,value] : order_book.m_bids) {
        for (const Order order : value) {
            out << "OrderId:"<< order.id << ", Price:" << order.price << ", Quantity:" << order.quantity << "\n";
        }
    }

    return out;
}
