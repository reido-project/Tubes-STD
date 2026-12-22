#ifndef STRUKDAT_AUDIO_HPP
#define STRUKDAT_AUDIO_HPP

constexpr const char *MENU_MUSIC = "assets/menu.mp3";
constexpr const char *BATTLE_MUSIC = "assets/battle.mp3";
constexpr const char *CREATION_MUSIC = "assets/creation.mp3";
constexpr const char *WIN_MUSIC = "assets/win.mp3";
constexpr const char *LOSE_MUSIC = "assets/lose.mp3";
constexpr const char *DRAW_MUSIC = "assets/draw.mp3";

// Kalau gak ada audio device atau file-nya rusak, game tetep jalan tanpa suara
void initAudio();
void playMusic(const char *path);

#endif //STRUKDAT_AUDIO_HPP
