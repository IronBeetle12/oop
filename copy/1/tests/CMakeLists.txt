find_package(Catch2 3 REQUIRED)

add_executable(tests simple_class_test.cpp complex_class_test.cpp)

target_link_libraries(tests PRIVATE res_lib table_lib Catch2::Catch2WithMain)
include(CTest)
include(Catch)
catch_discover_tests(tests)
