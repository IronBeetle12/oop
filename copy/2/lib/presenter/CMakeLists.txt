add_library(presenter_lib STATIC
    src/MainPresenter.cpp
)

target_include_directories(presenter_lib PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(presenter_lib PUBLIC model_lib)
