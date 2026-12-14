find_package(Catch2 3 REQUIRED)
include(Catch)

add_executable(test_fe256 test_fe256.cpp)
target_link_libraries(test_fe256 PRIVATE src_lib Catch2::Catch2WithMain)
catch_discover_tests(test_fe256)

add_executable(test_ecc test_ecc.cpp)
target_link_libraries(test_ecc PRIVATE src_lib Catch2::Catch2WithMain)
catch_discover_tests(test_ecc)

add_executable(test_ch03 test_ch03.cpp)
target_link_libraries(test_ch03 PRIVATE src_lib Catch2::Catch2WithMain)
catch_discover_tests(test_ch03)

add_executable(test_u256 test_u256.cpp)
target_link_libraries(test_u256 PRIVATE src_lib Catch2::Catch2WithMain)
catch_discover_tests(test_u256)
