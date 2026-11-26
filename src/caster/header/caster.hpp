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
    uint side; // 0 artinya player, 1 artinya enemy

    uint hp;
    uint def;
    uint magicEnergy;
    uint magicTypeIDs[3];
};

#endif //STRUKDAT_CASTER_HPP
