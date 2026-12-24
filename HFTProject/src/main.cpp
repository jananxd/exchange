#include <iostream>
#include <OrderBook.h>
#include <chrono>
#include <string>
#include <sstream>
#include <charconv>
#include <system_error>
#include <thread>
#include <utility>

static std::atomic<uint64_t> g_next_id{1};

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

int main() {
    std::string input{};
    // TODO:
    //      - [x] 1. we need to somehow create an instance of OrderBook, creating it on app load might make sense as well.
    //      2. when add_bid or add_ask is trigger, we need allow multiple producers to insert the Order to a queue like structure and should be lock free
    //      3. we need to implement a single matching engine per OrderBook, this will consume a queue like structure that is lock free
    //         + drain the queue until it's empty by inserting the Order in either bids or asks + then this thread should perform the matching.
    //      4. we have to think on how we can make sure the matching engine doesn't waste resource, maybe implement a logic if we didn't see any movement and match on 5th attempt, then we make it sleep until
    //         there's a new Order.

    // TODO: trigger the matching engine here later..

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
        std::string order_type{};
        std::string price_input{};
        std::string quantity_input{};

        int price{};
        int quantity{};

        std::getline(stream, command, ' ');
        std::getline(stream, order_type, ' ');
        std::getline(stream, price_input, ' ');
        std::getline(stream, quantity_input, ' ');

        if (command == "list") {
            std::cout << jfc_order_book;
            continue;
        }

        if (auto [price_ptr, price_ec]{
            std::from_chars(price_input.data(), price_input.data() + price_input.size(), price)
        }; price_ec == std::errc::invalid_argument || price_ec == std::errc::result_out_of_range || (
               price_ptr != price_input.data() + price_input.size())) {
            std::cout << "Invalid price!\n";
            continue;
        }

        if (auto [quantity_ptr, quantity_ec]{
            std::from_chars(quantity_input.data(), quantity_input.data() + quantity_input.size(), quantity)
        }; quantity_ec == std::errc::invalid_argument || quantity_ec == std::errc::result_out_of_range || quantity_ptr
           != quantity_input.data() + quantity_input.size()) {
            std::cout << "Invalid quantity!\n";
            continue;
        }

        // TODO: let's create a simple test to make sure concurrency works and all of the orders are delivered and stored.
        if (command == "add") {
            uint64_t order_id = g_next_id.fetch_add(1);
            const auto now = std::chrono::system_clock::now();
            const auto order{
                Order{.id = static_cast<int>(order_id), .price = price, .quantity = quantity, .created_at = now}
            };

            std::jthread order_t(handle_order, std::move(order), order_type);
        }

    }

    return 0;
}
