
cmake_minimum_required(VERSION 3.16)

project(MyProject)

set(CMAKE_CXX_STANDARD 23)

add_compile_options(--coverage)
add_link_options(--coverage)

add_subdirectory(lib)
add_subdirectory(app)

enable_testing()
add_subdirectory(tests)
