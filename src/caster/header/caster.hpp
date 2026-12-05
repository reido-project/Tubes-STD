//
// Created by reido on 11/25/26.
//

#ifndef STRUKDAT_CASTER_HPP
#define STRUKDAT_CASTER_HPP

#include <string>

using namespace std;

typedef unsigned int uint; // Biar gabisa negatif nilainya.

struct Caster {
    uint id = 1;
    string name;
    bool side; // 0 artinya player, 1 artinya enemy
    uint hp;
    uint def;
    uint magicEnergy;
    uint magicProficiency = 0;
    uint magicTypeIDs[3] = {};
    uint magicSpellTypeIDs[11] = {};
    uint magicSpellIDs[11] = {};
};

#endif //STRUKDAT_CASTER_HPP

