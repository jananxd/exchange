add_executable(TestHFTProject)
add_executable(TestLockFreeQueue)

target_sources(TestHFTProject
        PRIVATE
            TestOrderBookFunctions.cpp
)

target_sources(TestLockFreeQueue
        PRIVATE
            TestLockFreeQueueFunctions.cpp
)

target_link_libraries(TestHFTProject
        PRIVATE
            HFTLib
)

target_link_libraries( TestLockFreeQueue
        PRIVATE
            HFTLib
)

target_compile_features(TestHFTProject PRIVATE cxx_std_20)
target_compile_features(TestLockFreeQueue PRIVATE cxx_std_20)

function(OrderBookTest op)
    add_test(
            NAME ${op}
            COMMAND TestHFTProject ${op}
    )
endfunction()

function(LockFreeQueueTest op)
    add_test(
            NAME ${op}
            COMMAND TestLockFreeQueue ${op}
    )
endfunction()

OrderBookTest(add_bid)
OrderBookTest(add_ask)
OrderBookTest(best_bid)
OrderBookTest(best_ask)

LockFreeQueueTest(push)
LockFreeQueueTest(pop)
