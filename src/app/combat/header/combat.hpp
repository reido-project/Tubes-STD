//
// Created by reido on 12/5/26.
//

#ifndef STRUKDAT_COMBAT_HPP
#define STRUKDAT_COMBAT_HPP

#include "../../../caster/header/caster.hpp"
#include "../../../caster/header/MLL.hpp"
#include "../queue/queue.hpp"

using std::min;
using std::to_string;

class Combat {
private:
    // Settingan combat
    const double DR_DIVISOR = 1500.0;
    const double DR_CAP = 0.5;

    // Data
    const CasterList &casterList;
    Queue Q;

    Caster player;
    Caster enemy;

    int spellQueueSize = 0;
    MagicSpell spellQueue[2];

    bool isPlayerTurn;

    bool selectSpell();
    bool autoSelectSpell();
    bool resolveAttacks();
    static string resolveMessage(const string &caster, const string &target, const string &spell, int damage);

public:
    explicit Combat(const CasterList &casterList, uint playerID, uint enemyID);
    ~Combat() = default;
};


#endif //STRUKDAT_COMBAT_HPP
