//
// Created by reido on 11/25/26.
//

#include "header/MLL.hpp"

typeAdr createMagicType(const string &name, const string &desc, const uint level) {
    MagicType type{
        .name = name,
        .description = desc,
        .level = level
    };

    return new ElmMagicType{
        .info = type,
        .next = nullptr,
        .spells = nullptr
    };
}

void insertMagicType(List &L, typeAdr type) {
    if (type != nullptr) {
        if (typeAdr q = L.first; q == nullptr) {
            L.first = type;
        }
        else {
            while (q->next != nullptr) {
                q = q->next;
            }
            q->next = type;
        }
    }
}

typeAdr findMagicType(const List &L, const uint id) {
    typeAdr q = L.first;

    while (q != nullptr && q->info.id != id) {
        q = q->next;
    }

    return q;
}

void printMagicType(typeAdr magicType) {
    if (magicType != nullptr) {
        cout << "    "
            << magicType->info.id
            << ". "
            << magicType->info.name
            << " - [Level "
            << magicType->info.level
            << "]\n    "
            << magicType->info.description
        << "\n" << endl;
    }
}

void printMagicType(const List &L, const uint magicTypeID) {
    printMagicType(findMagicType(L, magicTypeID));
}

void printAllMagicTypes(const List &L) {
    typeAdr q = L.first;

    while (q != nullptr) {
        printMagicType(q);
        q = q->next;
    }
}


spellAdr createMagicSpell(const uint magicTypeID, const string &name, const uint target, const string &desc, const uint proficiency, const uint cost, const uint dmg) {
    MagicSpell spell{
        .magicTypeID = magicTypeID,
        .name = name,
        .isTargetEnemy = target,
        .description = desc,
        .proficiency = proficiency,
        .cost = cost,
        .atk = dmg
    };

    return new ElmMagicSpell{
        .info = spell,
        .next = nullptr
    };
}

void insertMagicSpell(const List &L, spellAdr spell) {
    typeAdr q = L.first;

    if (spell != nullptr) {
        while (q != nullptr && q->info.id != spell->info.magicTypeID) {
            q = q->next;
        }

        if (q != nullptr) {
            if (spellAdr r = q->spells; r == nullptr) {
                q->spells = spell;
            }
            else {
                while (r->next != nullptr) {
                    r = r->next;
                }
                r->next = spell;
            }
        }
    }
}

spellAdr findMagicSpell(const List &L, const uint magicTypeID, const uint magicSpellID){
    typeAdr q = findMagicType(L, magicTypeID);
    spellAdr r = nullptr;

    if (q != nullptr) {
        r = q->spells;

        while (r != nullptr && r->info.id != magicSpellID) {
            r = r->next;
        }
    }

    return r;
}

void printMagicSpell(typeAdr magicType, spellAdr magicSpell){
    if (magicSpell != nullptr) {
        string q;

        switch (magicSpell->info.isTargetEnemy) {
            case 0:
                q = "yourself."; break;
            case 1:
                q = "the enemy."; break;
            default:
                q = "UNKNOWN."; break;
        }

        string s = "Unknown";
        if (magicType != nullptr && !magicType->info.name.empty() && magicType->info.id == magicSpell->info.magicTypeID) {
            s = magicType->info.name;
        }

        cout << "    "
            << magicSpell->info.id
            << ". "
            << magicSpell->info.name
            << " - [Min.Proficiency: "
            << magicSpell->info.proficiency
            << "]\n    "
            << magicSpell->info.description
            << "\n" << s
            << " type spell, Costs "
            << magicSpell->info.cost
            << " Magic Energy, Deals "
            << magicSpell->info.atk
            << " true damage, "
            << "Used on "
            << q;
        cout << "\n" << endl;
    }
}

void printMagicSpell(const List &L, spellAdr magicSpell) {
    if (magicSpell != nullptr) {
        typeAdr r = findMagicType(L, magicSpell->info.magicTypeID);
        printMagicSpell(r, magicSpell);
    }
}

void printAllMagicSpells(const List &L) {
    typeAdr q = L.first;

    while (q != nullptr) {
        spellAdr r = q->spells;

        while (r != nullptr) {
            printMagicSpell(q, r);
            r = r->next;
        }
        q = q->next;
    }
}


void printSet(typeAdr magicType) {
    if (magicType != nullptr) {
        printMagicType(magicType);

        spellAdr q = magicType->spells;

        while (q != nullptr) {
            printMagicSpell(magicType, q);

            q = q->next;
        }
    }
}

void printAll(const List &L) {
    typeAdr q = L.first;

    while (q != nullptr) {
        printSet(q);
        q = q->next;
    }
}