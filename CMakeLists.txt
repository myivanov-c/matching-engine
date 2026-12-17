cmake_minimum_required(VERSION 3.20)
project (matching_engine LANGUAGES CXX)

option(ENABLE_SANITIZERS "Build tests with ASan and UBSan" OFF)
option(BUILD_BENCHMARKS "Build benchmarks" OFF)

set (CMAKE_CXX_STANDARD 20)
set (CMAKE_CXX_STANDARD_REQUIRED ON)
set (CMAKE_CXX_EXTENSIONS OFF)

include (FetchContent)
FetchContent_Declare(
	googletest
	URL https://github.com/google/googletest/archive/refs/tags/v1.17.0.zip
)
FetchContent_MakeAvailable(googletest)


if(BUILD_BENCHMARKS)
  FetchContent_Declare(
    benchmark
    URL https://github.com/google/benchmark/archive/refs/tags/v1.9.1.zip
  )
  set(BENCHMARK_ENABLE_TESTING OFF CACHE BOOL "" FORCE)
  FetchContent_MakeAvailable(benchmark)

  add_executable(order_book_bench bench/order_book_bench.cpp)
  target_include_directories(order_book_bench PRIVATE include)
  target_link_libraries(order_book_bench PRIVATE benchmark::benchmark_main)
endif()


enable_testing()
add_executable(order_book_tests tests/order_book_test.cpp tests/fuzz_test.cpp tests/book_side_test.cpp)
target_include_directories(order_book_tests PRIVATE include)
target_compile_options(order_book_tests PRIVATE -Wall -Wextra -Werror -Wpedantic)

if(ENABLE_SANITIZERS)
  target_compile_options(order_book_tests PRIVATE -fsanitize=address,undefined -g)
  target_link_options(order_book_tests PRIVATE -fsanitize=address,undefined)
endif()

target_link_libraries(order_book_tests PRIVATE GTest::gtest_main)

include (GoogleTest)
gtest_discover_tests(order_book_tests)