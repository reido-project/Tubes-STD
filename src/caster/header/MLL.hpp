#ifndef STRUKDAT_CASTER_MLL_HPP
#define STRUKDAT_CASTER_MLL_HPP

#include <iostream>
#include "caster.hpp"
#include "../../magic/header/magic.hpp"

using namespace std;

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

// Priority Queue untuk MagicSpell
typedef struct ElmPriorityQueue *pqAdr;

struct ElmPriorityQueue {
    MagicSpell info;
    int priority;
    pqAdr next;
};

struct PriorityQueue {
    pqAdr first;
};

// Primitif List & Parent (Caster)
void createCasterList(CasterList &L);
casterAdr createCaster(const string &name, bool side, uint hp, uint def, uint magicEnergy, uint magicProficiency);
void deallocateCaster(casterAdr &caster);
void insertCaster(CasterList &L, casterAdr caster);
casterAdr findCaster(const CasterList &L, uint id);
void deleteCaster(CasterList &L, uint id);
void printCaster(casterAdr caster);
void printCasterById(const CasterList &L, uint casterID);
void printAllCasters(const CasterList &L);

// Primitif Magic Type pada Caster (Maksimal 3)
bool hasCasterMagicType(casterAdr caster, uint magicTypeID);
bool addCasterMagicType(casterAdr caster, uint magicTypeID);
bool removeCasterMagicType(casterAdr caster, uint magicTypeID);

// Primitif Child (MagicSpellCaster)
casterSpellAdr createCasterSpell(const MagicSpell &spell);
void deallocateCasterSpell(casterSpellAdr &spell);
bool insertCasterSpell(casterAdr caster, casterSpellAdr spell);
bool deleteCasterSpell(casterAdr caster, uint magicTypeID, uint spellID);
void deleteCasterSpellsByType(casterAdr caster, uint magicTypeID);
casterSpellAdr findCasterSpell(casterAdr caster, uint magicTypeID, uint spellID);
uint countCasterSpells(casterAdr caster);
void printCasterSpell(casterSpellAdr casterSpell);
void printCasterSet(casterAdr caster);
void printAllCasterSets(const CasterList &L);

// Primitif Priority Queue & Filter Spell
void createPriorityQueue(PriorityQueue &Q);
bool isPriorityQueueEmpty(const PriorityQueue &Q);
pqAdr createElmPriorityQueue(const MagicSpell &spell, int priority);
void deallocateElmPriorityQueue(pqAdr &node);
void enqueue(PriorityQueue &Q, const MagicSpell &spell, int priority);
bool dequeue(PriorityQueue &Q, MagicSpell &spell);
void printPriorityQueue(const PriorityQueue &Q);
PriorityQueue getSpellQueue(casterAdr caster);

#endif //STRUKDAT_CASTER_MLL_HPP
