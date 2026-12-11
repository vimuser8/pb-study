add_executable(test_field_element test_field_element.cpp)
target_link_libraries(test_field_element PRIVATE ecc_lib)
add_test(NAME FieldElementTests COMMAND test_field_element)

add_executable(test_point test_point.cpp)
target_link_libraries(test_point PRIVATE ecc_lib)
add_test(NAME PointTests COMMAND test_point)

add_executable(test_ch03 test_ch03.cpp)
target_link_libraries(test_ch03 PRIVATE ecc_lib)
add_test(NAME Ch03Tests COMMAND test_ch03)
