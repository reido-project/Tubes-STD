#ifndef STRUKDAT_CASTER_MLL_HPP
#define STRUKDAT_CASTER_MLL_HPP

#include <iostream>
#include "caster.hpp"
#include "../../magic/header/magic.hpp"

using std::cout;
using std::endl;

typedef Caster CasterInfo;
typedef MagicSpell CasterSpellInfo;

typedef struct ElmCaster *casterAdr;
typedef struct ElmMagicSpellCaster *casterSpellAdr;

struct ElmCaster {
    CasterInfo info;
    casterAdr next;
    casterSpellAdr spells;
};

struct ElmMagicSpellCaster {
    CasterSpellInfo info;
    casterSpellAdr next;
};

struct CasterList {
    casterAdr first;
};

// List caster (parent)
void createCasterList(CasterList &L);
casterAdr createCaster(const string &name, uint hp, uint def, uint magicEnergy, uint magicProficiency);
void deallocateCaster(casterAdr &caster);
void insertCaster(CasterList &L, casterAdr caster);
casterAdr findCaster(const CasterList &L, uint id);
void deleteCaster(CasterList &L, uint id);
void printCaster(casterAdr caster, uint playerID = 0, uint enemyID = 0);
void printAllCasters(const CasterList &L, uint playerID = 0, uint enemyID = 0);

// Magic type punya caster, maksimal 3
bool hasCasterMagicType(casterAdr caster, uint magicTypeID);
bool addCasterMagicType(casterAdr caster, uint magicTypeID);
bool removeCasterMagicType(casterAdr caster, uint magicTypeID);

// Spell punya caster (child)
casterSpellAdr createCasterSpell(const MagicSpell& spell);
void deallocateCasterSpell(casterSpellAdr &spell);
bool insertCasterSpell(casterAdr caster, casterSpellAdr spell);
bool deleteCasterSpell(casterAdr caster, uint magicTypeID, uint spellID);
void deleteCasterSpellsByType(casterAdr caster, uint magicTypeID);
casterSpellAdr findCasterSpell(casterAdr caster, uint magicTypeID, uint spellID);
// Spell generic (Iasis) ada di tiap magic type dengan ID beda, jadi dicocokin lewat nama
casterSpellAdr findCasterSpellByName(casterAdr caster, const string &name);
casterSpellAdr findMagicSpell(const CasterList &L, uint casterID, uint selection);
uint countCasterSpells(casterAdr caster);
void printCasterSpell(casterSpellAdr casterSpell);
void printCasterSet(casterAdr caster);
void printMagicSpellFromCaster(casterAdr caster, uint energy, uint proficiency, const uint *cooldowns, bool showDetails);

#endif //STRUKDAT_CASTER_MLL_HPP