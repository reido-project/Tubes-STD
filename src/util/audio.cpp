#include "header/audio.hpp"

#define MINIAUDIO_IMPLEMENTATION
#include "../../libs/miniaudio/miniaudio.h"

#include <cstdlib>
#include <cstring>
#include <iostream>
#ifndef _WIN32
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
#ifndef _WIN32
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
    cout << "[audio] Lagu di dalam .exe gak bisa dibaca: " << name << endl;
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
    cout << "[audio] " << (exists(fullPath) ? "Bukan audio yang valid: " : "File gak ada: ")
         << absolute(fullPath).string() << endl;
}
#endif

// Cek sekali di awal, biar ketauan kenapa gak bunyi
static bool reportAudioProblems() {
    if (!isEngineReady) {
        cout << "[audio] Gagal buka audio device." << endl;
        return true;
    }

    bool hasProblem = false;
    if (ma_engine_get_device(&engine)->pContext->backend == ma_backend_null) {
        cout << "[audio] Gak nemu audio device, suara dibuang ke backend kosong." << endl;
        hasProblem = true;
    }

    for (const char *path : {MENU_MUSIC, CREATION_MUSIC, BATTLE_MUSIC, WIN_MUSIC, LOSE_MUSIC, DRAW_MUSIC}) {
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
