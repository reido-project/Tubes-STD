//
// Created by reido on 12/5/26.
//

#include "header/combat.hpp"
#include "../../util/util.hpp"


Combat::Combat(const CasterList &casterList, const uint playerID, const uint enemyID) : casterList(casterList), spellQueue{}, isPlayerTurn(true) {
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
        printQueue(Q);

        bool spellSelected;

        if (isPlayerTurn) {
            spellSelected = selectSpell();
        }
        else {
            spellSelected = autoSelectSpell();
        }

        if (!spellSelected) {
            message = "Battle Aborted.";
            isRunning = false;
            continue;
        }

        if (resolveAttacks()) {
            if (isPlayerTurn) {
                spellSelected = selectSpell();
            }
            else {
                spellSelected = autoSelectSpell();
            }

            resolveAttacks();
            if (player.hp == 0 && enemy.hp == 0) {
                message = "The battle ends in a draw!";
            }
            else if (player.hp == 0) {
                message = enemy.name + " wins!";
            }
            else if (enemy.hp == 0) {
                message = player.name + " wins!";
            }
            isRunning = false;
        }
    }

    cout << "\n" << message << "\n\n"
         <<"\nPress [Enter] to Return..."
         << endl;
    cin.get();
}

bool Combat::selectSpell() {
    string error;
    bool isRunning = true;
    bool isSuccess = false;

    while (isRunning) {
        clearTerminal();
        cout << "== Pick Your Spell =="
             << "\nYour Magic Energy: "
             << player.magicEnergy
        << endl;
        //printMagicSpellFromCaster(findCaster(casterList, player.id));
        cout << "\n0. Abort Battle" << endl;
        if (!error.empty()) {
            cout << "\n" << error << "\n" << endl;
            error.clear();
        }
        cout << "> Select Spell : ";

        uint selection;
        cin >> selection;
        if (!(std::cin >> selection)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            error = "Invalid Character ID";
            continue;
        }

        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        if (selection == 0) {
            isRunning = false;
            continue;
        }

        if (const auto selectedSpell = findMagicSpell(casterList, player.id, selection); selectedSpell == nullptr) {
            isRunning = false;
            error = "Invalid Character ID";
        }
        else if (selectedSpell->info.proficiency > player.magicProficiency) {
            error = "Your grasp of magic is too weak to invoke this spell.";
        }
        else if (selectedSpell->info.cost > player.magicEnergy) {
            error = "Not enough magic energy.";
        }
        else {
            player.magicEnergy -= selectedSpell->info.cost;
            selectedSpell->info.isCasterEnemy = false;
            spellQueue[spellQueueSize] = selectedSpell->info;
            isSuccess = true;
            isRunning = false;
        }
    }
    isPlayerTurn = !isPlayerTurn;
    return isSuccess;
}

bool Combat::autoSelectSpell() {
    auto caster = findCaster(casterList, enemy.id);

    
}

bool Combat::resolveAttacks() {
    int i = 0;
    MagicSpell spell;

    do {
        spell = spellQueue[i];

        Caster &caster = player;
        if (spell.isCasterEnemy) {
            caster = enemy;
        }

        Caster &target = enemy;
        if (!spell.isTargetEnemy) {
            target = player;
        }

        double damageReduction = 0.0;
        if (spell.atk > 0) {
            damageReduction = (min)(DR_CAP, target.def / DR_DIVISOR);;
        }

        const int totalDamage = static_cast<int>(spell.atk * (1.0 - damageReduction));

        uint finalHP;
        if (target.hp - totalDamage > 0) {
            finalHP = target.hp - totalDamage;
        }
        else {
            finalHP = 0;
        }

        if (spellQueueSize < 2 && finalHP == 0) {
            return true;
        }

        target.hp = finalHP;

        string log = caster.name + " casted " + spell.name + "! ";

        if (totalDamage >= 0) {
            log += "Dealt " + to_string(totalDamage) + " damage to ";
        }
        else {
            log += "Restored " + to_string(-totalDamage) + " HP to ";
        }

        if (caster.name != target.name) {
            log += target.name + ".";
        }
        else {
            log += "themselves.";
        }
        enqueue(Q, log);

        spellQueue[i] = MagicSpell{
            .id = 0,
        };

        i++;
    } while (spell.id != 0 && i < 2);

    spellQueueSize = 0;
    enqueue(Q, "\n");
    return true;
}