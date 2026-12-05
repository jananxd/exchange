
#ifndef HFT_ORDERBOOK_H
#define HFT_ORDERBOOK_H

#include <map>
#include <vector>
#include <iosfwd>
#include <string>

struct Order {
    int id{};
    int64_t price{};
    int quantity{};
};

class OrderBook {
private:
    std::map<int64_t, std::vector<Order>> m_bids {};
    // stock symbol like Apple="AAPL"
    std::string m_symbol {};

public:
    explicit OrderBook(std::string symbol);

    bool add_bid(Order order);

    friend std::ostream& operator<< (std::ostream& out, const OrderBook& order_book);
};


#endif //HFT_ORDERBOOK_H
