//
// Created by reido on 11/25/26.
//

#ifndef STRUKDAT_MAGIC_HPP
#define STRUKDAT_MAGIC_HPP

#include <string>

using std::string;

typedef unsigned int uint;

struct MagicType {
    uint id = 1;
    string name;
    string description;
    uint level = 1;
};

struct MagicSpell {
    uint id = 1;
    uint magicTypeID = 0;
    string name;
    string description;
    uint proficiency = 1;
    uint cost = 0;
    int atk = 0;

    bool isCasterEnemy = false;
    bool isTargetEnemy = false;
};

#endif //STRUKDAT_MAGIC_HPP
