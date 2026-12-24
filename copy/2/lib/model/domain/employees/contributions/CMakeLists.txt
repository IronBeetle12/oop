target_sources(model_lib PRIVATE src/Add.cpp src/Multi.cpp)

target_include_directories(model_lib PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
