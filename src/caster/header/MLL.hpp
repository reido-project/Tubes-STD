#ifndef STRUKDAT_MLL_HPP
#define STRUKDAT_MLL_HPP

#include <iostream>
#include "caster.hpp"
#include "../../magic/header/magic.hpp"

using namespace std;

typedef Caster &CasterInfo;
typedef MagicSpell &spellInfo;

typedef struct ElmCaster *casterAdr;
typedef struct ElmMagicSpell *spellAdr;

struct ElmCaster {
    CasterInfo info;
    casterAdr next;
    spellAdr spells;
};

struct ElmMagicSpell {
    spellInfo info;
    spellAdr next;
};

struct CasterList {
    casterAdr first;
};

typedef struct ElmCaster *casterAdr;

casterAdr createCaster(const string &name, bool side, uint hp, uint def, uint magicEnergy);
void insertCaster(CasterList &L, casterAdr caster);
casterAdr findCaster(const CasterList &L, uint id);
void printCaster(casterAdr caster);
void printCaster(const CasterList &L, uint casterID);
void printAllCasters(const CasterList &L);

spellAdr createMagicSpell(uint magicTypeID, const string &name, uint target, const string &desc, uint proficiency, uint cost, uint dmg);
void insertMagicSpell(const CasterList &L, spellAdr spell);
spellAdr findMagicSpell(const CasterList &L, uint magicTypeID, uint magicSpellID);
void printMagicSpell(casterAdr magicType, spellAdr magicSpell);
void printMagicSpell(const CasterList &L, spellAdr magicSpell);
void printAllMagicSpells(const CasterList &L);

void printSet(casterAdr magicType);
void printAll(const CasterList &L);

#endif //STRUKDAT_MLL_HPP
