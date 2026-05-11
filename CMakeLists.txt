cmake_minimum_required(VERSION 3.16)
project(ReactionDiffusion LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(PkgConfig REQUIRED)
pkg_check_modules(SFML REQUIRED sfml-graphics sfml-window sfml-system)

add_executable(reaction_diffusion main.cpp)
target_link_libraries(reaction_diffusion sfml-graphics sfml-window sfml-system)

target_compile_options(reaction_diffusion PRIVATE -Wall -Wextra)