add_executable(HFT)

target_sources(HFT
        PRIVATE
            main.cpp
            OrderBook.cpp

        PUBLIC
            FILE_SET myHeaders
            TYPE HEADERS
)

target_compile_features(HFT PRIVATE cxx_std_20)

if(
(CMAKE_CXX_COMPILER_ID STREQUAL "MSVC") OR
(CMAKE_CXX_COMPILER_FRONTEND_VARIANT STREQUAL "MSVC")
)

    target_compile_options(HFT PRIVATE /W3)

elseif(
(CMAKE_CXX_COMPILER_ID STREQUAL "GNU") OR
(CMAKE_CXX_COMPILER_ID MATCHES "Clang")
)

    target_compile_options(HFT PRIVATE -Wall)

endif()
