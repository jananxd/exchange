#include "OrderBook.h"
#include <stdexcept>

// this function will return false when
// the price or quantity is not greater than 0
bool OrderBook::add_bid(Order order)  {
    if (order.price <= 0 || order.quantity <= 0) {
        return false;
    }

    const auto [it, _] = m_bids.try_emplace(order.price);

    // TODO: this has a bug since we're only looking at the price level that this order belongs to
    // and the order.id might be duplicated in another price level, maybe create a separate map for lookup
    for (const auto& stored_order : it->second) {
        if (stored_order.id == order.id) {
            throw std::runtime_error("we don't expect duplicate ids");
        }
    }

    // TODO: consider adding a separate unordered_map and store the order there
    // and the order book will only use it as reference.
    it->second.push_back(std::move(order));

    return true;
}

bool OrderBook::add_ask(Order order) {
    if (order.price <= 0 || order.quantity <= 0) {
        return false;
    }

    const auto [it, _] = m_asks.try_emplace(order.price);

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

std::vector<Order>* OrderBook::best_bid() {
    const auto it {m_bids.begin()};

    if (it == m_bids.end()) {
        return nullptr;
    }

    return &it->second;
}

std::vector<Order>* OrderBook::best_ask() {
    const auto it {m_asks.begin()};

    if (it == m_asks.end()) {
        return nullptr;
    }

    return &it->second;
}

std::map<int64_t, std::vector<Order>, std::greater<>>& OrderBook::bids() {
    return m_bids;
}

std::map<int64_t, std::vector<Order>, std::less<>>& OrderBook::asks() {
    return m_asks;
}

std::ostream& operator<< (std::ostream& out, const OrderBook& order_book) {
    out << "Bids \n";
    out << "_________________\n";
    for (const auto& [price,value] : order_book.m_bids) {
        out << "Price: " << price << "\n";

        for (const Order& order : value) {
            out << "OrderId:"<< order.id << ", Quantity:" << order.quantity << ", CreatedAt:" << order.created_at << "\n";
        }

        out << "----------- \n";
    }

    out << "_________________\n";


    out << "Asks \n";
    out << "_________________\n";
    for (const auto& [price,value] : order_book.m_asks) {
        out << "Price: " << price << "\n";

        for (const Order& order : value) {
            out << "OrderId:"<< order.id << ", Quantity:" << order.quantity << ", CreatedAt:" << order.created_at << "\n";
        }

        out << "----------- \n";
    }

    out << "_________________\n";

    return out;
}
