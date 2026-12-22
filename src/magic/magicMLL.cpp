//
// Created by reido on 11/25/26.
//

#include "header/MLL.hpp"

typeAdr createMagicType(uint id, const string &name, const string &desc, const uint level) {
    MagicType type{.id = id, .name = name, .description = desc, .level = level};

    return new ElmMagicType{.info = type, .next = nullptr, .spells = nullptr};
}

void insertMagicType(List &L, typeAdr type) {
    if (type != nullptr) {
        if (typeAdr q = L.first; q == nullptr) {
            L.first = type;
        } else {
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

spellAdr createMagicSpell(const uint id, const uint magicTypeID, const string &name, const string &desc,
                          const uint proficiency, const uint cost, const int dmg) {
    MagicSpell spell{
        .id = id,
        .magicTypeID = magicTypeID,
        .name = name,
        .description = desc,
        .proficiency = proficiency,
        .cost = cost,
        .atk = dmg,
        .isCasterEnemy = false,
        .isTargetEnemy = dmg > 0
    };

    return new ElmMagicSpell{.info = spell, .next = nullptr};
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
            } else {
                while (r->next != nullptr) {
                    r = r->next;
                }
                r->next = spell;
            }
        }
    }
}

spellAdr findMagicSpell(const List &L, const uint magicTypeID, const uint magicSpellID) {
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

void destroyMagicList(List &L) {
    while (L.first != nullptr) {
        typeAdr type = L.first;
        L.first = type->next;

        while (type->spells != nullptr) {
            spellAdr spell = type->spells;
            type->spells = spell->next;
            delete spell;
        }
        delete type;
    }
}
