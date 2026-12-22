#include "header/MLL.hpp"

void createCasterList(CasterList &L) {
    L.first = nullptr;
}

casterAdr createCaster(const string &name, const bool side, const uint hp, const uint def, const uint magicEnergy, const uint magicProficiency) {
    Caster caster;
    caster.id = 1;
    caster.name = name;
    caster.side = side;
    caster.hp = hp;
    caster.def = def;
    caster.magicEnergy = magicEnergy;
    caster.magicProficiency = magicProficiency;
    caster.magicTypeCount = 0;

    casterAdr node = new ElmCaster;
    node->info = caster;
    node->next = nullptr;
    node->spells = nullptr;
    return node;
}

void deallocateCaster(casterAdr &caster) {
    if (caster != nullptr) {
        delete caster;
        caster = nullptr;
    }
}

void insertCaster(CasterList &L, casterAdr caster) {
    if (caster == nullptr) {
        return;
    }

    uint nextID = 1;
    casterAdr current = L.first;
    while (current != nullptr) {
        if (current->info.id >= nextID) {
            nextID = current->info.id + 1;
        }
        current = current->next;
    }

    caster->info.id = nextID;
    caster->next = nullptr;

    if (L.first == nullptr) {
        L.first = caster;
        return;
    }

    current = L.first;
    while (current->next != nullptr) {
        current = current->next;
    }
    current->next = caster;
}

casterAdr findCaster(const CasterList &L, const uint id) {
    casterAdr current = L.first;
    while (current != nullptr && current->info.id != id) {
        current = current->next;
    }
    return current;
}

void deleteCaster(CasterList &L, const uint id) {
    casterAdr prev = nullptr;
    casterAdr current = L.first;

    while (current != nullptr && current->info.id != id) {
        prev = current;
        current = current->next;
    }

    if (current == nullptr) {
        return;
    }

    // 1. Lepas ikatan seluruh child spell lalu deallocate
    casterSpellAdr spell = current->spells;
    while (spell != nullptr) {
        casterSpellAdr nextSpell = spell->next;
        spell->next = nullptr;
        deallocateCasterSpell(spell);
        spell = nextSpell;
    }
    current->spells = nullptr;

    // 2. Lepas ikatan node caster dari list
    if (prev == nullptr) {
        L.first = current->next;
    } else {
        prev->next = current->next;
    }
    current->next = nullptr;

    // 3. Deallocate node caster yang sudah dilepas
    deallocateCaster(current);
}

void printCaster(casterAdr caster) {
    if (caster == nullptr) {
        return;
    }

    string sideText = "Player";
    if (caster->info.side) {
        sideText = "Enemy";
    }

    cout << caster->info.id << ". "
         << caster->info.name
         << " | Side: " << sideText
         << " | HP: " << caster->info.hp
         << " | DEF: " << caster->info.def
         << " | Magic Energy: " << caster->info.magicEnergy
         << " | Magic Proficiency: " << caster->info.magicProficiency
         << endl;
}

void printCasterById(const CasterList &L, const uint casterID) {
    printCaster(findCaster(L, casterID));
}

void printAllCasters(const CasterList &L) {
    casterAdr current = L.first;
    if (current == nullptr) {
        cout << "Belum ada caster." << endl;
        return;
    }

    while (current != nullptr) {
        printCaster(current);
        current = current->next;
    }
}

bool hasCasterMagicType(casterAdr caster, const uint magicTypeID) {
    if (caster == nullptr) {
        return false;
    }

    uint i = 0;
    while (i < caster->info.magicTypeCount && caster->info.magicTypeIDs[i] != magicTypeID) {
        i++;
    }
    return i < caster->info.magicTypeCount;
}

bool addCasterMagicType(casterAdr caster, const uint magicTypeID) {
    if (caster == nullptr) {
        return false;
    }
    if (caster->info.magicTypeCount >= MAX_CASTER_MAGIC_TYPES) {
        return false;
    }
    if (hasCasterMagicType(caster, magicTypeID)) {
        return false;
    }

    caster->info.magicTypeIDs[caster->info.magicTypeCount] = magicTypeID;
    caster->info.magicTypeCount++;
    return true;
}

bool removeCasterMagicType(casterAdr caster, const uint magicTypeID) {
    if (caster == nullptr) {
        return false;
    }

    uint i = 0;
    while (i < caster->info.magicTypeCount && caster->info.magicTypeIDs[i] != magicTypeID) {
        i++;
    }

    if (i == caster->info.magicTypeCount) {
        return false;
    }

    while (i + 1 < caster->info.magicTypeCount) {
        caster->info.magicTypeIDs[i] = caster->info.magicTypeIDs[i + 1];
        i++;
    }
    caster->info.magicTypeCount = caster->info.magicTypeCount - 1;
    caster->info.magicTypeIDs[caster->info.magicTypeCount] = 0;

    deleteCasterSpellsByType(caster, magicTypeID);
    return true;
}


// -------------------------------------------------------------------------


casterSpellAdr createCasterSpell(const MagicSpell &spell) {
    casterSpellAdr node = new ElmMagicSpellCaster;
    node->info = spell;
    node->next = nullptr;
    return node;
}

void deallocateCasterSpell(casterSpellAdr &spell) {
    if (spell != nullptr) {
        delete spell;
        spell = nullptr;
    }
}

bool insertCasterSpell(casterAdr caster, casterSpellAdr spell) {
    if (caster == nullptr || spell == nullptr) {
        return false;
    }
    if (!hasCasterMagicType(caster, spell->info.magicTypeID)) {
        return false;
    }
    if (caster->info.magicProficiency < spell->info.proficiency) {
        return false;
    }
    if (countCasterSpells(caster) >= MAX_CASTER_SPELLS) {
        return false;
    }
    if (findCasterSpell(caster, spell->info.magicTypeID, spell->info.id) != nullptr) {
        return false;
    }

    spell->next = nullptr;
    if (caster->spells == nullptr) {
        caster->spells = spell;
        return true;
    }

    casterSpellAdr current = caster->spells;
    while (current->next != nullptr) {
        current = current->next;
    }
    current->next = spell;
    return true;
}

bool deleteCasterSpell(casterAdr caster, const uint magicTypeID, const uint spellID) {
    if (caster == nullptr) {
        return false;
    }

    casterSpellAdr prev = nullptr;
    casterSpellAdr current = caster->spells;

    while (current != nullptr &&
           (current->info.magicTypeID != magicTypeID || current->info.id != spellID)) {
        prev = current;
        current = current->next;
    }

    if (current == nullptr) {
        return false;
    }

    if (prev == nullptr) {
        caster->spells = current->next;
    } else {
        prev->next = current->next;
    }
    current->next = nullptr;
    deallocateCasterSpell(current);
    return true;
}

void deleteCasterSpellsByType(casterAdr caster, const uint magicTypeID) {
    if (caster == nullptr) {
        return;
    }

    casterSpellAdr prev = nullptr;
    casterSpellAdr current = caster->spells;

    while (current != nullptr) {
        if (current->info.magicTypeID == magicTypeID) {
            casterSpellAdr toDelete = current;
            if (prev == nullptr) {
                caster->spells = current->next;
                current = caster->spells;
            } else {
                prev->next = current->next;
                current = prev->next;
            }
            toDelete->next = nullptr;
            deallocateCasterSpell(toDelete);
        } else {
            prev = current;
            current = current->next;
        }
    }
}

casterSpellAdr findCasterSpell(casterAdr caster, const uint magicTypeID, const uint spellID) {
    if (caster == nullptr) {
        return nullptr;
    }

    casterSpellAdr current = caster->spells;
    while (current != nullptr &&
           (current->info.magicTypeID != magicTypeID || current->info.id != spellID)) {
        current = current->next;
    }
    return current;
}

uint countCasterSpells(casterAdr caster) {
    if (caster == nullptr) {
        return 0;
    }

    uint total = 0;
    casterSpellAdr current = caster->spells;
    while (current != nullptr) {
        total++;
        current = current->next;
    }
    return total;
}

void createPriorityQueue(PriorityQueue &Q) {
    Q.first = nullptr;
}

bool isPriorityQueueEmpty(const PriorityQueue &Q) {
    return Q.first == nullptr;
}

pqAdr createElmPriorityQueue(const MagicSpell &spell, const int priority) {
    pqAdr node = new ElmPriorityQueue;
    node->info = spell;
    node->priority = priority;
    node->next = nullptr;
    return node;
}

void deallocateElmPriorityQueue(pqAdr &node) {
    if (node != nullptr) {
        delete node;
        node = nullptr;
    }
}

void enqueue(PriorityQueue &Q, const MagicSpell &spell, const int priority) {
    pqAdr node = createElmPriorityQueue(spell, priority);

    if (Q.first == nullptr || Q.first->priority < priority) {
        node->next = Q.first;
        Q.first = node;
    } else {
        pqAdr current = Q.first;
        while (current->next != nullptr && current->next->priority >= priority) {
            current = current->next;
        }
        node->next = current->next;
        current->next = node;
    }
}

bool dequeue(PriorityQueue &Q, MagicSpell &spell) {
    if (Q.first == nullptr) {
        return false;
    }

    pqAdr node = Q.first;
    spell = node->info;
    Q.first = node->next;
    node->next = nullptr;
    deallocateElmPriorityQueue(node);
    return true;
}

void printPriorityQueue(const PriorityQueue &Q) {
    pqAdr current = Q.first;
    if (current == nullptr) {
        cout << "(Priority Queue kosong)" << endl;
        return;
    }

    uint num = 1;
    while (current != nullptr) {
        cout << num << ". " << current->info.name
             << " [Priority: " << current->priority
             << ", Min Prof: " << current->info.proficiency
             << ", Cost: " << current->info.cost
             << ", ATK: " << current->info.atk << "]" << endl;
        current = current->next;
        num++;
    }
}

PriorityQueue getSpellQueue(casterAdr caster) {
    PriorityQueue Q;
    createPriorityQueue(Q);

    if (caster == nullptr) {
        return Q;
    }

    casterSpellAdr current = caster->spells;
    while (current != nullptr) {
        if (current->info.cost <= caster->info.magicEnergy &&
            current->info.proficiency <= caster->info.magicProficiency) {
            MagicSpell spellCopy = current->info;
            enqueue(Q, spellCopy, 0);
        }
        current = current->next;
    }
    return Q;
}

void printCasterSpell(casterSpellAdr casterSpell) {
    if (casterSpell == nullptr) {
        return;
    }

    cout << "    - " << casterSpell->info.name
         << " [Min Prof: " << casterSpell->info.proficiency
         << ", Cost: " << casterSpell->info.cost
         << ", ATK: " << casterSpell->info.atk << "]" << endl;
}

void printCasterSet(casterAdr caster) {
    if (caster == nullptr) {
        return;
    }

    printCaster(caster);
    cout << "  Spells (" << countCasterSpells(caster) << "/" << MAX_CASTER_SPELLS << "):" << endl;

    casterSpellAdr current = caster->spells;
    if (current == nullptr) {
        cout << "    (Belum ada spell)" << endl;
        return;
    }

    while (current != nullptr) {
        printCasterSpell(current);
        current = current->next;
    }
}

void printAllCasterSets(const CasterList &L) {
    casterAdr current = L.first;
    if (current == nullptr) {
        cout << "Belum ada caster." << endl;
        return;
    }

    while (current != nullptr) {
        printCasterSet(current);
        cout << endl;
        current = current->next;
    }
}
