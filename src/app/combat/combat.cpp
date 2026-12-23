//
// Created by reido on 12/5/26.
//

#include "header/combat.hpp"
#include "../../util/header/util.hpp"

#include "../../util/header/audio.hpp"
#include "../../util/header/input.hpp"
#include "../../util/header/ui.hpp"

#include <algorithm>
#include <cctype>
#include <iostream>
#include <optional>
#include <utility>

using std::cin;
using std::cout;
using std::endl;
using std::max;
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
        restoreEnergy(actor, regenOf(actor));
        tickCooldowns(isPlayerTurn);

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
            // Last counter juga dihitung turn
            tickCooldowns(isPlayerTurn);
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
    ui::title("BATTLE LOG");
    cout << "\n";
    printQueue(Q, endMusic != MENU_MUSIC);

    // Menang/kalah dilihat dari sisi player
    playMusic(endMusic);

    const bool isAborted = endMusic == MENU_MUSIC;
    const char *color = endMusic == WIN_MUSIC ? ui::GREEN : endMusic == LOSE_MUSIC ? ui::RED : ui::YELLOW;
    const string headline = endMusic == WIN_MUSIC    ? "V I C T O R Y"
                            : endMusic == LOSE_MUSIC ? "D E F E A T"
                            : endMusic == DRAW_MUSIC ? "D R A W"
                                                     : "A B O R T E D";
    cout << "\n";
    ui::title(headline, color);
    cout << "\n  " << (isAborted ? message : ui::paint(color, message)) << "\n";
    ui::section("FINAL STATUS");
    printStatus(player, false);
    cout << "\n";
    printStatus(enemy, true);
    cout << "\nPress [Enter] to Return..." << endl;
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

uint Combat::regenOf(const Caster &caster) const {
    const unsigned long long maxEnergy = findCaster(casterList, caster.id)->info.magicEnergy;
    return static_cast<uint>(maxEnergy * (REGEN_BASE_PERCENT + caster.magicProficiency) / 100);
}

void Combat::tickCooldowns(const bool isPlayer) {
    for (uint &cooldown : isPlayer ? playerCooldowns : enemyCooldowns) {
        if (cooldown > 0) {
            cooldown--;
        }
    }
}

// Label sisi di log, biar mirror match tetep kebaca
string Combat::tag(const Caster &caster) const {
    const bool isEnemy = &caster == &enemy;
    return ui::paint(isEnemy ? ui::RED : ui::GREEN, (isEnemy ? "[ENEMY] " : "[YOU]   ") + caster.name);
}

void Combat::printStatus(const Caster &caster, const bool isEnemy) const {
    const CasterInfo &base = findCaster(casterList, caster.id)->info;
    const bool isLowHP = caster.hp < base.hp * LOW_HP;
    cout << ui::paint(isEnemy ? ui::RED : ui::GREEN, string(ui::BOLD) + (isEnemy ? " ENEMY  " : " YOU    ") + caster.name)
         << "   DEF " << caster.def << (caster.isGuarding ? ui::paint(ui::CYAN, "  [GUARD]") : "") << "\n"
         << "   HP      " << ui::bar(caster.hp, base.hp, isLowHP ? ui::RED : ui::GREEN) << "\n"
         << "   Energy  " << ui::bar(caster.magicEnergy, base.magicEnergy, ui::CYAN) << "\n";
}

void Combat::skipTurn(Caster &caster) {
    caster.isGuarding = true;
    enqueue(Q, tag(caster) + " skips\n          saves energy and guards.");

    // Skip dua kali beruntun artinya dua-duanya lagi nahan, kasih regen gede
    if (++skipStreak == 2) {
        restoreEnergy(player, STALEMATE_REGEN);
        restoreEnergy(enemy, STALEMATE_REGEN);
        enqueue(Q, ui::paint(ui::CYAN, "Both sides held back! Each recovers up to " + ui::num(STALEMATE_REGEN) + " Magic Energy."));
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
        ui::title("BATTLE LOG");
        cout << "\n";
        // Cukup ~2 ronde terakhir, log lengkapnya muncul di battle result
        printQueue(Q, isNewTurn, 4);
        isNewTurn = false;

        ui::section("STATUS");
        printStatus(player, false);
        cout << "\n";
        printStatus(enemy, true);
        if (isFinalCounter) {
            cout << "\n" << ui::BOLD
                 << ui::paint(ui::RED, "!! " + enemy.name + "'s spell will finish you. Last counter! !!") << "\n";
        }

        ui::section("PICK YOUR SPELL");
        const auto playerNode = findCaster(casterList, player.id);
        printMagicSpellFromCaster(playerNode, player.magicEnergy, player.magicProficiency, playerCooldowns,
                                  showDetails);
        cout << "\n [S]  Skip turn (save energy, +15% damage reduction)\n\n"
             << " [F]  " << (showDetails ? "Hide" : "Show") << " spell descriptions\n"
             << " [Q]  Abort battle\n";
        if (!error.empty()) {
            ui::error(error);
            error.clear();
        }
        cout << "\n";

        const string input = readLine("> Select Spell : ");
        // Huruf besar/kecil sama aja
        const char command = input.size() == 1 ? static_cast<char>(std::toupper(static_cast<unsigned char>(input[0]))) : '\0';

        if (command == 'Q') {
            isRunning = false;
            continue;
        }

        if (command == 'F') {
            showDetails = !showDetails;
            continue;
        }

        if (command == 'S') {
            skipTurn(player);
            isSuccess = true;
            isRunning = false;
            continue;
        }

        // Bukan angka jadi -1, angka ngawur & 0 mental di "Invalid selection"
        const int number = parsePositiveInt(input);
        const uint selection = number > 0 ? static_cast<uint>(number) : 0;

        if (const auto selectedSpell = findMagicSpell(casterList, player.id, selection); selectedSpell == nullptr) {
            error = "Invalid selection.";
        } else if (selectedSpell->info.proficiency > player.magicProficiency) {
            error = "Your grasp of magic is too weak to invoke this spell.";
        } else if (playerCooldowns[selection - 1] > 0) {
            error = "That spell is still on cooldown.";
        } else if (selectedSpell->info.cost > player.magicEnergy) {
            error = "Not enough magic energy.";
        } else {
            player.magicEnergy -= selectedSpell->info.cost;
            // +1 karena tick jalan di awal turn: prof N = absen N turn penuh
            playerCooldowns[selection - 1] = selectedSpell->info.proficiency + 1;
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

// Bot gak pake random: tiap opsi (serang, heal, skip) dikasih skor dari kondisi kedua pihak
bool Combat::autoSelectSpell() {
    const bool isCounter = spellQueueSize > 0; // counter cuma kejadian kalau serangan pending-nya fatal
    const casterAdr node = findCaster(casterList, enemy.id);
    const CasterInfo &base = node->info;
    const CasterInfo &playerBase = findCaster(casterList, player.id)->info;

    // Intip player: damage terbesar & heal terbesar yang bisa dia keluarin giliran depan
    const uint playerRegen = isCounter ? 0 : regenOf(player);
    const uint playerEnergy = min(player.magicEnergy + playerRegen, playerBase.magicEnergy);
    Caster exposed = enemy;
    exposed.isGuarding = false;
    int threat = 0;
    int playerHeal = 0;
    uint i = 0;
    for (casterSpellAdr p = findCaster(casterList, player.id)->spells; p != nullptr; p = p->next, i++) {
        const MagicSpell &s = p->info;
        // cooldown 1 bakal jadi 0 pas giliran dia mulai
        if (playerCooldowns[i] > 1 || s.cost > playerEnergy || s.proficiency > player.magicProficiency) {
            continue;
        }
        threat = max(threat, calculateDamage(s, exposed));
        playerHeal = max(playerHeal, -s.atk);
    }

    // Spell terkuat yang dipunya (cooldown atau gak) jadi patokan "serangan bagus"
    int strongest = 1;
    for (casterSpellAdr p = node->spells; p != nullptr; p = p->next) {
        strongest = max(strongest, calculateDamage(p->info, player));
    }

    const double danger = min(1.0, 2.5 * threat / max(1.0, static_cast<double>(enemy.hp)));
    const double thrift = player.isGuarding ? 2 * BOT_THRIFT : BOT_THRIFT; // sayang spell gede kalau dia lagi guard

    // Skor skip: nabung kalau energy tipis, guard kalau terancam
    const double energyRatio = static_cast<double>(enemy.magicEnergy) / max(1u, base.magicEnergy);
    double bestScore = BOT_SAVING * (1.0 - energyRatio) + BOT_GUARD * min(1.0, static_cast<double>(threat) / max(1u, enemy.hp));
    if (skipStreak == 1) {
        // Skip sekarang = truce. Ambil kalau bot yang lebih untung dari regen gedenya
        const double myGain = min(STALEMATE_REGEN, base.magicEnergy - enemy.magicEnergy);
        const double theirGain = min(STALEMATE_REGEN, playerBase.magicEnergy - player.magicEnergy);
        bestScore += (myGain - theirGain) / STALEMATE_REGEN;
    }

    optional<uint> best, killShot, savior;
    bool killShotIsSure = false;
    MagicSpell chosen[MAX_CASTER_SPELLS];
    i = 0;
    for (casterSpellAdr p = node->spells; p != nullptr; p = p->next, i++) {
        const MagicSpell &s = p->info;
        chosen[i] = s;
        if (enemyCooldowns[i] > 0 || s.cost > enemy.magicEnergy || s.proficiency > enemy.magicProficiency) {
            continue;
        }
        const double price = static_cast<double>(s.cost) / max(1u, enemy.magicEnergy);
        double score;

        if (s.atk < 0) {
            const long long healedHP = min<long long>(static_cast<long long>(enemy.hp) - s.atk, base.hp);
            if (isCounter && healedHP > calculateDamage(spellQueue[0], enemy)) {
                savior = i;
            }
            const double effective = static_cast<double>(healedHP - enemy.hp) / -s.atk;
            score = BOT_CAUTION * danger * effective - thrift * price;
        } else {
            const int damage = calculateDamage(s, player);
            score = static_cast<double>(damage) / strongest - thrift * price;

            if (damage >= static_cast<long long>(player.hp)) {
                // "Pasti" = player gak bisa selamat walaupun counter pake heal
                const long long bestHP = min<long long>(static_cast<long long>(player.hp) + playerHeal, playerBase.hp);
                const bool isSure = damage >= bestHP;
                if (!killShot || (isSure && !killShotIsSure) ||
                    (isSure == killShotIsSure && s.cost < chosen[*killShot].cost)) {
                    killShot = i;
                    killShotIsSure = isSure;
                }
            }
        }

        // Pas counter skip gak nyelametin apa-apa, mending tetep cast
        if (score > bestScore || (isCounter && !best)) {
            bestScore = score;
            best = i;
        }
    }

    // Aturan mutlak: selamatin diri, terus bunuh. Baru liat skor
    const optional<uint> choice = savior ? savior : killShot ? killShot : best;

    if (choice) {
        MagicSpell spell = chosen[*choice];
        enemy.magicEnergy -= spell.cost;
        enemyCooldowns[*choice] = spell.proficiency + 1;
        spell.isCasterEnemy = true;
        spellQueue[spellQueueSize++] = spell;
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

        const bool isHeal = totalDamage < 0;
        const string amount = isHeal ? ui::paint(ui::GREEN, "+" + ui::num(-hpLost) + " HP")
                                     : ui::paint(ui::YELLOW, "-" + ui::num(hpLost) + " HP");
        // bandingin objek, nama bisa aja kembar (mirror match)
        const string targetName = &caster == &target ? "self" : &target == &enemy ? "enemy" : "you";
        const string log = tag(caster) + " casts " + ui::BOLD + spell.name + ui::RESET
                           + "\n          -> " + amount + " to " + targetName;
        const char *sfx = spell.atk < 0          ? HEAL_SFX
                          : spell.proficiency == 1 ? LIGHT_SFX
                          : spell.proficiency == 2 ? MEDIUM_SFX
                                                   : HEAVY_SFX;
        enqueue(Q, log, sfx);
    }

    spellQueueSize = 0;
    enqueue(Q, "");
    return false;
}
