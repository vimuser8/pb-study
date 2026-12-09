cmake_minimum_required(VERSION 3.20)
project(pb_study CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(ecc_lib STATIC
    ecc/field_element.cpp
    ecc/point.cpp
)
target_include_directories(ecc_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(main main.cpp)
target_link_libraries(main PRIVATE ecc_lib)

enable_testing()
add_subdirectory(tests)
