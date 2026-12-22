#ifndef STRUKDAT_CASTER_HPP
#define STRUKDAT_CASTER_HPP

#include <string>

using std::string;

typedef unsigned int uint; // unsigned, soalnya stat gak ada yang minus

constexpr uint MAX_CASTER_MAGIC_TYPES = 3;
constexpr uint MAX_CASTER_SPELLS = 11;
constexpr uint MAX_MAGIC_PROFICIENCY = 3;

struct Caster {
    uint id = 1;
    string name;
    uint hp = 0;
    uint def = 0;
    bool isGuarding = false; // nyala abis skip, mati pas giliran dia lagi
    uint magicEnergy = 0;
    uint magicProficiency = 0;
    uint magicTypeIDs[MAX_CASTER_MAGIC_TYPES] = {};
    uint magicTypeCount = 0;
};

#endif //STRUKDAT_CASTER_HPP
