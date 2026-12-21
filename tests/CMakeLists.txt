find_package(Catch2 3 REQUIRED)
include(Catch)

add_executable(test_field_element test_field_element.cpp)
target_link_libraries(test_field_element PRIVATE src_lib Catch2::Catch2WithMain)
catch_discover_tests(test_field_element)

add_executable(test_ecc test_ecc.cpp)
target_link_libraries(test_ecc PRIVATE src_lib Catch2::Catch2WithMain)
catch_discover_tests(test_ecc)

add_executable(test_ch03 test_ch03.cpp)
target_link_libraries(test_ch03 PRIVATE src_lib Catch2::Catch2WithMain)
catch_discover_tests(test_ch03)

add_executable(test_hash test_hash.cpp)
target_link_libraries(test_hash PRIVATE src_lib Catch2::Catch2WithMain)
catch_discover_tests(test_hash)

add_executable(test_private_key test_private_key.cpp)
target_link_libraries(test_private_key PRIVATE src_lib Catch2::Catch2WithMain)
catch_discover_tests(test_private_key)

add_executable(test_secp256k1 test_secp256k1.cpp)
target_link_libraries(test_secp256k1 PRIVATE src_lib Catch2::Catch2WithMain)
catch_discover_tests(test_secp256k1)

add_executable(test_s256_point test_s256_point.cpp)
target_link_libraries(test_s256_point PRIVATE src_lib Catch2::Catch2WithMain)
catch_discover_tests(test_s256_point)
