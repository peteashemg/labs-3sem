include(FetchContent)

set(INSTALL_GTEST OFF CACHE BOOL "" FORCE)
set(BUILD_GMOCK OFF CACHE BOOL "" FORCE)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)

FetchContent_Declare(
    googletest
    GIT_REPOSITORY https://github.com/google/googletest.git
    GIT_TAG        v1.14.0
)
FetchContent_MakeAvailable(googletest)

include(GoogleTest)

set(TEST_SOURCES
    test_array.cpp
    test_linked_list.cpp
    test_doubly_linked_list.cpp
    test_stack.cpp
    test_queue.cpp
    test_hash_table.cpp
    test_binary_tree.cpp
    test_serialization.cpp
)

add_executable(lab3_tests ${TEST_SOURCES})
target_link_libraries(lab3_tests
    PRIVATE
        datastructs
        GTest::gtest
        GTest::gtest_main
)

target_include_directories(lab3_tests BEFORE PRIVATE
    ${googletest_SOURCE_DIR}/googletest/include
)


gtest_discover_tests(lab3_tests)
