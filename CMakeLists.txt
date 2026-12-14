cmake_minimum_required(VERSION 3.20)
project(Arkanoid LANGUAGES CXX)


set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)


include(FetchContent)
set(FETCHCONTENT_QUIET OFF)



# SFML - GRAPHICS
FetchContent_Declare(
    SFML
    GIT_REPOSITORY https://github.com/SFML/SFML.git
    GIT_TAG        3.1.0
)
set(SFML_BUILD_AUDIO OFF)
set(SFML_BUILD_NETWORK OFF)

FetchContent_MakeAvailable(SFML)



# CATCH2 - TESTING
FetchContent_Declare(
    Catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG        v3.16.0
)
FetchContent_MakeAvailable(Catch2)



# ACTUAL THINGS TO COMPILE
set(GAME_CORE_SOURCES 
    src/core/Ball.cpp
    src/core/Paddle.cpp
    src/core/Brick.cpp
    src/core/Arena.cpp 
    src/core/Player.cpp
    src/core/World.cpp
    src/core/Geometry.cpp
    src/core/LevelBuilder.cpp
    src/core/LevelParameters.cpp
    src/core/LevelGenerator.cpp
    src/core/Savefile.cpp
)

add_library(GameCore ${GAME_CORE_SOURCES})
target_include_directories(GameCore PUBLIC src/include)

add_executable(Arkanoid
    src/app/main.cpp
    src/app/Renderer.cpp
    src/app/Controller.cpp
    src/app/Game.cpp
    src/app/Menu.cpp
    )
target_link_libraries(Arkanoid PUBLIC GameCore SFML::Graphics)

# UNIT TESTS
enable_testing()
list(APPEND CMAKE_MODULE_PATH ${catch2_SOURCE_DIR}/extras)
include(Catch)

add_executable(tests 
    testing/test_brick.cpp
    testing/test_arena.cpp
    testing/test_ball.cpp
    testing/test_levelbuilder.cpp
    testing/test_geometry.cpp
    testing/test_paddle.cpp
    testing/test_player.cpp
    testing/test_world.cpp
    testing/test_levelgenerator.cpp
    testing/test_levelparameters.cpp
    )
    
target_link_libraries(tests PUBLIC Catch2::Catch2WithMain GameCore)

catch_discover_tests(tests ADD_TAGS_AS_LABELS)

# copying ./assets folder to Arkanoid executable directory to avoid filepath errs
add_custom_command(TARGET Arkanoid POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/assets
            $<TARGET_FILE_DIR:Arkanoid>/assets)