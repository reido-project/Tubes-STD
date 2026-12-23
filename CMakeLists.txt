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
target_include_directories(Strukdat SYSTEM PRIVATE third_party/miniaudio)

find_package(Threads REQUIRED)
target_link_libraries(Strukdat PRIVATE Threads::Threads ${CMAKE_DL_LIBS})
if (UNIX AND NOT APPLE)
    target_link_libraries(Strukdat PRIVATE m)
endif ()

if (WIN32)
    # Semua MP3 ditanam ke .exe lewat assets.rc
    enable_language(RC)
    target_sources(Strukdat PRIVATE assets.rc)
    file(GLOB_RECURSE MUSIC_FILES ${CMAKE_SOURCE_DIR}/assets/*.mp3)
    set_source_files_properties(assets.rc PROPERTIES OBJECT_DEPENDS "${MUSIC_FILES}")

    # Static link biar gak minta DLL tambahan di komputer lain
    if (MSVC)
        set_property(TARGET Strukdat PROPERTY MSVC_RUNTIME_LIBRARY "MultiThreaded$<$<CONFIG:Debug>:Debug>")
    else ()
        target_link_options(Strukdat PRIVATE -static)
    endif ()
elseif (CMAKE_SYSTEM_NAME STREQUAL "Linux")
    # MP3 ditanam lewat .incbin di audio.cpp, compile ulang kalau lagunya ganti
    file(GLOB_RECURSE MUSIC_FILES ${CMAKE_SOURCE_DIR}/assets/*.mp3)
    set_source_files_properties(src/util/audio.cpp PROPERTIES
            COMPILE_DEFINITIONS ASSET_ROOT="${CMAKE_SOURCE_DIR}/"
            OBJECT_DEPENDS "${MUSIC_FILES}")

    # libstdc++ ikut dibawa. glibc & ALSA/PulseAudio tetep pake punya sistem
    target_link_options(Strukdat PRIVATE -static-libstdc++ -static-libgcc)
else ()
    target_compile_definitions(Strukdat PRIVATE ASSET_ROOT="${CMAKE_SOURCE_DIR}/")

    # Copy assets ke sebelah executable tiap build
    add_custom_target(copy_assets ALL
            COMMAND ${CMAKE_COMMAND} -E copy_directory
            ${CMAKE_SOURCE_DIR}/assets $<TARGET_FILE_DIR:Strukdat>/assets)
endif ()
