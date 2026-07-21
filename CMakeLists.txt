cmake_minimum_required(VERSION 3.15)
project(gbcpp VERSION 1.0 LANGUAGES CXX)

# target modern c++20
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# generates compile_commands.json for doom emacs lsp
# set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# define executable and target paths relative to this CMakeLists.txt
add_executable(gbcpp
  src/main.cpp
  src/cpu.cpp
)

# tell compiler where to look for .hpp files
target_include_directories(gbcpp PRIVATE include)
