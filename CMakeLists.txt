cmake_minimum_required(VERSION 3.20)
project(Arkanoid LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SFML 3 REQUIRED COMPONENTS Graphics Window System)

add_library(arkanoid_core STATIC
    App.cpp
    Bonus.cpp
    Game.cpp
    GameState.cpp
    Menu.cpp
    Paletka.cpp
    Pilka.cpp
    ScoreManager.cpp
    Stone.cpp
)
target_include_directories(arkanoid_core PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(arkanoid_core PUBLIC SFML::Graphics SFML::Window SFML::System)

add_executable(arkanoid main.cpp)
target_link_libraries(arkanoid PRIVATE arkanoid_core)

if(EXISTS "${CMAKE_CURRENT_SOURCE_DIR}/arial.ttf")
    configure_file(arial.ttf "${CMAKE_CURRENT_BINARY_DIR}/arial.ttf" COPYONLY)
endif()

include(FetchContent)
FetchContent_Declare(
    Catch2
    GIT_REPOSITORY https://github.com/catchorg/Catch2.git
    GIT_TAG v3.7.1
)
FetchContent_MakeAvailable(Catch2)

add_executable(arkanoid_tests Tests.cpp)
target_link_libraries(arkanoid_tests PRIVATE arkanoid_core Catch2::Catch2WithMain)

include(CTest)
include(Catch)
catch_discover_tests(arkanoid_tests)