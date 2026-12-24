target_sources(model_lib PRIVATE
    src/JsonBrigadeSerializer.cpp
)

target_include_directories(model_lib PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
    ${CMAKE_CURRENT_SOURCE_DIR}/dto
)

add_subdirectory(mappers)
