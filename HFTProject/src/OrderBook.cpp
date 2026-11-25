#include "OrderBook.h"


bool OrderBook::add_bid()  {
    auto& orders = m_bids[order.price];
    orders.emplace(Order{.id = order.id})

    return true;
}
