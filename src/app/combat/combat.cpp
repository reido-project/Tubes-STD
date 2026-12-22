//
// Created by reido on 12/5/26.
//

#include "header/combat.hpp"
#include "../../util/header/util.hpp"

#include "../../util/header/audio.hpp"
#include "../../util/header/input.hpp"

#include <algorithm>
#include <iostream>
#include <optional>
#include <utility>

using std::cin;
using std::cout;
using std::endl;
using std::min;
using std::optional;
using std::swap;
using std::to_string;

Combat::Combat(const CasterList &casterList) : casterList(casterList), spellQueue{} {}

void Combat::run(const uint playerID, const uint enemyID) {
    const auto pNode = findCaster(casterList, playerID);
    const auto eNode = findCaster(casterList, enemyID);

    // restoreEnergy dkk langsung deref hasil findCaster, jadi ID ngawur harus mental di sini
    if (pNode == nullptr || eNode == nullptr) {
        return;
    }
    player = pNode->info;
    enemy = eNode->info;

    string message;
    bool isRunning = true;
    const char *endMusic = MENU_MUSIC; // tetep ini kalau battle-nya di-abort

    playMusic(BATTLE_MUSIC);

    while (isRunning) {
        clearTerminal();
        bool spellSelected;

        // Tiap awal giliran: guard lepas, energy nambah
        Caster &actor = isPlayerTurn ? player : enemy;
        actor.isGuarding = false;
        restoreEnergy(actor, ENERGY_REGEN);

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

            // Abort pas last counter: langsung bubar, serangan yang pending gak diproses
            if (!spellSelected) {
                message = "Battle Aborted.";
                break;
            }

            resolveAttacks(true);
            if (player.hp == 0 && enemy.hp == 0) {
                message = "The battle ends in a draw!";
                endMusic = DRAW_MUSIC;
            } else if (player.hp == 0) {
                message = enemy.name + " wins!";
                endMusic = LOSE_MUSIC;
            } else if (enemy.hp == 0) {
                message = player.name + " wins!";
                endMusic = WIN_MUSIC;
            }
            // Bisa aja dua-duanya selamat (misal counter pake heal), ya lanjut
            isRunning = player.hp > 0 && enemy.hp > 0;
        }
    }

    clearTerminal();
    printQueue(Q, true);

    // Menang/kalah dilihat dari sisi player
    playMusic(endMusic);

    cout << "\n"
         << message << "\n\n"
         << "\nPress [Enter] to Return..." << endl;
    cin.get();
    playMusic(MENU_MUSIC);

    while (Q.first != nullptr) {
        dequeue(Q);
    }
}

void Combat::restoreEnergy(Caster &caster, const uint amount) const {
    // Gak boleh lewat energy awal
    const uint maxEnergy = findCaster(casterList, caster.id)->info.magicEnergy;
    caster.magicEnergy = (min)(caster.magicEnergy + amount, maxEnergy);
}

void Combat::skipTurn(Caster &caster) {
    caster.isGuarding = true;
    enqueue(Q, caster.name + " skips, saves energy and guards.");

    // Skip dua kali beruntun artinya dua-duanya lagi nahan, kasih regen gede
    if (++skipStreak == 2) {
        restoreEnergy(player, STALEMATE_REGEN);
        restoreEnergy(enemy, STALEMATE_REGEN);
        enqueue(Q, "Both sides held back! Each recovers up to " + to_string(STALEMATE_REGEN) + " Magic Energy.");
        skipStreak = 0;
    }
}

bool Combat::selectSpell(const bool isFinalCounter) {
    string error;
    bool isRunning = true;
    bool isSuccess = false;
    bool isNewTurn = true; // biar salah ketik gak bikin log diputer pelan lagi

    while (isRunning) {
        clearTerminal();
        printQueue(Q, isNewTurn);
        isNewTurn = false;
        if (isFinalCounter) {
            cout << "!! " << enemy.name << "'s spell will finish you. Last counter! !!\n" << endl;
        }
        cout << player.name << " (You) HP: " << player.hp << " | DEF: " << player.def << " | Magic Energy: " << player.magicEnergy
             << (player.isGuarding ? " [Guard]" : "") << "\n"
             << enemy.name << " (Enemy) HP: " << enemy.hp << " | DEF: " << enemy.def << " | Magic Energy: " << enemy.magicEnergy
             << (enemy.isGuarding ? " [Guard]" : "") << "\n"
             << "\n== Pick Your Spell ==" << endl;
        const auto playerNode = findCaster(casterList, player.id);
        printMagicSpellFromCaster(playerNode);
        const uint skipOption = countCasterSpells(playerNode) + 1;
        cout << skipOption << ". Skip turn (save energy, +15% damage reduction)" << endl;
        cout << "\n0. Abort Battle" << endl;
        if (!error.empty()) {
            cout << "\n" << error << "\n" << endl;
            error.clear();
        }

        const uint selection = readUint("> Select Spell : ");

        if (selection == 0) {
            isRunning = false;
            continue;
        }

        if (selection == skipOption) {
            skipTurn(player);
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
            // Tandain di salinannya aja, spell asli punya caster gak usah diutak-atik
            MagicSpell &queued = spellQueue[spellQueueSize++];
            queued = selectedSpell->info;
            queued.isCasterEnemy = false;
            skipStreak = 0;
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
        damageReduction = (min)(DR_CAP, target.def / DR_DIVISOR + (target.isGuarding ? GUARD_DR : 0.0));
    }
    return static_cast<int>(spell.atk * (1.0 - damageReduction));
}

bool Combat::autoSelectSpell() {
    const bool isCounter = spellQueueSize > 0;
    const casterAdr node = findCaster(casterList, enemy.id);
    const uint maxHP = node->info.hp;
    const bool isLowHP = enemy.hp < maxHP * HEAL_THRESHOLD;

    const auto isUsable = [this](const MagicSpell &s) {
        return s.cost <= enemy.magicEnergy && s.proficiency <= enemy.magicProficiency;
    };

    // HP udah kegores tapi belum kritis: tabung dulu buat heal paling murah
    uint reserve = 0;
    if (!isCounter && !isLowHP && enemy.hp < maxHP && player.magicEnergy > 0) {
        for (casterSpellAdr p = node->spells; p != nullptr; p = p->next) {
            const MagicSpell &s = p->info;
            if (isUsable(s) && s.atk < 0 && (reserve == 0 || s.cost < reserve)) {
                reserve = s.cost;
            }
        }
    }

    optional<MagicSpell> killShot, attack, heal;
    for (casterSpellAdr p = node->spells; p != nullptr; p = p->next) {
        const MagicSpell &s = p->info;
        if (!isUsable(s)) {
            continue;
        }
        if (!s.isTargetEnemy) {
            // heal disimpen sebagai atk minus, jadi cari yang paling minus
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

    // Pas last counter, heal cuma dipilih kalau beneran bikin selamat dari serangan yang pending
    bool healSaves = false;
    if (isCounter && heal) {
        const long long healedHP = min<long long>(static_cast<long long>(enemy.hp) - heal->atk, maxHP);
        healSaves = healedHP > calculateDamage(spellQueue[0], enemy);
    }

    // Selamatin diri dulu, terus bunuh, terus heal pas kritis. Sisanya nyerang atau skip
    optional<MagicSpell> choice = attack;
    if (healSaves) {
        choice = heal;
    } else if (killShot) {
        choice = killShot;
    } else if (!isCounter && isLowHP && heal) {
        choice = heal;
    }

    if (choice) {
        enemy.magicEnergy -= choice->cost;
        choice->isCasterEnemy = true;
        spellQueue[spellQueueSize++] = *choice;
        skipStreak = 0;
    } else {
        skipTurn(enemy);
    }

    isPlayerTurn = !isPlayerTurn;
    return true;
}

bool Combat::resolveAttacks(const bool isCounter) {
    // Counter heal masuk duluan, baru serangannya. Jadi fatality bisa digagalin
    if (isCounter && spellQueueSize == 2 && spellQueue[1].atk < 0) {
        swap(spellQueue[0], spellQueue[1]);
    }

    for (int i = 0; i < spellQueueSize; i++) {
        const MagicSpell &spell = spellQueue[i];

        Caster &caster = spell.isCasterEnemy ? enemy : player;

        // isTargetEnemy itu dilihat dari sisi yang nge-cast
        Caster &target = spell.isTargetEnemy != spell.isCasterEnemy ? enemy : player;

        const int totalDamage = calculateDamage(spell, target);

        long long remainingHP = static_cast<long long>(target.hp) - totalDamage;
        if (totalDamage < 0) {
            // Heal gak boleh overheal
            const long long maxHP = findCaster(casterList, target.id)->info.hp;
            remainingHP = (min)(remainingHP, maxHP);
        }
        const uint finalHP = remainingHP > 0 ? static_cast<uint>(remainingHP) : 0;

        if (!isCounter && finalHP == 0) {
            return true;
        }

        // Log pake selisih HP asli, biar overkill/overheal gak kehitung
        const int hpLost = static_cast<int>(target.hp) - static_cast<int>(finalHP);
        target.hp = finalHP;

        string log = caster.name + " casted " + spell.name + "! ";

        if (totalDamage >= 0) {
            log += "Dealt " + to_string(hpLost) + " damage to ";
        } else {
            log += "Restored " + to_string(-hpLost) + " HP to ";
        }

        if (&caster != &target) { // bandingin objek, nama bisa aja kembar (mirror match)
            log += target.name + ".";
        } else {
            log += "themselves.";
        }
        enqueue(Q, log);
    }

    spellQueueSize = 0;
    enqueue(Q, "");
    return false;
}
