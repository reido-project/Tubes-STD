#ifndef STRUKDAT_AUDIO_HPP
#define STRUKDAT_AUDIO_HPP

// Di Windows & Linux lagunya ditanam di executable, selain itu dibaca dari file
#if defined(_WIN32) || defined(__linux__)
constexpr const char *MENU_MUSIC = "MENU_MP3";
constexpr const char *CREATION_MUSIC = "CREATION_MP3";
constexpr const char *BATTLE_MUSIC = "BATTLE_MP3";
constexpr const char *WIN_MUSIC = "WIN_MP3";
constexpr const char *LOSE_MUSIC = "LOSE_MP3";
constexpr const char *DRAW_MUSIC = "DRAW_MP3";
constexpr const char *HEAL_SFX = "HEAL_SFX";
constexpr const char *LIGHT_SFX = "LIGHT_SFX";
constexpr const char *MEDIUM_SFX = "MEDIUM_SFX";
constexpr const char *HEAVY_SFX = "HEAVY_SFX";
#else
constexpr const char *MENU_MUSIC = "assets/soundtrack/menu.mp3";
constexpr const char *CREATION_MUSIC = "assets/soundtrack/creation.mp3";
constexpr const char *BATTLE_MUSIC = "assets/soundtrack/battle.mp3";
constexpr const char *WIN_MUSIC = "assets/soundtrack/win.mp3";
constexpr const char *LOSE_MUSIC = "assets/soundtrack/lose.mp3";
constexpr const char *DRAW_MUSIC = "assets/soundtrack/draw.mp3";
constexpr const char *HEAL_SFX = "assets/sfx/heal.mp3";
constexpr const char *LIGHT_SFX = "assets/sfx/light.mp3";
constexpr const char *MEDIUM_SFX = "assets/sfx/medium.mp3";
constexpr const char *HEAVY_SFX = "assets/sfx/heavy.mp3";
#endif

// Kalau gak ada audio device atau file-nya rusak, game tetep jalan tanpa suara
void initAudio();
void playMusic(const char *path);
// Nunggu sampe sfx-nya selesai. false = gak bisa diputer
bool playSfx(const char *path);

#endif //STRUKDAT_AUDIO_HPP
