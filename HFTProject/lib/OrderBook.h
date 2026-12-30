
#ifndef HFT_ORDERBOOK_H
#define HFT_ORDERBOOK_H

#include <map>
#include <vector>
#include <iosfwd>
#include <string>
#include <functional>
#include <chrono>

struct Order {
    int id{};
    int64_t price{};
    int quantity{};
    int user_id{};
    std::chrono::time_point<std::chrono::system_clock> created_at{};
};

class OrderBook {
private:
    std::map<int64_t, std::vector<Order>, std::greater<>> m_bids {};
    std::map<int64_t, std::vector<Order>, std::less<>> m_asks{};
    // stock symbol like Apple="AAPL"
    std::string m_symbol {};

public:
    explicit OrderBook(std::string symbol);

    bool add_bid(Order order);
    bool add_ask(Order order);

    std::map<int64_t, std::vector<Order>, std::greater<>>& bids();
    std::map<int64_t, std::vector<Order>, std::less<>>& asks();

    std::vector<Order>* best_bid();
    std::vector<Order>* best_ask();

    friend std::ostream& operator<< (std::ostream& out, const OrderBook& order_book);
};


#endif //HFT_ORDERBOOK_H
