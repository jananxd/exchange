
#ifndef HFT_ORDERBOOK_H
#define HFT_ORDERBOOK_H

#include<map>
#include<vector>

struct Order {
    int id{};
    int64_t price{};
    int quantity{};
};

class OrderBook {
private:
    std::map<int64_t, std::vector<Order>> m_bids {};

public:
    bool add_bid(const Order& order);
};


#endif //HFT_ORDERBOOK_H
