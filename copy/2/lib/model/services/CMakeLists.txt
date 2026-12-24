target_sources(model_lib PRIVATE
    src/BrigadeService.cpp
    src/ProductService.cpp
    src/RandomGenerator.cpp
    src/RelService.cpp
    src/SimulationService.cpp
    src/WorkSiteService.cpp
)

target_include_directories(model_lib PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

add_subdirectory(strategy)
