add_library(HFTLib)

target_sources(HFTLib
        PRIVATE
            OrderBook.cpp
            LockFreeQueue.cpp

        PUBLIC
            FILE_SET HEADERS
            FILES
                OrderBook.h
                LockFreeQueue.h
)

target_compile_features(HFTLib PRIVATE cxx_std_20)

