//
// Created by reido on 12/5/26.
//

#ifndef STRUKDAT_COMBAT_HPP
#define STRUKDAT_COMBAT_HPP

#include "../../../caster/header/caster.hpp"
#include "../../../caster/header/MLL.hpp"
#include "../queue/queue.hpp"

#include <string>

using std::string;

class Combat {
private:
    // Angka balancing
    const double DR_DIVISOR = 1500.0;
    const double DR_CAP = 0.5;
    const double LOW_HP = 0.4; // cuma buat warna HP bar
    // Regen per turn = max energy * (BASE + proficiency) persen
    const uint REGEN_BASE_PERCENT = 3;
    const uint STALEMATE_REGEN = 150000;
    const double GUARD_DR = 0.15;

    // Kepribadian bot
    const double BOT_THRIFT = 0.4;  // seberapa pelit energy
    const double BOT_SAVING = 0.5;  // seberapa pengen nabung pas energy tipis
    const double BOT_GUARD = 0.5;   // seberapa pengen guard pas terancam
    const double BOT_CAUTION = 0.8; // seberapa pengen heal

    // Data
    const CasterList &casterList;
    Queue Q;

    Caster player;
    Caster enemy;

    // Sisa cooldown per urutan spell. Dipisah per sisi, mirror match gak boleh berbagi
    uint playerCooldowns[MAX_CASTER_SPELLS] = {};
    uint enemyCooldowns[MAX_CASTER_SPELLS] = {};

    int spellQueueSize = 0;
    MagicSpell spellQueue[2];

    bool isPlayerTurn = true;
    int skipStreak = 0;
    bool showDetails = false; // deskripsi spell, default disembunyiin biar gak padat

    bool selectSpell(bool isFinalCounter = false);
    bool autoSelectSpell();
    void restoreEnergy(Caster &caster, uint amount) const;
    uint regenOf(const Caster &caster) const;
    void tickCooldowns(bool isPlayer);
    void skipTurn(Caster &caster);
    void printStatus(const Caster &caster, bool isEnemy) const;
    string tag(const Caster &caster) const;
    bool resolveAttacks(bool isCounter);
    int calculateDamage(const MagicSpell &spell, const Caster &target) const;

public:
    explicit Combat(const CasterList &casterList);
    void run(uint playerID, uint enemyID);
};

#endif //STRUKDAT_COMBAT_HPP
