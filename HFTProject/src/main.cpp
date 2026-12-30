#include <iostream>
#include <OrderBook.h>
#include <chrono>
#include <string>
#include <sstream>
#include <charconv>
#include <system_error>
#include <thread>
#include <utility>
#include "./User.h"
#include <unordered_map>

static std::atomic<uint64_t> g_next_id{1};
static std::atomic<uint64_t> g_user_next_id{1};

static std::unordered_map<int, User> user_map {};

// we probably need to do the init ourselves.
// let's keep it simple and just have a single order book.
static OrderBook jfc_order_book{"JFC"};

// TODO: create a function that will be used to spawn a thread.
void handle_order(const Order order, const std::string_view order_type) {
    if (order_type == "bid") {
        jfc_order_book.add_bid(order);
    } else if (order_type == "ask") {
        jfc_order_book.add_ask(order);
    }
}


// we want to handle only limit order
// limit order=buy at this price or better.
// we want to make sure to process it one by one.
// we don't have to log it for now but for real system everything is logged so it can be persisted and have a snapshot in case of recovery needed.
void match_order() {
    // 1. we need to make sure we don't match on the same user
    // 2. we start with bids and compare it with asks
    // 3. ordering should be respected and first come first serve.

    // Process
    // 1. Drain the queue and place the orders to respective storage (either m_bids or m_asks)
    // 2. Run the matching process.
}

void handle_create_order (std::istringstream& stream) {
    std::string order_type{};
    std::string price_input{};
    std::string quantity_input{};
    std::string user_id_input{};

    int price{};
    int quantity{};
    int user_id{};

    std::getline(stream, order_type, ' ');
    std::getline(stream, price_input, ' ');
    std::getline(stream, quantity_input, ' ');
    std::getline(stream, user_id_input, ' ');

    if (auto [price_ptr, price_ec]{
        std::from_chars(price_input.data(), price_input.data() + price_input.size(), price)
    }; price_ec == std::errc::invalid_argument || price_ec == std::errc::result_out_of_range || (
           price_ptr != price_input.data() + price_input.size())) {
        std::cout << "Invalid price!\n";
        return;
           }

    if (auto [quantity_ptr, quantity_ec]{
        std::from_chars(quantity_input.data(), quantity_input.data() + quantity_input.size(), quantity)
    }; quantity_ec == std::errc::invalid_argument || quantity_ec == std::errc::result_out_of_range || quantity_ptr
       != quantity_input.data() + quantity_input.size()) {
        std::cout << "Invalid quantity!\n";
        return;
       }

    if (auto [user_id_ptr, user_id_ec]{
        std::from_chars(user_id_input.data(), user_id_input.data() + user_id_input.size(), user_id)
    }; user_id_ec == std::errc::invalid_argument || user_id_ec == std::errc::result_out_of_range || user_id_ptr
       != user_id_input.data() + user_id_input.size()) {
        std::cout << "Invalid user_id format!\n";
        return;
       }


    if (!user_map.contains(user_id)) {
        std::cout << "Invalid user_id\n";
        return;
    }

    const uint64_t order_id = g_next_id.fetch_add(1);
    const auto now = std::chrono::system_clock::now();
    const auto order{
        Order{.id = static_cast<int>(order_id), .price = price, .quantity = quantity, .user_id = user_id, .created_at = now}
    };
}

void handle_create_user(std::istringstream& stream) {
    std::string name{};
    std::getline(stream, name, ' ');
    const int user_id = static_cast<int>(g_user_next_id.fetch_add(1));
    // TODO: it might be better if we put this inside of the heap but should be okay for now.
    const User user {user_id, name};
    user_map.insert_or_assign(user_id, user);
    std::cout << "UserId: " << user_id << std::endl;
}

int main() {
    std::string input{};
    // TODO:
    //      - [x] 1. we need to somehow create an instance of OrderBook, creating it on app load might make sense as well.
    //      - [x] 2. when add_bid or add_ask is trigger, we need allow multiple producers to insert the Order to a queue like structure and should be lock free
    //      - [ ] 3. we need to implement a single matching engine per OrderBook, this will consume a queue like structure that is lock free
    //         + drain the queue until it's empty by inserting the Order in either bids or asks + then this thread should perform the matching.
    //      - [ ] 4. we need to allow to create a specific user so we can use it on the Order and don't match to themselves.
    //      5. we have to think on how we can make sure the matching engine doesn't waste resource, maybe implement a logic if we didn't see any movement and match on 5th attempt, then we make it sleep until
    //         there's a new Order.

    // TODO: trigger the matching engine here later..

    std::cout << "To create a user: `user <name>`" << std::endl;
    std::cout << "To create an order: `add <bid/ask> <price> <quantity> <user_id>`" << std::endl;
    while (true) {
        std::getline(std::cin, input);

        if (input == "q") {
            break;
        }

        // TODO: we need to form like a syntax to add a bid or ask
        // fields:
        // - price
        // - quantity
        // - bid or ask
        // sample: add bid/ask <price> <quantity>
        std::istringstream stream(input);

        std::string command{};
        std::getline(stream, command, ' ');


        if (command == "list") {
            std::cout << jfc_order_book;
            continue;
        }

        // TODO: let's create a simple test to make sure concurrency works and all of the orders are delivered and stored.
        if (command == "add") {
            handle_create_order(stream);
            continue;
        }

        if (command == "user") {
            handle_create_user(stream);
        }
    }

    return 0;
}
