cmake_minimum_required(VERSION 3.16)
project(runlog LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)
find_package(libpqxx REQUIRED)

add_executable(runlog src/main.cpp src/db.hpp)
target_link_libraries(runlog PRIVATE Qt6::Widgets libpqxx::pqxx)
target_compile_definitions(runlog PRIVATE RUNLOG_SQL_DIR="${CMAKE_SOURCE_DIR}/sql")
