//
// Created by reido on 11/28/26.
//

#include "header/combatMenu.hpp"
#include "../../util/util.hpp"

#include <limits>

#include "header/combat.hpp"
#include "../../util/input.hpp"

CombatMenu::CombatMenu(CasterList &casterList) : casterList(casterList) {}

void CombatMenu::showCombatMenu() {
    bool isRunning = true;
    string error;
    while (isRunning) {
        clearTerminal();
        cout << "=== Combat Menu ===";
        cout << "\n  1. Select Player";
        if (playerID > 0) {
            if (const auto result = findCaster(casterList, playerID); result != nullptr) {
                cout << " - Selected: " << result->info.name;
            }
        }
        cout << "\n  2. Select Enemy";
        if (enemyID > 0) {
            if (const auto result = findCaster(casterList, enemyID); result != nullptr) {
                cout << " - Selected: " << result->info.name;
            }
        }
        cout << "\n  3. Start Battle" << "\n  0. Return";
        cout << "\n";
        if (!error.empty()) {
            cout << "\n" << error << "\n" << endl;
            error.clear();
        }
        const uint choice = readUint("> ");

        switch (choice) {
        case 1:
            selectPlayer();
            break;
        case 2:
            selectEnemy();
            break;
        case 3:
            if (playerID == 0 || enemyID == 0) {
                error = "You must select both a player and an enemy first.";
            } else {
                startBattle();
            }
            break;
        case 0:
            isRunning = false;
        default:
            continue;
        }
    }
}

void CombatMenu::selectPlayer() {
    bool isRunning = true;
    string error;
    while (isRunning) {
        clearTerminal();

        cout << "=== Player Selection Menu ===" << endl;
        printAllCasters(casterList, playerID, enemyID);

        if (!error.empty()) {
            cout << "\n" << error << "\n" << endl;
            error.clear();
        }

        cout << "> Select Player: ";

        uint selectedPlayer;
        if (!(std::cin >> selectedPlayer)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            error = "Invalid Character ID";
            continue;
        }

        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        if (const auto result = findCaster(casterList, selectedPlayer); result == nullptr) {
            error = "Invalid Character ID";
        } else {
            playerID = selectedPlayer;
            isRunning = false;
        }
    }
}

void CombatMenu::selectEnemy() {
    bool isRunning = true;
    string error;
    while (isRunning) {
        clearTerminal();

        cout << "=== Enemy Selection Menu ===" << endl;
        printAllCasters(casterList, playerID, enemyID);

        if (!error.empty()) {
            cout << "\n" << error << "\n" << endl;
            error.clear();
        }

        cout << "> Select Enemy: ";

        uint selectedPlayer;
        if (!(std::cin >> selectedPlayer)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            error = "Invalid Character ID";
            continue;
        }

        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        if (const auto result = findCaster(casterList, selectedPlayer); result == nullptr) {
            error = "Invalid Character ID";
        } else {
            enemyID = selectedPlayer;
            isRunning = false;
        }
    }
}

void CombatMenu::startBattle() const {
    if (playerID == 0 || enemyID == 0) {
        return;
    }
    Combat battle(casterList, playerID, enemyID);
}