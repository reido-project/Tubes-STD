//
// Created by reido on 11/25/26.
//

#ifndef STRUKDAT_MLL_HPP
#define STRUKDAT_MLL_HPP

#include <iostream>
#include "magic.hpp"

using std::cout;
using std::endl;

typedef MagicType typeInfo;
typedef MagicSpell spellInfo;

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

typeAdr createMagicType(uint id, const string &name, const string &desc, uint level);
void insertMagicType(List &L, typeAdr type);
typeAdr findMagicType(const List &L, uint id);
void printMagicType(typeAdr magicType);
void printMagicType(const List &L, uint magicTypeID);
void printAllMagicTypes(const List &L);

spellAdr createMagicSpell(uint id, uint magicTypeID, const string &name, const string &desc, uint proficiency,
                          uint cost, int dmg);
void insertMagicSpell(const List &L, spellAdr spell);
spellAdr findMagicSpell(const List &L, uint magicTypeID, uint magicSpellID);
void printMagicSpell(typeAdr magicType, spellAdr magicSpell);
void printMagicSpell(const List &L, spellAdr magicSpell);
void printAllMagicSpells(const List &L);

void printSet(typeAdr magicType);
void printAll(const List &L);

#endif //STRUKDAT_MLL_HPP
