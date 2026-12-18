cmake_minimum_required(VERSION 3.14)
project(DES_lab LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
find_package(Threads REQUIRED)
add_library(crypto 
    src/bit_utils.cpp
    src/padding.cpp
    src/feistel.cpp 
    src/des.cpp
    src/triple_des.cpp
    src/deal.cpp
    src/context.cpp
)
target_include_directories(crypto PUBLIC include)
target_link_libraries(crypto PUBLIC Threads::Threads)
add_executable(DES_lab src/main.cpp)
target_link_libraries(DES_lab PRIVATE crypto)
option(BUILD_TESTS "Build Google Test executable" ON)
if(BUILD_TESTS)
    find_package(GTest 1.15 QUIET)
    if(NOT GTest_FOUND)
        include(FetchContent)
        FetchContent_Declare(googletest
            URL https://github.com/google/googletest/archive/refs/tags/v1.15.0.tar.gz
        )
        FetchContent_MakeAvailable(googletest)
    endif()
    add_executable(DES_tests
        test/bits_test.cpp
        test/padding_test.cpp
        test/des_test.cpp
        test/triple_des_test.cpp
        test/deal_test.cpp
        test/modes_test.cpp
        test/files_test.cpp
    )
    target_link_libraries(DES_tests PRIVATE crypto GTest::gtest_main)
endif()

