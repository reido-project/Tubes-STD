cmake_minimum_required(VERSION 4.4)
project(Strukdat)

set(CMAKE_CXX_STANDARD 20)

add_executable(Strukdat main.cpp
        magic/header/magic.hpp
        magic/magic.cpp
        magic/header/MLL.hpp
        magic/header/magic.hpp
        caster/header/caster.hpp)
