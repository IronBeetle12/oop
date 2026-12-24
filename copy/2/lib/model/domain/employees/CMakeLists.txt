target_sources(model_lib PRIVATE
    src/BaseEmployee.cpp
    src/Foreman.cpp
    src/Master.cpp
    src/Worker.cpp
)

target_include_directories(model_lib PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

add_subdirectory(contributions)
