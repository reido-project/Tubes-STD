#include "header/MLL.hpp"

casterAdr createCaster(const string &name, const bool side, const uint hp, const uint def, const uint magicEnergy) {
    Caster caster{
        .name = name,
        .side = side,
        .hp = hp,
        .def = def,
        .magicEnergy = magicEnergy
    };

    return new ElmCaster{
        .info = caster,
        .next = nullptr
    };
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

void printCaster(casterAdr caster) {
    if (caster == nullptr) {
        return;
    }

    cout << caster->info.id << ", "
        << caster->info.name << ", "
        << caster->info.hp << ", "
        << caster->info.def << ", "
        << caster->info.magicEnergy << ", "
        << caster->info.magicProficiency << endl;
}

void printCaster(const CasterList &L, const uint casterID) {
    printCaster(findCaster(L, casterID));
}

void printAllCasters(const CasterList &L) {
    cout << "id, nama, hp, def, magic energy, magic proficiency" << endl;

    casterAdr current = L.first;
    while (current != nullptr) {
        printCaster(current);
        current = current->next;
    }
}