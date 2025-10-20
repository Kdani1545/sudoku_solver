cmake_minimum_required(VERSION 3.31)
project(hf01_sudoku_solver)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Werror -Wextra -pedantic")

add_executable(hf01_skeleton
        main.cpp
        Sudoku.hpp
        Board.hpp)