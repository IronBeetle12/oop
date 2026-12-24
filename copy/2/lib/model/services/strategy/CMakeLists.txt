target_sources(model_lib PRIVATE
    src/EnemyPair.cpp
    src/FriendTriple.cpp
    src/ProblemSite.cpp
    src/SiteOutput.cpp
    src/TasksCompleted.cpp
)

target_include_directories(model_lib PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)
