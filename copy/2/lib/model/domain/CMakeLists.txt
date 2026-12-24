target_sources(model_lib PRIVATE
    src/Brigade.cpp
    src/RelReader.cpp
    src/RelWriter.cpp
    src/WorkSite.cpp
)

target_include_directories(model_lib PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

add_subdirectory(employees)
