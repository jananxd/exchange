#include "OrderBook.h"
#include <ostream>
#include <stdexcept>

// this function will return false when
// the price or quantity is not greater than 0
bool OrderBook::add_bid(Order order)  {
    if (order.price <= 0 || order.quantity <= 0) {
        return false;
    }

    const auto [it, _] = m_bids.try_emplace(order.price);

    for (const auto& stored_order : it->second) {
        if (stored_order.id == order.id) {
            throw std::runtime_error("we don't expect duplicate ids");
        }
    }

    it->second.push_back(std::move(order));

    return true;
}

OrderBook::OrderBook(std::string symbol) : m_symbol{std::move(symbol)} {
}

std::ostream& operator<< (std::ostream& out, const OrderBook& order_book) {
    for (const auto& [price,value] : order_book.m_bids) {
        out << "Price: " << price << "\n";

        for (const Order& order : value) {
            out << "OrderId:"<< order.id << ", Quantity:" << order.quantity << "\n";
        }

        out << "----- \n";
    }

    return out;
}
