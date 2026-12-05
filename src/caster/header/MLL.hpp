#ifndef STRUKDAT_MLL_HPP
#define STRUKDAT_MLL_HPP

#include <iostream>
#include "caster.hpp"
#include "../../magic/header/magic.hpp"

using namespace std;

typedef Caster &CasterInfo;
typedef MagicSpell &spellInfo;

typedef struct ElmCaster *typeAdr;
typedef struct ElmMagicSpell *spellAdr;

struct ElmCaster {
    CasterInfo info;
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

typeAdr createCaster(const string &name, uint side, uint hp, uint def, uint magicEnergy);
void insertCaster(List &L, typeAdr caster);
typeAdr findCaster(const List &L, uint id);
void printCaster(typeAdr caster);
void printCaster(const List &L, uint casterID);
void printAllCasters(const List &L);

spellAdr createMagicSpell(uint magicTypeID, const string &name, uint target, const string &desc, uint proficiency, uint cost, uint dmg);
void insertMagicSpell(const List &L, spellAdr spell);
spellAdr findMagicSpell(const List &L, uint magicTypeID, uint magicSpellID);
void printMagicSpell(typeAdr magicType, spellAdr magicSpell);
void printMagicSpell(const List &L, spellAdr magicSpell);
void printAllMagicSpells(const List &L);

void printSet(typeAdr magicType);
void printAll(const List &L);

#endif //STRUKDAT_MLL_HPP
