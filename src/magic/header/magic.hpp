//
// Created by reido on 11/25/26.
//

#ifndef STRUKDAT_MAGIC_HPP
#define STRUKDAT_MAGIC_HPP

#include <string>

using namespace std;

typedef unsigned int uint;

struct MagicType {
    uint id = 1;
    string name;
    string description;
    uint level = 1;
};

struct MagicSpell {
    uint id = 1;
    uint magicTypeID;
    string name;
    bool isCasterEnemy;
    bool isTargetEnemy;
    string description;
    uint proficiency = 1;
    uint cost;
    uint atk;
};

#endif //STRUKDAT_MAGIC_HPP
