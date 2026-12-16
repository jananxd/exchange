#include <iostream>
#include <OrderBook.h>
#include <chrono>
#include <string>
#include <sstream>

int main () {
    std::string input {};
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
        for (std::string line; std::getline(stream, line, ' ');) {
            std::cout << line << '\n';
        }
    }

    return 0;
}
