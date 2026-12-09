cmake_minimum_required(VERSION 3.20)
project(expenses LANGUAGES CXX)

# Language rules: C++23, strictly
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# The program, built from one file for now
add_executable(expenses src/main.cpp)

# Extra warnings; -Werror turns any warning into a build error
target_compile_options(expenses PRIVATE -Wall -Wextra -Wpedantic -Werror)