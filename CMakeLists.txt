cmake_minimum_required(VERSION 3.30)
project(sparseset)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_CXX_STANDARD 20)
add_executable(sparseset main.cpp
        ecs.hpp
        level.hpp
        actor.hpp
        entity.cpp
        vector.hpp
        entity.hpp
        ecs.cpp
        level.cpp
        actor.cpp
        player.hpp
        astar.hpp
        coinflip.cpp
        coinflip.hpp
        levelgeneration.cpp
        levelgeneration.hpp
        astar.cpp
        combat.cpp
        combat.hpp
        enemy.hpp
        enemy_types.hpp
        player.cpp
        enemy.cpp
        LevelManager.cpp
        LevelManager.hpp
        enemy_types.cpp)

#target_compile_options(sparseset PRIVATE -fsanitize=address -fsanitize-recover=address -fno-omit-frame-pointer)
#target_link_directories(sparseset PRIVATE "C:/Users/mkowa/CLionProjects/sparseset/cmake-build-release")
#target_link_libraries(sparseset PRIVATE  "$<LINK_LIBRARY:WHOLE_ARCHIVE,clang_rt.asan_dynamic-x86_64>" "$<LINK_LIBRARY:WHOLE_ARCHIVE,clang_rt.asan_dynamic_runtime_thunk-x86_64>")
