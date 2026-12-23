# Goal
The purpose of this project is to learn c++ and build an HFT system

## Setup
1. Generate cmake project
```shell
 cd HFTProject && cmake --preset HFT
```
2. Build
```shell
cmake --build build
```
3. Run
```shell
./build/HFT/HFT
```

4. Run the test
```
ctest --test-dir build
```

5. Way to detect memory leaks using test script (MacOS)
```
leaks --atExit -- ./build/tests/TestLockFreeQueue pop
```

## Dev logs

### Nov 22
- [x] Setup the repository
- [x] Create a CMake project
  - [x] Setup building/compiling and installation
  - [x] Make sure the actual app runs
- [x] Learn what is order book and plan on how we're going to start the project
___

### Nov 24
- [ ] Implement adding a bid order at a specific price
- [ ] Implement adding an ask order at a specific price
It should satisfy this condition:
Limit orders say "I want to buy/sell X quantity at price Y or better." They sit in the book waiting to be filled. If no match exists, the order rests at its price level. 
Market orders say "I want to buy/sell X quantity at whatever the best available price is right now." They walk through the resting limit orders, consuming liquidity.