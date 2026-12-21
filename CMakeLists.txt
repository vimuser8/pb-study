cmake_minimum_required(VERSION 3.20)
project(pb_study CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(src_lib STATIC
    src/field_element.cpp
    src/hash.cpp
    src/point.cpp
    src/private_key.cpp
    src/secp256k1.h
    src/signature.cpp
    src/s256_point.cpp
)
find_package(Boost REQUIRED)
target_link_libraries(src_lib PUBLIC Boost::boost)

find_package(OpenSSL REQUIRED)
target_link_libraries(src_lib PRIVATE OpenSSL::Crypto)

target_include_directories(src_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(main main.cpp)
target_link_libraries(main PRIVATE src_lib)

enable_testing()
add_subdirectory(tests)
