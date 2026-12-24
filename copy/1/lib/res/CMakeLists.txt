add_library(res_lib STATIC src/res.cpp)
target_include_directories(res_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
