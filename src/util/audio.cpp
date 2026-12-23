#include "header/audio.hpp"

#define MINIAUDIO_IMPLEMENTATION
#include "../../libs/miniaudio/miniaudio.h"

#include <chrono>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <thread>
#if !defined(_WIN32) && !defined(__linux__)
#include <filesystem>
#include <string>
#endif

#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

using std::atexit;
using std::cin;
using std::cout;
using std::endl;
using std::strcmp;
#if !defined(_WIN32) && !defined(__linux__)
using std::string;
using std::filesystem::absolute;
using std::filesystem::exists;

#ifndef ASSET_ROOT
#define ASSET_ROOT ""
#endif
#endif

static ma_engine engine;
static ma_sound music;
static ma_decoder musicDecoder; // sumber data buat music
static bool isEngineReady = false;
static const char *currentPath = nullptr; // nullptr = gak ada lagu yang lagi di-load

#ifdef _WIN32
// Resource udah ke-load bareng .exe, jadi tinggal tunjuk memorinya, gak ada yang perlu di-free
static bool openDecoder(const char *name, ma_decoder &decoder) {
    const HRSRC resource = FindResourceA(nullptr, name, MAKEINTRESOURCEA(10)); // 10 = RCDATA
    if (resource == nullptr) {
        return false;
    }
    const HGLOBAL handle = LoadResource(nullptr, resource);
    if (handle == nullptr) {
        return false;
    }
    return ma_decoder_init_memory(LockResource(handle), SizeofResource(nullptr, resource), nullptr, &decoder) ==
           MA_SUCCESS;
}

static void reportBadTrack(const char *name) {
    cout << "[audio] Failed to read embedded track in .exe: " << name << endl;
}
#elif defined(__linux__)
// .incbin nyalin isi file mentah-mentah ke binary pas compile, ASSET_ROOT cuma dipake di sini
#define EMBED(name, file)                                  \
    asm(".pushsection .rodata\n"                           \
        ".global " #name "_start\n"                         \
        #name "_start:\n"                                  \
        ".incbin \"" ASSET_ROOT "assets/" file "\"\n"       \
        ".global " #name "_end\n"                           \
        #name "_end:\n"                                    \
        ".popsection\n");                                  \
    extern "C" const unsigned char name##_start[], name##_end[];

EMBED(menu, "soundtrack/menu.mp3")
EMBED(creation, "soundtrack/creation.mp3")
EMBED(battle, "soundtrack/battle.mp3")
EMBED(win, "soundtrack/win.mp3")
EMBED(lose, "soundtrack/lose.mp3")
EMBED(draw, "soundtrack/draw.mp3")
EMBED(heal, "sfx/heal.mp3")
EMBED(light, "sfx/light.mp3")
EMBED(medium, "sfx/medium.mp3")
EMBED(heavy, "sfx/heavy.mp3")

namespace {
    struct EmbeddedTrack {
        const char *name;
        const unsigned char *start;
        const unsigned char *end;
    };
}

static const EmbeddedTrack TRACKS[] = {
    {MENU_MUSIC, menu_start, menu_end},
    {CREATION_MUSIC, creation_start, creation_end},
    {BATTLE_MUSIC, battle_start, battle_end},
    {WIN_MUSIC, win_start, win_end},
    {LOSE_MUSIC, lose_start, lose_end},
    {DRAW_MUSIC, draw_start, draw_end},
    {HEAL_SFX, heal_start, heal_end},
    {LIGHT_SFX, light_start, light_end},
    {MEDIUM_SFX, medium_start, medium_end},
    {HEAVY_SFX, heavy_start, heavy_end},
};

static bool openDecoder(const char *name, ma_decoder &decoder) {
    for (const EmbeddedTrack &track : TRACKS) {
        if (strcmp(track.name, name) == 0) {
            return ma_decoder_init_memory(track.start, track.end - track.start, nullptr, &decoder) == MA_SUCCESS;
        }
    }
    return false;
}

static void reportBadTrack(const char *name) {
    cout << "[audio] Failed to read embedded track in binary: " << name << endl;
}
#else
// Utamain assets di folder project (diisi CMake), jadi gak tergantung program dijalanin dari mana
static string resolvePath(const char *path) {
    const string fromProject = string(ASSET_ROOT) + path;
    return exists(fromProject) ? fromProject : string(path);
}

static bool openDecoder(const char *path, ma_decoder &decoder) {
    return ma_decoder_init_file(resolvePath(path).c_str(), nullptr, &decoder) == MA_SUCCESS;
}

static void reportBadTrack(const char *path) {
    const string fullPath = resolvePath(path);
    cout << "[audio] " << (exists(fullPath) ? "Invalid audio file: " : "Missing file: ")
         << absolute(fullPath).string() << endl;
}
#endif

// Cek sekali di awal, biar ketauan kenapa gak bunyi
static bool reportAudioProblems() {
    if (!isEngineReady) {
        cout << "[audio] Failed to open audio device." << endl;
        return true;
    }

    bool hasProblem = false;
    if (ma_engine_get_device(&engine)->pContext->backend == ma_backend_null) {
        cout << "[audio] No audio device found; output routed to null backend." << endl;
        hasProblem = true;
    }

    for (const char *path : {MENU_MUSIC, CREATION_MUSIC, BATTLE_MUSIC, WIN_MUSIC, LOSE_MUSIC, DRAW_MUSIC,
                             HEAL_SFX, LIGHT_SFX, MEDIUM_SFX, HEAVY_SFX}) {
        ma_decoder decoder;
        if (openDecoder(path, decoder)) {
            ma_decoder_uninit(&decoder);
        } else {
            reportBadTrack(path);
            hasProblem = true;
        }
    }
    return hasProblem;
}

static void stopMusic() {
    if (currentPath != nullptr) {
        ma_sound_uninit(&music);
        ma_decoder_uninit(&musicDecoder);
        currentPath = nullptr;
    }
}

static void shutdownAudio() {
    if (isEngineReady) {
        stopMusic();
        ma_engine_uninit(&engine);
        isEngineReady = false;
    }
}

void initAudio() {
    isEngineReady = ma_engine_init(nullptr, &engine) == MA_SUCCESS;
    // atexit biar kebersihin juga pas keluar lewat exit(0) di input
    atexit(shutdownAudio);

    if (reportAudioProblems()) {
        cout << "\nPress [Enter] to Continue..." << endl;
        cin.get();
    }
}

void playMusic(const char *path) {
    // Lagu yang sama jangan diulang dari awal
    if (!isEngineReady || (currentPath != nullptr && strcmp(currentPath, path) == 0)) {
        return;
    }
    stopMusic();

    if (!openDecoder(path, musicDecoder)) {
        return;
    }
    if (ma_sound_init_from_data_source(&engine, &musicDecoder, 0, nullptr, &music) != MA_SUCCESS) {
        ma_decoder_uninit(&musicDecoder);
        return;
    }
    ma_sound_set_looping(&music, MA_TRUE);
    ma_sound_start(&music);
    currentPath = path;
}

bool playSfx(const char *path) {
    if (!isEngineReady) {
        return false;
    }
    // Sumber datanya sendiri, jadi musik tetep jalan di belakang
    ma_decoder decoder;
    if (!openDecoder(path, decoder)) {
        return false;
    }
    ma_sound sfx;
    if (ma_sound_init_from_data_source(&engine, &decoder, 0, nullptr, &sfx) != MA_SUCCESS) {
        ma_decoder_uninit(&decoder);
        return false;
    }
    float seconds = 0;
    const bool isPlayed = ma_sound_get_length_in_seconds(&sfx, &seconds) == MA_SUCCESS && seconds > 0 &&
                          ma_sound_start(&sfx) == MA_SUCCESS;
    if (isPlayed) {
        std::this_thread::sleep_for(std::chrono::duration<float>(seconds));
    }
    ma_sound_uninit(&sfx);
    ma_decoder_uninit(&decoder);
    return isPlayed;
}