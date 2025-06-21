cmake_minimum_required(VERSION 3.30)
project(sparseset)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
set(CMAKE_CXX_STANDARD 20)

#set(CMAKE_CXX_FLAGS "-static")
#set(SFML_STATIC_LIBRARIES TRUE)
#set(SFML_STATIC TRUE)

include(FetchContent)
FetchContent_Declare(SFML
        GIT_REPOSITORY https://github.com/SFML/SFML.git
        GIT_TAG 3.0.0
        GIT_SHALLOW ON
        EXCLUDE_FROM_ALL
        SYSTEM)
FetchContent_MakeAvailable(SFML)
set(SFML_DIR cmake-build-debug/_deps/sfml-build)

set(BUILD_SHARED_LIBS OFF)
set(TGUI_BACKEND SFML_GRAPHICS)
set(TGUI_CXX_STANDARD 20)
set(TGUI_BUILD_GUI_BUILDER TRUE)
FetchContent_Declare(
        TGUI
        GIT_REPOSITORY https://github.com/texus/TGUI
        GIT_TAG v1.9.0  # Change this to wanted version
)

FetchContent_MakeAvailable(TGUI)

add_executable(sparseset src/main.cpp
        src/ecs.hpp
        src/level.hpp
        src/actor.hpp
        src/entity.cpp
        src/vector.hpp
        src/entity.hpp
        src/ecs.cpp
        src/level.cpp
        src/actor.cpp
        src/player.hpp
        src/astar.hpp
        src/coinflip.cpp
        src/coinflip.hpp
        src/levelgeneration.cpp
        src/levelgeneration.hpp
        src/astar.cpp
        src/combat.cpp
        src/combat.hpp
        src/enemy.hpp
        src/enemy_types.hpp
        src/player.cpp
        src/enemy.cpp
        src/LevelManager.cpp
        src/LevelManager.hpp
        src/enemy_types.cpp
        src/rendering.cpp
        src/rendering.hpp
        src/constants.hpp)

target_link_libraries(sparseset PRIVATE SFML::Graphics)
target_link_libraries(sparseset PRIVATE SFML::Window)
target_link_libraries(sparseset PRIVATE SFML::System)
target_link_libraries(sparseset PRIVATE freetype)
target_link_libraries(sparseset PRIVATE TGUI::TGUI)

if(WIN32)
    target_link_libraries(sparseset PRIVATE winmm)
    target_link_libraries(sparseset PRIVATE opengl32)
    target_link_libraries(sparseset PRIVATE gdi32)
endif(WIN32)

#target_compile_options(sparseset PRIVATE -fsanitize=address -fsanitize-recover=address -fno-omit-frame-pointer)
#target_link_directories(sparseset PRIVATE "C:/Users/mkowa/CLionProjects/sparseset/cmake-build-release")
#target_link_libraries(sparseset PRIVATE  "$<LINK_LIBRARY:WHOLE_ARCHIVE,clang_rt.asan_dynamic-x86_64>" "$<LINK_LIBRARY:WHOLE_ARCHIVE,clang_rt.asan_dynamic_runtime_thunk-x86_64>")



