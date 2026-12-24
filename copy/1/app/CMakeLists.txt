add_executable(app src/main.cpp src/menu.cpp)
target_include_directories(app PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_link_libraries(app PRIVATE table_lib res_lib)
