cmake_minimum_required(VERSION 3.25)

option(BUILD_TESTING "Enable testing and build tests" ON)

project(HFT VERSION 1.0.0)

add_subdirectory(lib)
add_subdirectory(src)

if(BUILD_TESTING)
    enable_testing()
    add_subdirectory(tests)
endif()