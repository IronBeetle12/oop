add_executable(unit_tests
    ModelTests.cpp
)

target_link_libraries(unit_tests PRIVATE
    model_lib
    Catch2::Catch2WithMain
)

include(CTest)
include(Catch)
catch_discover_tests(unit_tests)
