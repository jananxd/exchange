add_executable(TestHFTProject)

target_sources(TestHFTProject
        PRIVATE
        TestOrderBookFunctions.cpp
)

target_link_libraries(TestHFTProject
        PRIVATE
            HFTLib
)

function(OrderBookTest op)
    add_test(
            NAME ${op}
            COMMAND TestHFTProject ${op}
    )
endfunction()

OrderBookTest(add_bid)