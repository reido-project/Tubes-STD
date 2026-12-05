//
// Created by reido on 11/28/26.
//

#ifndef STRUKDAT_COMBATMENU_HPP
#define STRUKDAT_COMBATMENU_HPP

#include <iostream>

using std::cout;
using std::cin;
using std::endl;

class CombatMenu {
private:
    typedef unsigned int uint;
    // field address first MLL caster <-> spell di sini.
    uint playerID = 0;
    uint enemyID = 0;

public:
    CombatMenu();
    ~CombatMenu();

    void showCombatMenu();
};


#endif //STRUKDAT_COMBATMENU_HPP
