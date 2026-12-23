#include "header/MLL.hpp"
#include "../util/header/ui.hpp"

void createCasterList(CasterList &L) {
    L.first = nullptr;
}

casterAdr createCaster(const string &name, const uint hp, const uint def, const uint magicEnergy,
                       const uint magicProficiency) {
    Caster caster;
    caster.id = 1;
    caster.name = name;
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
        // Spell-nya ikut dihapus, kalau cuma node caster doang jadinya leak
        casterSpellAdr spell = caster->spells;
        while (spell != nullptr) {
            casterSpellAdr nextSpell = spell->next;
            deallocateCasterSpell(spell);
            spell = nextSpell;
        }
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

    // Cabut dari list dulu, baru dihapus
    if (prev == nullptr) {
        L.first = current->next;
    } else {
        prev->next = current->next;
    }
    current->next = nullptr;

    deallocateCaster(current);
}

void printCaster(casterAdr caster, const uint playerID, const uint enemyID) {
    if (caster == nullptr) {
        return;
    }

    // Label side diambil dari pilihan di Combat Menu. Mirror match boleh
    const bool isPlayer = caster->info.id == playerID;
    const bool isEnemy = caster->info.id == enemyID;
    const string sideText = isPlayer && isEnemy ? "Player & Enemy" : isPlayer ? "Player" : isEnemy ? "Enemy" : "-";

    cout << caster->info.id << ". " << caster->info.name << " | Side: " << sideText << " | HP: " << caster->info.hp
         << " | DEF: " << caster->info.def << " | Magic Energy: " << caster->info.magicEnergy
         << " | Magic Proficiency: " << caster->info.magicProficiency << endl;
}

void printAllCasters(const CasterList &L, const uint playerID, const uint enemyID) {
    casterAdr current = L.first;
    if (current == nullptr) {
        cout << "Belum ada caster." << endl;
        return;
    }

    cout << "\n" << ui::BOLD << " ID  " << ui::padRight("Name", 28) << ui::padLeft("HP", 7) << ui::padLeft("DEF", 6)
         << ui::padLeft("Energy", 11) << ui::padLeft("Prof", 6) << ui::RESET << "\n";
    cout << ui::paint(ui::DIM, string(ui::WIDTH, '-')) << "\n";

    while (current != nullptr) {
        const Caster &c = current->info;
        cout << ui::paint(ui::YELLOW, ui::padLeft(std::to_string(c.id), 3)) << "  " << ui::padRight(c.name, 28)
             << ui::padLeft(ui::num(c.hp), 7) << ui::padLeft(ui::num(c.def), 6)
             << ui::padLeft(ui::num(c.magicEnergy), 11) << ui::padLeft(std::to_string(c.magicProficiency), 6) << "\n";
        // Mirror match boleh, jadi satu caster bisa dapet dua label
        if (c.id == playerID || c.id == enemyID) {
            cout << "     ";
            if (c.id == playerID) {
                cout << ui::paint(ui::GREEN, "^ PLAYER ");
            }
            if (c.id == enemyID) {
                cout << ui::paint(ui::RED, "^ ENEMY");
            }
            cout << "\n";
        }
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

casterSpellAdr createCasterSpell(const MagicSpell& spell) {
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
    if (findCasterSpellByName(caster, spell->info.name) != nullptr) {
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

    while (current != nullptr && (current->info.magicTypeID != magicTypeID || current->info.id != spellID)) {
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
    while (current != nullptr && (current->info.magicTypeID != magicTypeID || current->info.id != spellID)) {
        current = current->next;
    }
    return current;
}

casterSpellAdr findCasterSpellByName(casterAdr caster, const string &name) {
    if (caster == nullptr) {
        return nullptr;
    }

    casterSpellAdr current = caster->spells;
    while (current != nullptr && current->info.name != name) {
        current = current->next;
    }
    return current;
}

casterSpellAdr findMagicSpell(const CasterList &L, const uint casterID, const uint selection) {
    casterAdr caster = findCaster(L, casterID);
    if (caster == nullptr || selection == 0) {
        return nullptr;
    }

    uint currentIdx = 1;
    casterSpellAdr current = caster->spells;
    while (current != nullptr && currentIdx < selection) {
        current = current->next;
        currentIdx++;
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

void printCasterSpell(casterSpellAdr casterSpell) {
    if (casterSpell == nullptr) {
        return;
    }

    cout << "    - " << casterSpell->info.name << " [Min Prof: " << casterSpell->info.proficiency
         << ", Cost: " << casterSpell->info.cost << ", ";
    if (casterSpell->info.atk < 0) {
        cout << "Restores " << -casterSpell->info.atk << " HP]" << endl;
    } else {
        cout << "Deals " << casterSpell->info.atk << " damage]" << endl;
    }
}

void printMagicSpellFromCaster(casterAdr caster, const uint energy, const uint proficiency, const uint *cooldowns,
                               const bool showDetails) {
    if (caster == nullptr) {
        return;
    }

    cout << ui::BOLD << "  #  " << ui::padRight("Spell", 18) << ui::padLeft("Cost", 9) << "  "
         << ui::padRight("Effect", 12) << "Prof" << ui::RESET << "\n";

    // Sengaja nomor urut, bukan ID spell. findMagicSpell nyarinya juga pake urutan
    uint number = 1;
    casterSpellAdr current = caster->spells;
    while (current != nullptr) {
        const MagicSpell &spell = current->info;
        const bool isHeal = spell.atk < 0;
        const uint cooldown = cooldowns[number - 1];
        const string problem = spell.proficiency > proficiency ? "  low prof"
                               : cooldown > 0                  ? "  cooldown " + std::to_string(cooldown)
                               : spell.cost > energy           ? "  no energy"
                                                               : "";
        const bool isUsable = problem.empty();
        const string effect = ui::padRight((isHeal ? "HEAL " : "DMG  ") + ui::num(isHeal ? -spell.atk : spell.atk), 12);

        // Spell yang gak bisa dipake diredupin satu baris penuh
        cout << (isUsable ? "" : ui::DIM) << ui::padLeft(std::to_string(number), 3) << "  "
             << ui::padRight(spell.name, 18) << ui::padLeft(ui::num(spell.cost), 9) << "  "
             << (isUsable ? ui::paint(isHeal ? ui::GREEN : ui::YELLOW, effect) : effect)
             << spell.proficiency << problem << ui::RESET << "\n";
        if (showDetails) {
            cout << ui::paint(ui::DIM, "     " + spell.description) << "\n\n";
        }

        current = current->next;
        number++;
    }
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

