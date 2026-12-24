target_sources(model_lib PRIVATE
    src/ForemanMapper.cpp
    src/MapperService.cpp
    src/MasterMapper.cpp
    src/RelMapper.cpp
    src/WorkerMapper.cpp
)

target_include_directories(model_lib PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)
