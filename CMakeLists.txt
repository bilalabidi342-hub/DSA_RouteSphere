

cmake_minimum_required(VERSION 3.16)
project(SchoolBus CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Console program
add_executable(console_app
    console/main_console.cpp
    core/routing/RoutingEngine.cpp
    core/routing/Graph.cpp
)

# Fleet Management test
add_executable(fleet_test
    tests/fleet_test.cpp
)

# Download and build Raylib automatically
include(FetchContent)
set(CMAKE_POLICY_VERSION_MINIMUM 3.5)
set(BUILD_EXAMPLES OFF CACHE BOOL "" FORCE)

FetchContent_Declare(
    raylib
    GIT_REPOSITORY https://github.com/raysan5/raylib.git
    GIT_TAG 5.5
    GIT_SHALLOW TRUE
)

FetchContent_MakeAvailable(raylib)

# Raylib test
add_executable(raylib_test ui/raylib_test.cpp)
target_link_libraries(raylib_test raylib)

# Main graphical application
add_executable(main_ui ui/main_ui.cpp)
target_link_libraries(main_ui raylib)
