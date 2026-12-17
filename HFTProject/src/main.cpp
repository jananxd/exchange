#include <iostream>
#include <OrderBook.h>
#include <chrono>
#include <string>
#include <sstream>
#include <charconv>
#include <system_error>


int main() {
    std::string input{};
    // TODO:
    //      - [x] 1. we need to somehow create an instance of OrderBook, creating it on app load might make sense as well.
    //      2. when add_bid or add_ask is trigger, we need allow multiple producers to insert the Order to a queue like structure and should be lock free
    //      3. we need to implement a single matching engine per OrderBook, this will consume a queue like structure that is lock free
    //         + drain the queue until it's empty by inserting the Order in either bids or asks + then this thread should perform the matching.
    //      4. we have to think on how we can make sure the matching engine doesn't waste resource, maybe implement a logic if we didn't see any movement and match on 5th attempt, then we make it sleep until
    //         there's a new Order.

    OrderBook jfc_order_book{"JFC"};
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
        // sample: add bid/ask <symbol> <price> <quantity>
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


        if (command == "add") {
            if (order_type == "bid") {
                std::cout << "bid";
                // TODO: implement adding of bid.

            } else if (order_type == "ask") {
                // TODO: implement adding of ask.

            }
        }
    }

    return 0;
}
