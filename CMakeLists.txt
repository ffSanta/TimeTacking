cmake_minimum_required(VERSION 4.1.2)

project(clm)

set(CMAKE_CXX_STANDARD 17)

find_package(SQLite3 REQUIRED)

add_subdirectory(mylib)

add_executable(clm main.cpp)

target_include_directories(${PROJECT_NAME} PUBLIC /usr/include/SFML)

target_link_libraries(${PROJECT_NAME} PRIVATE mylib SQLite::SQLite3)
target_link_libraries(${PROJECT_NAME} PUBLIC sfml-system sfml-window sfml-graphics)

