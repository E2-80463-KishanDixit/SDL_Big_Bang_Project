cmake_minimum_required(VERSION 3.10)
project(SDLProject)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Use pkg-config to find SDL2
find_package(PkgConfig REQUIRED)
pkg_check_modules(SDL2 REQUIRED sdl2)

include_directories(${SDL2_INCLUDE_DIRS})
link_directories(${SDL2_LIBRARY_DIRS})
add_definitions(${SDL2_CFLAGS_OTHER})

add_executable(sdl_app main.cpp Screen.cpp Particle.cpp Swarm.cpp)
target_link_libraries(sdl_app ${SDL2_LIBRARIES})
