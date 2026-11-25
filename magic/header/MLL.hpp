//
// Created by reido on 11/25/26.
//

#ifndef STRUKDAT_MLL_HPP
#define STRUKDAT_MLL_HPP

#include <iostream>
#include "magic.hpp"

using std::cout;
using std::endl;

typedef MagicType &typeInfo;
typedef MagicSpell &spellInfo;

typedef struct ElmMagicType *typeAdr;
typedef struct ElmMagicSpell *spellAdr;

struct ElmMagicType {
    typeInfo info;
    typeAdr next;
    spellAdr spells;
};

struct ElmMagicSpell {
    spellInfo info;
    spellAdr next;
};

struct List {
    typeAdr first;
};

typeAdr createMagicType(string name, string desc, uint level);
void insertMagicType(List &L, typeAdr type);
typeAdr findMagicType(List &L, uint id);

spellAdr createMagicSpell(uint magicTypeID, string name, string target, string desc, uint proficiency, uint cost, uint dmg);
void insertMagicSpell(List &L, spellAdr spell);
spellAdr findMagicSpell(List &L, uint id);

void printAll(List &L);

#endif //STRUKDAT_MLL_HPP
