cmake_minimum_required(VERSION 3.20)
project(DungeonHeart VERSION 1.0.0 LANGUAGES CXX)

include(FetchContent)
include(CTest)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

option(BUILD_GRAPHICAL_GAME "Build the raylib game executable" ON)
if(BUILD_GRAPHICAL_GAME)
    set(BUILD_EXAMPLES OFF CACHE BOOL "Build raylib examples" FORCE)
    set(BUILD_GAMES OFF CACHE BOOL "Build raylib games" FORCE)
    FetchContent_Declare(raylib
        GIT_REPOSITORY https://github.com/raysan5/raylib.git
        GIT_TAG 6.2
        GIT_SHALLOW TRUE
    )
    FetchContent_MakeAvailable(raylib)
endif()

set(DUNGEON_HEART_MODEL_SOURCES
    src/model/Grid.cpp
    src/model/Level.cpp
    src/model/GameModel.cpp
    src/model/PlayingState.cpp
    src/model/WonState.cpp
    src/model/LostState.cpp
    src/factory/BuiltInLevelFactory.cpp
    src/factory/TextLevelFactory.cpp
    src/command/MoveCommand.cpp
    src/command/RestartCommand.cpp
    src/command/CommandHistory.cpp
    src/command/UndoCommand.cpp
    src/controller/GameController.cpp
)

add_library(dungeon_heart_core ${DUNGEON_HEART_MODEL_SOURCES})
target_include_directories(dungeon_heart_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_compile_features(dungeon_heart_core PUBLIC cxx_std_17)

if(BUILD_GRAPHICAL_GAME)
    add_executable(dungeon_heart
        src/main.cpp
        src/app/Application.cpp
        src/controller/InputHandler.cpp
        src/view/GraphicalView.cpp
    )
    target_link_libraries(dungeon_heart PRIVATE dungeon_heart_core raylib)
    target_compile_definitions(dungeon_heart PRIVATE
        DUNGEON_HEART_LEVELS_DIR="${CMAKE_CURRENT_SOURCE_DIR}/levels"
    )

endif()

if(MSVC)
    target_compile_options(dungeon_heart_core PRIVATE /W4 /permissive-)
    if(BUILD_GRAPHICAL_GAME)
        target_compile_options(dungeon_heart PRIVATE /W4 /permissive-)
    endif()
else()
    target_compile_options(dungeon_heart_core PRIVATE -Wall -Wextra -Wpedantic)
    if(BUILD_GRAPHICAL_GAME)
        target_compile_options(dungeon_heart PRIVATE -Wall -Wextra -Wpedantic)
    endif()
endif()

if(BUILD_TESTING)
    set(gtest_force_shared_crt ON CACHE BOOL "Use shared CRT on Windows" FORCE)
    FetchContent_Declare(googletest
        GIT_REPOSITORY https://github.com/google/googletest.git
        GIT_TAG v1.17.0
        GIT_SHALLOW TRUE
    )
    FetchContent_MakeAvailable(googletest)
    add_executable(dungeon_heart_tests
        tests/ModelTests.cpp
        tests/CommandTests.cpp
        tests/FactoryTests.cpp
        tests/ControllerTests.cpp
        tests/LevelProgressionTests.cpp
    )
    target_link_libraries(dungeon_heart_tests PRIVATE dungeon_heart_core GTest::gtest_main)
    target_compile_definitions(dungeon_heart_tests PRIVATE
        DUNGEON_HEART_LEVELS_DIR="${CMAKE_CURRENT_SOURCE_DIR}/levels"
    )
    include(GoogleTest)
    gtest_discover_tests(dungeon_heart_tests)
endif()
