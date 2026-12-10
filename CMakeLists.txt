cmake_minimum_required(VERSION 3.20)
project(expenses LANGUAGES CXX)

# Language rules: C++23, strictly
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Library: all the real code, so tests can reuse it later
add_library(expenses_lib
  src/expense.cpp
  src/commands.cpp
  src/storage.cpp)
target_include_directories(expenses_lib PUBLIC src)
target_compile_options(expenses_lib PUBLIC -Wall -Wextra -Wpedantic -Werror)

# The program: only main.cpp, linked to the library
add_executable(expenses src/main.cpp)
target_link_libraries(expenses PRIVATE expenses_lib)