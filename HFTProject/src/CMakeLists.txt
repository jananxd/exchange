add_executable(HFT)

target_sources(HFT
        PRIVATE
            main.cpp
            User.cpp

        PUBLIC
        FILE_SET HEADERS
        FILES
            User.h
)

target_compile_features(HFT PRIVATE cxx_std_20)

target_link_libraries(HFT
        PRIVATE
            HFTLib
)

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
