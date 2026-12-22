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
        src/util/audio.cpp
        src/util/header/audio.hpp
        src/util/input.cpp
        src/util/header/input.hpp)

# miniaudio di-vendor, SYSTEM biar warning-nya gak ikut nongol
target_include_directories(Strukdat SYSTEM PRIVATE libs/miniaudio)

find_package(Threads REQUIRED)
target_link_libraries(Strukdat PRIVATE Threads::Threads ${CMAKE_DL_LIBS})
if (UNIX AND NOT APPLE)
    target_link_libraries(Strukdat PRIVATE m)
endif ()

# Copy assets ke sebelah executable tiap build, jadi ganti mp3 gak perlu clean
add_custom_target(copy_assets ALL
        COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/assets $<TARGET_FILE_DIR:Strukdat>/assets)
