cmake_minimum_required(VERSION 3.16)
project(plaque LANGUAGES C CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

find_package(raylib REQUIRED)

add_executable(plaque src/main.cpp
        src/Settings.h
        src/Country.h
        src/Simulation.h
        src/Simulation.cpp
        src/Sensitivity.cpp
        src/Sensitivity.h
        src/CountryLoader.cpp
        src/CountryLoader.h
        src/Country.cpp
        src/Plane.cpp
        src/Plane.h)
target_link_libraries(plaque PRIVATE raylib)
target_compile_options(plaque PRIVATE -Wall -Wextra)

# Copy assets/ next to the program on every build
add_custom_target(copy_assets
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/assets
        ${CMAKE_BINARY_DIR}/assets
)
add_dependencies(plaque copy_assets)