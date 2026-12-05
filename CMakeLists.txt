cmake_minimum_required(VERSION 4.4)
project(Strukdat)

set(CMAKE_CXX_STANDARD 20)

add_executable(Strukdat src/main.cpp
        src/magic/header/magic.hpp
        src/magic/magicMLL.cpp
        src/magic/header/MLL.hpp
        src/caster/header/caster.hpp
        src/caster/casterMLL.cpp
        src/caster/header/MLL.hpp
        src/app/caster/header/casterMenu.hpp
        src/app/caster/casterMenu.cpp)
