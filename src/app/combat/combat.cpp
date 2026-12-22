//
// Created by reido on 12/5/26.
//

#include "header/combat.hpp"
#include "../../util/util.hpp"

#include <limits>
#include <optional>
#include <vector>

Combat::Combat(const CasterList &casterList, const uint playerID, const uint enemyID)
    : casterList(casterList), spellQueue{}, isPlayerTurn(true) {
    const auto pNode = findCaster(casterList, playerID);
    const auto eNode = findCaster(casterList, enemyID);

    if (pNode != nullptr) {
        player = pNode->info;
    }
    if (eNode != nullptr) {
        enemy = eNode->info;
    }

    string message;
    bool isRunning = true;

    while (isRunning) {
        clearTerminal();
        bool spellSelected;

        // Regen di awal giliran, mentok di energy awal
        Caster &actor = isPlayerTurn ? player : enemy;
        const uint maxEnergy = findCaster(casterList, actor.id)->info.magicEnergy;
        actor.magicEnergy = (min)(actor.magicEnergy + ENERGY_REGEN, maxEnergy);

        if (isPlayerTurn) {
            spellSelected = selectSpell();
        } else {
            spellSelected = autoSelectSpell();
        }

        if (!spellSelected) {
            message = "Battle Aborted.";
            isRunning = false;
            continue;
        }

        if (resolveAttacks(false)) {
            if (isPlayerTurn) {
                spellSelected = selectSpell(true);
            } else {
                spellSelected = autoSelectSpell();
            }

            resolveAttacks(true);
            if (player.hp == 0 && enemy.hp == 0) {
                message = "The battle ends in a draw!";
            } else if (player.hp == 0) {
                message = enemy.name + " wins!";
            } else if (enemy.hp == 0) {
                message = player.name + " wins!";
            }
            // Kalau counter-nya heal dan dua-duanya masih hidup, battle lanjut
            isRunning = player.hp > 0 && enemy.hp > 0;
        }
    }

    clearTerminal();
    printQueue(Q);

    cout << "\n"
         << message << "\n\n"
         << "\nPress [Enter] to Return..." << endl;
    cin.get();
}

Combat::~Combat() {
    while (Q.first != nullptr) {
        dequeue(Q);
    }
}

bool Combat::selectSpell(const bool isFinalCounter) {
    string error;
    bool isRunning = true;
    bool isSuccess = false;

    while (isRunning) {
        clearTerminal();
        printQueue(Q);
        if (isFinalCounter) {
            cout << "!! " << enemy.name << "'s spell will finish you. Last counter! !!\n" << endl;
        }
        cout << player.name << " (You) HP: " << player.hp << " | Magic Energy: " << player.magicEnergy << "\n"
             << enemy.name << " (Enemy) HP: " << enemy.hp << " | Magic Energy: " << enemy.magicEnergy << "\n"
             << "\n== Pick Your Spell ==" << endl;
        const auto playerNode = findCaster(casterList, player.id);
        printMagicSpellFromCaster(playerNode);
        const uint skipOption = countCasterSpells(playerNode) + 1;
        cout << skipOption << ". Skip turn (save energy)" << endl;
        cout << "\n0. Abort Battle" << endl;
        if (!error.empty()) {
            cout << "\n" << error << "\n" << endl;
            error.clear();
        }
        cout << "> Select Spell : ";

        uint selection;
        if (!(std::cin >> selection)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            error = "Invalid selection.";
            continue;
        }

        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        if (selection == 0) {
            isRunning = false;
            continue;
        }

        if (selection == skipOption) {
            enqueue(Q, player.name + " skips and saves energy.");
            isSuccess = true;
            isRunning = false;
            continue;
        }

        if (const auto selectedSpell = findMagicSpell(casterList, player.id, selection); selectedSpell == nullptr) {
            error = "Invalid selection.";
        } else if (selectedSpell->info.proficiency > player.magicProficiency) {
            error = "Your grasp of magic is too weak to invoke this spell.";
        } else if (selectedSpell->info.cost > player.magicEnergy) {
            error = "Not enough magic energy.";
        } else {
            player.magicEnergy -= selectedSpell->info.cost;
            selectedSpell->info.isCasterEnemy = false;
            spellQueue[spellQueueSize++] = selectedSpell->info;
            isSuccess = true;
            isRunning = false;
        }
    }
    isPlayerTurn = !isPlayerTurn;
    return isSuccess;
}

int Combat::calculateDamage(const MagicSpell &spell, const Caster &target) const {
    double damageReduction = 0.0;
    if (spell.atk > 0) {
        damageReduction = (min)(DR_CAP, target.def / DR_DIVISOR);
    }
    return static_cast<int>(spell.atk * (1.0 - damageReduction));
}

bool Combat::autoSelectSpell() {
    const bool isCounter = spellQueueSize > 0;
    const uint maxHP = findCaster(casterList, enemy.id)->info.hp;
    const bool isLowHP = enemy.hp < maxHP * HEAL_THRESHOLD;

    // Kumpulin spell yang energy-nya masih cukup
    std::vector<MagicSpell> spells;
    PriorityQueue options = getSpellQueue(findCaster(casterList, enemy.id));
    MagicSpell spell;
    while (dequeue(options, spell)) {
        if (spell.cost <= enemy.magicEnergy) {
            spells.push_back(spell);
        }
    }

    // Kalau udah luka tapi belum sekarat, sisain energy buat heal termurah
    uint reserve = 0;
    if (!isCounter && !isLowHP && enemy.hp < maxHP && player.magicEnergy > 0) {
        for (const MagicSpell &s : spells) {
            if (!s.isTargetEnemy && s.atk < 0 && (reserve == 0 || s.cost < reserve)) {
                reserve = s.cost;
            }
        }
    }

    std::optional<MagicSpell> killShot, attack, heal;
    for (const MagicSpell &s : spells) {
        if (!s.isTargetEnemy) {
            // atk negatif = heal, makin kecil makin gede heal-nya
            if (s.atk < 0 && (!heal || s.atk < heal->atk)) {
                heal = s;
            }
            continue;
        }
        if (s.atk <= 0) {
            continue;
        }

        const bool isFatal = calculateDamage(s, player) >= static_cast<long long>(player.hp);
        if (isFatal && (!killShot || s.cost < killShot->cost)) {
            killShot = s;
        }
        if (s.cost + reserve <= enemy.magicEnergy && (!attack || s.atk > attack->atk)) {
            attack = s;
        }
    }

    // Urutan prioritas: habisin player > heal kalau sekarat > serang > skip
    std::optional<MagicSpell> choice = attack;
    if (killShot) {
        choice = killShot;
    } else if (!isCounter && isLowHP && heal) {
        choice = heal;
    }

    if (choice) {
        enemy.magicEnergy -= choice->cost;
        choice->isCasterEnemy = true;
        spellQueue[spellQueueSize++] = *choice;
    } else if (!isCounter) {
        enqueue(Q, enemy.name + " skips and saves energy.");
    }

    isPlayerTurn = !isPlayerTurn;
    return true;
}

bool Combat::resolveAttacks(const bool isCounter) {
    for (int i = 0; i < spellQueueSize; i++) {
        const MagicSpell &spell = spellQueue[i];

        Caster &caster = spell.isCasterEnemy ? enemy : player;

        // "enemy" di spell artinya lawan dari si caster
        Caster &target = spell.isTargetEnemy != spell.isCasterEnemy ? enemy : player;

        const int totalDamage = calculateDamage(spell, target);

        long long remainingHP = static_cast<long long>(target.hp) - totalDamage;
        if (totalDamage < 0) {
            // Heal mentok di HP awal
            const long long maxHP = findCaster(casterList, target.id)->info.hp;
            remainingHP = (min)(remainingHP, maxHP);
        }
        const uint finalHP = remainingHP > 0 ? static_cast<uint>(remainingHP) : 0;

        if (!isCounter && finalHP == 0) {
            return true;
        }

        target.hp = finalHP;

        string log = caster.name + " casted " + spell.name + "! ";

        if (totalDamage >= 0) {
            log += "Dealt " + to_string(totalDamage) + " damage to ";
        } else {
            log += "Restored " + to_string(-totalDamage) + " HP to ";
        }

        if (caster.name != target.name) {
            log += target.name + ".";
        } else {
            log += "themselves.";
        }
        enqueue(Q, log);

    }

    spellQueueSize = 0;
    enqueue(Q, "\n");
    return false;
}
