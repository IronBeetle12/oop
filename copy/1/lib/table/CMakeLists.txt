add_library(table_lib STATIC src/tableRes.cpp)
target_link_libraries(table_lib PUBLIC res_lib)
target_include_directories(table_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
