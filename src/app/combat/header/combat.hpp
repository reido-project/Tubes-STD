//
// Created by reido on 12/5/26.
//

#ifndef STRUKDAT_COMBAT_HPP
#define STRUKDAT_COMBAT_HPP

#include "../../../caster/header/caster.hpp"
#include "../../../caster/header/MLL.hpp"
#include "../queue/queue.hpp"

#include <algorithm>
#include <string>

using std::min;
using std::to_string;

class Combat {
private:
    // Settingan combat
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

    bool isPlayerTurn;
    int skipStreak = 0;

    bool selectSpell(bool isFinalCounter = false);
    bool autoSelectSpell();
    void restoreEnergy(Caster &caster, uint amount) const;
    void skipTurn(Caster &caster);
    bool resolveAttacks(bool isCounter);
    int calculateDamage(const MagicSpell &spell, const Caster &target) const;
    static string resolveMessage(const string &caster, const string &target, const string &spell, int damage);

public:
    explicit Combat(const CasterList &casterList, uint playerID, uint enemyID);
    Combat(const Combat &) = delete;
    ~Combat();
};

#endif //STRUKDAT_COMBAT_HPP
