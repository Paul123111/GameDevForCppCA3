cmake_minimum_required(VERSION 3.21)
project(CMakeSFMLProject LANGUAGES CXX)

include(FetchContent)
FetchContent_Declare(SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG 2.6.x)
FetchContent_MakeAvailable(SFML)
# Maths lib
add_library(lib_maths INTERFACE
        lib_maths/maths.h)
target_sources(lib_maths INTERFACE "${CMAKE_SOURCE_DIR}/lib_maths/maths.h")
target_include_directories(lib_maths INTERFACE "${CMAKE_SOURCE_DIR}/lib_maths" SYSTEM INTERFACE ${SFML_INCS})
target_link_libraries(lib_maths INTERFACE sfml-system)

# B2D - Box2D phyics library
add_subdirectory("lib/b2d/Box2D")
include_directories("lib/b2d/Box2D/")
set(B2D_INCS "lib/b2d/Box2D/")
link_directories("${CMAKE_BINARY_DIR}/lib/sfml/lib")

## Tile loader lib
file(GLOB_RECURSE SOURCE_FILES lib_tile_level_loader/*.cpp lib_tile_level_loader/*.h)
add_library(lib_tile_level_loader STATIC ${SOURCE_FILES}
        lib_tile_level_loader/levelSystem.cpp
        lib_tile_level_loader/levelSystem.h)
target_include_directories(lib_tile_level_loader INTERFACE "${CMAKE_SOURCE_DIR}/lib_tile_level_loader/" )
target_link_libraries(lib_tile_level_loader sfml-graphics lib_maths)

# ecm lib
file(GLOB_RECURSE SOURCE_FILES lib_ecm/*.cpp lib_ecm/*.h)
add_library(lib_ecm STATIC ${SOURCE_FILES}
        lib_ecm/ecm.cpp
        lib_ecm/ecm.h)
target_include_directories(lib_ecm INTERFACE "${CMAKE_SOURCE_DIR}/lib_ecm" )
target_link_libraries(lib_ecm PRIVATE lib_maths sfml-graphics)

# engine lib
file(GLOB_RECURSE SOURCE_FILES engine/*.cpp engine/*.h)
add_library(lib_engine STATIC ${SOURCE_FILES}
        engine/engine.cpp
        engine/engine.h
        engine/engine.cpp
        engine/engine.h
        engine/scene.cpp
        engine/scene.h
        engine/system_renderer.cpp
        engine/system_renderer.h
        engine/system_physics.cpp
        engine/system_physics.h
        engine/system_resources.cpp
        engine/system_resources.h)
target_include_directories(lib_engine INTERFACE "${CMAKE_SOURCE_DIR}/engine" PUBLIC SYSTEM ${B2D_INCS})
target_link_libraries(lib_engine PRIVATE lib_maths lib_ecm sfml-graphics Box2D)

# graph lib
file(GLOB_RECURSE SOURCE_FILES lib_graph/*.cpp lib_graph/*.h)
add_library(lib_graph STATIC ${SOURCE_FILES}
        lib_ai/astar.cpp
        lib_ai/astar.h
        lib-graph/graph.cpp
        lib-graph/graph.h)
target_include_directories(lib_graph INTERFACE "${CMAKE_SOURCE_DIR}/lib_graph" )
target_link_libraries(lib_graph PRIVATE lib_maths)

# ai lib
file(GLOB_RECURSE SOURCE_FILES lib_ai/*.cpp lib_ai/*.h)
add_library(lib_ai STATIC ${SOURCE_FILES}
        lib_ai/astar.cpp
        lib_ai/astar.h
)
target_include_directories(lib_ai INTERFACE "${CMAKE_SOURCE_DIR}/lib_ai" )
target_link_libraries(lib_ai PRIVATE lib_maths sfml-system)

# pool lib
file(GLOB_RECURSE SOURCE_FILES lib_pool/*.h)
add_library(lib_pool STATIC ${SOURCE_FILES}
        lib_pool/GenericObjectPool.h
)
set_target_properties(lib_pool PROPERTIES LINKER_LANGUAGE CXX)
target_include_directories(lib_pool INTERFACE "${CMAKE_SOURCE_DIR}/lib_pool" )
target_link_libraries(lib_pool PRIVATE sfml-graphics sfml-window sfml-system)

add_executable(CMakeSFMLProject src/main.cpp
        src/eng/entity.cpp
        src/eng/entity.h
        src/pacman/player.cpp
        src/pacman/player.h
        src/pacman/player.h
        src/pacman/player.cpp
        src/pacman/ghost.cpp
        src/pacman/ghost.h
        src/pacman/pacman.cpp
        src/pacman/pacman.h
        src/pacman/pacman.h
        src/eng/cmp_sprite.cpp
        src/eng/cmp_sprite.h
        src/eng/cmp_actor_movement.cpp
        src/eng/cmp_actor_movement.h
        src/eng/cmp_actor_movement.h
        src/eng/cmp_player_movement.cpp
        src/eng/cmp_player_movement.h
        src/eng/cmp_enemy_ai.cpp
        src/eng/cmp_enemy_ai.h
        src/eng/cmp_enemy_ai.h
        src/eng/cmp_pickup.cpp
        src/eng/cmp_pickup.h
        src/eng/cmp_pickup.h
        src/rts/rts.cpp
        src/rts/rts.h
        src/components/selection_box.cpp
        src/components/selection_box.h
        src/components/observer.cpp
        src/components/observer.h
        src/components/cmp_unit.cpp
        src/components/cmp_unit.h
        src/components/cmp_player_unit.cpp
        src/components/cmp_player_unit.h
        src/rts/levelEditor.cpp
        src/rts/levelEditor.h
        src/states/wander_state.cpp
        src/states/wander_state.h
        src/states/unit_state.h
        src/states/attack_state.cpp
        src/states/attack_state.h
        src/components/cmp_physics.cpp
        src/components/cmp_physics.h
        src/states/command_state.cpp
        src/states/command_state.h
        src/components/cmp_shooting.cpp
        src/components/cmp_shooting.h)
target_link_libraries(CMakeSFMLProject PRIVATE sfml-graphics lib_tile_level_loader lib_ecm lib_engine lib_graph lib_ai Box2D lib_pool)
target_compile_features(CMakeSFMLProject PRIVATE cxx_std_17)
if (WIN32 AND BUILD_SHARED_LIBS)
    add_custom_command(TARGET CMakeSFMLProject POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy $<TARGET_RUNTIME_DLLS:CMakeSFMLProject> $<TARGET_FILE_DIR:CMakeSFMLProject> COMMAND_EXPAND_LISTS)
endif()

## add resources dir
add_custom_target(copy_resources ALL COMMAND ${CMAKE_COMMAND}
        -E copy_directory
        "${PROJECT_SOURCE_DIR}/res"
        ${PROJECT_BINARY_DIR}/res
)
add_dependencies(CMakeSFMLProject copy_resources)

install(TARGETS CMakeSFMLProject)
