#include <iostream>
#include <vector>

using std::cout;
using std::string;
using std::vector;

#include "app/caster/header/casterMenu.hpp"
#include "app/combat/header/combatMenu.hpp"
#include "util/header/audio.hpp"
#include "util/header/input.hpp"
#include "magic/header/MLL.hpp"
#include "util/header/util.hpp"

static void seedMagic(List &L) {
    MagicType types[] = {
        {1, "Fire", "Manipulates existing flames and combustion processes.", 1},
        {2, "Thermal", "Manipulates the thermal energy of objects and environments, allowing precise control over their temperatures.", 2},
        {3, "Electro", "Manipulates electrical charges, currents, and electromagnetic fields.", 2},
        {4, "Darkness", "Manipulates the propagation and absorption of light, allowing the creation and control of optical shadows.", 2},
        {5, "Chaos", "Manipulates probability distributions, altering the likelihood of events and outcomes.", 3},
        {6, "Space", "Manipulates spatial properties such as mass, volume, and molecular binding constraints, disregarding conventional physical limitations.", 4}
    };

    MagicSpell spells[] = {
        // Fire
        {1, 1, "Pyr", "Ignites existing flames and directs them toward the target.", 1, 12000, 90},
        {2, 1, "Phlox", "Creates a concentrated burst of fire that burns the target.", 1, 18000, 130},
        {3, 1, "Kausis", "Engulfs the target in flames, inflicting sustained burning damage.", 2, 35000, 240},
        {4, 1, "Ekpyrosis", "Triggers an intense combustion that releases a powerful explosion.", 2, 55000, 360},
        {5, 1, "Pyrphoros", "Unleashes an overwhelming torrent of flames over a wide area.", 3, 95000, 580},
        {6, 1, "Iasis", "Stimulates cellular recovery and metabolism, restoring the target's health.", 1, 65000, -250},

        // Thermal
        {7, 2, "Thermotis", "Raises the temperature of a target, causing thermal damage.", 1, 16000, 110},
        {8, 2, "Hyperthermia", "Rapidly increases the target's temperature, inflicting severe thermal damage.", 1, 22000, 150},
        {9, 2, "Therapeia", "Manipulates thermal energy to accelerate heat-dependent biological processes.", 2, 40000, 260},
        {10, 2, "Thermopylae", "Creates an extreme thermal zone that damages everything within its reach.", 2, 65000, 410},
        {11, 2, "Aitherion", "Releases an overwhelming wave of thermal energy across a large area.", 3, 110000, 650},
        {12, 2, "Iasis", "Stimulates cellular recovery and metabolism, restoring the target's health.", 1, 65000, -250},

        // Electro
        {13, 3, "Astrape", "Generates a small electrical discharge that strikes the target.", 1, 16000, 110},
        {14, 3, "Keraunos", "Summons a powerful lightning bolt that strikes the target.", 1, 24000, 160},
        {15, 3, "Energeia", "Overloads the target with electrical energy, disrupting its physical functions.", 2, 45000, 290},
        {16, 3, "Keraunobolos", "Unleashes a massive electrical discharge capable of striking multiple targets.", 2, 70000, 440},
        {17, 3, "Astrape Megale", "Releases an immense electrical discharge with devastating destructive force.", 3, 120000, 710},
        {18, 3, "Iasis", "Stimulates cellular recovery and metabolism, restoring the target's health.", 1, 65000, -250},

        // Darkness
        {19, 4, "Skia", "Distorts the propagation of light to conceal the caster from enemy sight.", 1, 18000, 120},
        {20, 4, "Skotodinos", "Distorts optical information around the target, impairing its perception.", 1, 26000, 170},
        {21, 4, "Phantasma", "Creates false visual information that confuses the target before striking.", 2, 50000, 310},
        {22, 4, "Aphanismos", "Manipulates light absorption to conceal objects and disrupt enemy perception.", 2, 75000, 460},
        {23, 4, "Nyktomachia", "Corrupts optical information across a large area, overwhelming enemy perception.", 3, 130000, 750},
        {24, 4, "Iasis", "Stimulates cellular recovery and metabolism, restoring the target's health.", 1, 65000, -250},

        // Chaos
        {25, 5, "Tyche", "Slightly alters probability to increase the likelihood of a successful strike.", 1, 25000, 155},
        {26, 5, "Atychia", "Manipulates probability to cause an unlikely harmful event to occur.", 1, 35000, 215},
        {27, 5, "Symptoma", "Forces a chain of improbable coincidences that results in damage to the target.", 2, 65000, 390},
        {28, 5, "Ananke", "Suppresses favorable outcomes for the target, increasing the likelihood of harmful events.", 2, 100000, 580},
        {29, 5, "Paradoxon", "Distorts multiple probability distributions simultaneously, forcing an exceptionally unlikely outcome.", 3, 170000, 940},
        {30, 5, "Iasis", "Stimulates cellular recovery and metabolism, restoring the target's health.", 1, 65000, -250},

        // Space
        {31, 6, "Topos", "Manipulates the spatial position of an object, allowing it to strike the target.", 1, 30000, 180},
        {32, 6, "Metathesis", "Alters the spatial arrangement of matter around the target, causing physical damage.", 1, 45000, 265},
        {33, 6, "Systole", "Compresses a localized spatial region, crushing everything within it.", 2, 85000, 480},
        {34, 6, "Apostasis", "Separates molecular structures by disregarding their conventional binding constraints.", 2, 140000, 770},
        {35, 6, "Choroklasia", "Severely distorts spatial properties within a large region, inflicting catastrophic damage.", 3, 220000, 1150},
        {36, 6, "Iasis", "Stimulates cellular recovery and metabolism, restoring the target's health.", 1, 65000, -250}
    };

    for (const auto &t : types) {
        auto adr = createMagicType(t.id, t.name, t.description, t.level);
        insertMagicType(L, adr);
    }

    for (const auto &s : spells) {
        auto adr = createMagicSpell(s.id, s.magicTypeID, s.name, s.description, s.proficiency, s.cost, s.atk);
        insertMagicSpell(L, adr);
    }
}

static void seedCasters(CasterList &casters, const List &magicList) {
    struct CasterSeed {
        string name;
        uint hp, def, magicEnergy, magicProficiency;
        vector<uint> magicTypes;
        vector<uint> magicSpells;
    };

    // Urutan field: name, HP, DEF, magic energy, proficiency, magic types, spells
    // Lore: kapasitas energy ngikut proficiency. Dyranzer pengecualian kuatnya: bukan dari energy, tapi fisik & Space
    const CasterSeed seeds[] = {
        {"Reido von Nommaire", 4200, 110, 440000, 3, {2, 4}, {7, 8, 9, 10, 11, 12, 19, 20, 21, 22, 23}},
        {"Apocryptia von Provilis", 4100, 100, 440000, 3, {4, 5}, {19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29}},
        {"Dyranzer von Suilope", 5400, 260, 350000, 2, {6}, {31, 32, 33, 34, 36}},
        {"Roto von Calystria", 4500, 100, 400000, 3, {3, 1}, {13, 14, 15, 16, 17, 18, 1, 2, 3, 4, 5}},
        {"Randel Astelier", 3000, 75, 260000, 2, {2}, {7, 8, 9, 10, 12}}
    };

    for (const auto &seed : seeds) {
        auto caster = createCaster(seed.name, seed.hp, seed.def, seed.magicEnergy, seed.magicProficiency);
        insertCaster(casters, caster);

        // Type dulu baru spell, kalau kebalik spell-nya ditolak
        for (const uint typeID : seed.magicTypes) {
            addCasterMagicType(caster, typeID);
        }

        for (const uint spellID : seed.magicSpells) {
            for (const uint typeID : seed.magicTypes) {
                if (const auto spell = findMagicSpell(magicList, typeID, spellID); spell != nullptr) {
                    casterSpellAdr node = createCasterSpell(spell->info);
                    if (!insertCasterSpell(caster, node)) {
                        deallocateCasterSpell(node);
                    }
                    break;
                }
            }
        }
    }
}

int main() {
    enableColors();
    initAudio();

    List magicList{nullptr};
    seedMagic(magicList);
    CasterList casters{};
    createCasterList(casters);
    seedCasters(casters, magicList);
    CombatMenu combat(casters);

    while (true) {
        playMusic(MENU_MUSIC);
        clearTerminal();
        cout << R"(  /$$$$$$            /$$                 /$$ /$$
 /$$__  $$          | $$                | $$|__/
| $$  \ $$  /$$$$$$ | $$$$$$$   /$$$$$$ | $$ /$$ /$$   /$$  /$$$$$$$
| $$  | $$ /$$__  $$| $$__  $$ /$$__  $$| $$| $$| $$  | $$ /$$_____/
| $$  | $$| $$  \ $$| $$  \ $$| $$$$$$$$| $$| $$| $$  | $$|  $$$$$$
| $$  | $$| $$  | $$| $$  | $$| $$_____/| $$| $$| $$  | $$ \____  $$
|  $$$$$$/| $$$$$$$/| $$  | $$|  $$$$$$$| $$| $$|  $$$$$$/ /$$$$$$$/
 \______/ | $$____/ |__/  |__/ \_______/|__/|__/ \______/ |_______/
          | $$
          | $$
          |__/
)"<< endl;
        cout << "1. Create Character\n2. Combat\n3. Delete Character\n0. Exit\n";
        const uint choice = readUint("> Select: ");
        if (choice == 0) break;
        if (choice == 1) createCharacter(casters, magicList);
        if (choice == 2) combat.showCombatMenu();
        if (choice == 3) combat.clearSelection(deleteCharacter(casters));
    }

    while (casters.first != nullptr) {
        deleteCaster(casters, casters.first->info.id);
    }
    destroyMagicList(magicList);
}
