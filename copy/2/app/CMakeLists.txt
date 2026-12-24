add_executable(brigade_app
    main.cpp
)

target_link_libraries(brigade_app PRIVATE
    view_lib
    presenter_lib
    model_lib
)
