#include "header/audio.hpp"

#define MINIAUDIO_IMPLEMENTATION
#include "miniaudio.h"

#include <cstdlib>
#include <cstring>

using std::atexit;
using std::strcmp;

static ma_engine engine;
static ma_sound music;
static bool isEngineReady = false;
static const char *currentPath = nullptr; // nullptr = gak ada lagu yang lagi di-load

static void stopMusic() {
    if (currentPath != nullptr) {
        ma_sound_uninit(&music);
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
}

void playMusic(const char *path) {
    // Lagu yang sama jangan diulang dari awal
    if (!isEngineReady || (currentPath != nullptr && strcmp(currentPath, path) == 0)) {
        return;
    }
    stopMusic();

    if (ma_sound_init_from_file(&engine, path, MA_SOUND_FLAG_STREAM, nullptr, nullptr, &music) != MA_SUCCESS) {
        return;
    }
    ma_sound_set_looping(&music, MA_TRUE);
    ma_sound_start(&music);
    currentPath = path;
}
