add_library(view_lib STATIC
    src/ConsoleView.cpp
)

target_include_directories(view_lib PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(view_lib PUBLIC presenter_lib)
