add_executable(weft-tests test.cpp)

target_link_libraries(weft-tests PRIVATE weft::weft)

add_test(NAME weft_tests COMMAND weft-tests)
