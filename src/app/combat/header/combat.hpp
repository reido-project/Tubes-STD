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
    const double HEAL_THRESHOLD = 0.4;
    const uint ENERGY_REGEN = 15000;
    const uint STALEMATE_REGEN = 150000;
    const double GUARD_DR = 0.15;

    // Data
    const CasterList &casterList;
    Queue Q;

    Caster player;
    Caster enemy;

    int spellQueueSize = 0;
    MagicSpell spellQueue[2];

    bool isPlayerTurn = true;
    int skipStreak = 0;
    bool showDetails = false; // deskripsi spell, default disembunyiin biar gak padat

    bool selectSpell(bool isFinalCounter = false);
    bool autoSelectSpell();
    void restoreEnergy(Caster &caster, uint amount) const;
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
