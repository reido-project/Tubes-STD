//
// Created by reido on 11/28/26.
//

#ifndef STRUKDAT_COMBATMENU_HPP
#define STRUKDAT_COMBATMENU_HPP

#include <iostream>
#include "../../../caster/header/MLL.hpp"

using std::cin;
using std::cout;
using std::endl;
using std::string;

class CombatMenu {
private:
    CasterList &casterList;
    uint playerID = 0;
    uint enemyID = 0;

public:
    explicit CombatMenu(CasterList &casterList);
    ~CombatMenu() = default;

    void showCombatMenu();
    void selectPlayer();
    void selectEnemy();
    void startBattle() const;
};

#endif //STRUKDAT_COMBATMENU_HPP
