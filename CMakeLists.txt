cmake_minimum_required(VERSION 3.16)

project(BAP LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SFML 3 REQUIRED COMPONENTS Graphics Window System)

add_executable(bap
    src/bap.cpp
    src/simulation.cpp
    src/environment.cpp
    src/simpleagent.cpp
)

add_executable(visualize
    src/visualize.cpp
    src/simulation.cpp
    src/environment.cpp
    src/simpleagent.cpp
)

target_link_libraries(visualize PRIVATE SFML::Graphics SFML::Window SFML::System)
