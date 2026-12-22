cmake_minimum_required(VERSION 4.4)
project(Strukdat)

set(CMAKE_CXX_STANDARD 20)

add_executable(Strukdat src/main.cpp
        src/magic/header/magic.hpp
        src/magic/magicMLL.cpp
        src/magic/header/MLL.hpp
        src/caster/header/caster.hpp
        src/caster/header/MLL.hpp
        src/app/combat/combatMenu.cpp
        src/util/header/util.hpp
        src/util/util.cpp
        src/caster/casterMLL.cpp
        src/app/combat/combat.cpp
        src/app/combat/header/combat.hpp
        src/app/combat/queue/queue.cpp
        src/app/combat/queue/queue.hpp
        src/app/caster/casterMenu.cpp
        src/app/caster/header/casterMenu.hpp
        src/caster/priorityQueue.cpp
        src/caster/header/priorityQueue.hpp
        src/util/input.cpp
        src/util/header/input.hpp)
