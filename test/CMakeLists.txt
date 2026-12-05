add_executable(flight_tests
    tests/flash_chip_test.cpp
)

target_include_directories(flight_tests PRIVATE mocks)

target_link_libraries(flight_tests PRIVATE
    flightlogic
    GTest::gtest_main
    GTest::gmock
)

include(GoogleTest)
gtest_discover_tests(flight_tests)