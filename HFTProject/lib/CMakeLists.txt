add_library(HFTLib
        LockFreeQueue.cpp
        LockFreeQueue.h)

target_sources(HFTLib
        PRIVATE
            OrderBook.cpp

        PUBLIC
            FILE_SET HEADERS
            FILES
                OrderBook.h
)

target_compile_features(HFTLib PRIVATE cxx_std_20)

