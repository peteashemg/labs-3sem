cmake_minimum_required(VERSION 3.16)
project(lab3_oop LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(NOT CMAKE_BUILD_TYPE)
    set(CMAKE_BUILD_TYPE Debug)
endif()

option(ENABLE_COVERAGE "Enable coverage reporting" OFF)
if(ENABLE_COVERAGE)
    if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
        add_compile_options(--coverage -O0 -g)
        add_link_options(--coverage)
    else()
        message(WARNING "Coverage is only supported for GCC/Clang")
    endif()
endif()

add_library(datastructs STATIC
    src/array.cpp
    src/linked_list.cpp
    src/doubly_linked_list.cpp
    src/stack.cpp
    src/queue.cpp
    src/hash_table.cpp
    src/binary_tree.cpp
)
target_include_directories(datastructs PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)

add_executable(lab3_app src/main.cpp)
target_link_libraries(lab3_app PRIVATE datastructs)

option(BUILD_TESTS "Build unit tests" ON)
if(BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

option(BUILD_BENCHMARKS "Build benchmarks" ON)
if(BUILD_BENCHMARKS)
    add_executable(benchmarks benchmarks/bench.cpp)
    target_link_libraries(benchmarks PRIVATE datastructs)
    if(NOT MSVC)
        target_compile_options(benchmarks PRIVATE -O2)
    endif()
endif()
