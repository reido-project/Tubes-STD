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

    // Hapus seluruh child spell milik caster terlebih dahulu
    casterSpellAdr spell = current->spells;
    while (spell != nullptr) {
        casterSpellAdr nextSpell = spell->next;
        delete spell;
        spell = nextSpell;
    }
    current->spells = nullptr;

    if (prev == nullptr) {
        L.first = current->next;
    } else {
        prev->next = current->next;
    }
    delete current;
}

void printCaster(casterAdr caster) {
    if (caster == nullptr) {
        return;
    }

    cout << caster->info.id << ". "
         << caster->info.name
         << " | Side: " << (caster->info.side ? "Enemy" : "Player")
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

    for (uint i = 0; i < caster->info.magicTypeCount; i++) {
        if (caster->info.magicTypeIDs[i] == magicTypeID) {
            return true;
        }
    }
    return false;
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

    int foundIndex = -1;
    for (uint i = 0; i < caster->info.magicTypeCount; i++) {
        if (caster->info.magicTypeIDs[i] == magicTypeID) {
            foundIndex = (int)i;
            break;
        }
    }

    if (foundIndex == -1) {
        return false;
    }

    for (uint i = (uint)foundIndex; i + 1 < caster->info.magicTypeCount; i++) {
        caster->info.magicTypeIDs[i] = caster->info.magicTypeIDs[i + 1];
    }
    caster->info.magicTypeCount--;
    caster->info.magicTypeIDs[caster->info.magicTypeCount] = 0;

    deleteCasterSpellsByType(caster, magicTypeID);
    return true;
}

casterSpellAdr createCasterSpell(const MagicSpell &spell) {
    casterSpellAdr node = new ElmMagicSpellCaster;
    node->info = spell;
    node->next = nullptr;
    return node;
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
           !(current->info.magicTypeID == magicTypeID && current->info.id == spellID)) {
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
    delete current;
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
            delete toDelete;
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
    while (current != nullptr) {
        if (current->info.magicTypeID == magicTypeID && current->info.id == spellID) {
            return current;
        }
        current = current->next;
    }
    return nullptr;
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

void printCasterSpell(casterSpellAdr casterSpell) {
    if (casterSpell == nullptr) {
        return;
    }

    cout << "    - " << casterSpell->info.name
         << " [Min Prof: " << casterSpell->info.proficiency
         << ", Cost: " << casterSpell->info.cost
         << ", DMG: " << casterSpell->info.dmg << "]" << endl;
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
