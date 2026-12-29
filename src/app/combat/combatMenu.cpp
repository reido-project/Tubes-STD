//
// Created by reido on 11/28/26.
//

#include "header/combatMenu.hpp"

#include "header/combat.hpp"
#include "../../util/header/input.hpp"
#include "../../util/header/util.hpp"
#include "../../util/header/ui.hpp"

CombatMenu::CombatMenu(CasterList &casterList) : casterList(casterList) {}

void CombatMenu::showCombatMenu() {
    bool isRunning = true;
    string error;
    while (isRunning) {
        clearTerminal();
        ui::title("COMBAT MENU");
        const auto pick = [this](const uint id, const char *color) {
            const auto result = id > 0 ? findCaster(casterList, id) : nullptr;
            return result != nullptr ? ui::paint(color, result->info.name) : ui::paint(ui::DIM, "(not selected)");
        };
        cout << "\n   PLAYER : " << pick(playerID, ui::GREEN)
             << "\n   ENEMY  : " << pick(enemyID, ui::RED) << "\n\n"
             << "   1. Select Player\n"
             << "   2. Select Enemy\n"
             << "   3. Start Battle\n"
             << "   0. Return\n";
        if (!error.empty()) {
            ui::error(error);
            error.clear();
        }
        cout << "\n";

        switch (readUint("> Select: ")) {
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
            break;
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

        ui::title("SELECT YOUR CASTER");
        printAllCasters(casterList, playerID, enemyID);

        if (!error.empty()) {
            ui::error(error);
            error.clear();
        }
        cout << "\n";

        const uint selectedPlayer = readUint("> Select Player: ");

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

        ui::title("SELECT THE ENEMY");
        printAllCasters(casterList, playerID, enemyID);

        if (!error.empty()) {
            ui::error(error);
            error.clear();
        }
        cout << "\n";

        const uint selectedPlayer = readUint("> Select Enemy: ");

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
    Combat battle(casterList);
    battle.run(playerID, enemyID);
}

void CombatMenu::clearSelection(const uint id) {
    if (id == 0) {
        return;
    }
    if (playerID == id) {
        playerID = 0;
    }
    if (enemyID == id) {
        enemyID = 0;
    }
}