#ifndef STRUKDAT_CASTER_HPP
#define STRUKDAT_CASTER_HPP

#include <string>

using namespace std;

typedef unsigned int uint; // Biar gabisa negatif nilainya.

constexpr uint MAX_CASTER_MAGIC_TYPES = 3;
constexpr uint MAX_CASTER_SPELLS = 11;

struct Caster {
    uint id = 1;
    string name;
    bool side = false; // false (0) = player, true (1) = enemy
    uint hp = 0;
    uint def = 0;
    bool isGuarding = false; // true dari skip turn sampai gilirannya mulai lagi
    uint magicEnergy = 0;
    uint magicProficiency = 0;
    uint magicTypeIDs[MAX_CASTER_MAGIC_TYPES] = {};
    uint magicTypeCount = 0;
};

#endif //STRUKDAT_CASTER_HPP
