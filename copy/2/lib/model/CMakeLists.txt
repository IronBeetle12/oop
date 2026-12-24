add_library(model_lib STATIC
    src/Model.cpp
)

target_include_directories(model_lib PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(model_lib PUBLIC nlohmann_json::nlohmann_json)

add_subdirectory(domain)
add_subdirectory(serialization)
add_subdirectory(services)
