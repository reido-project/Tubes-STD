//
// Created by reido on 12/5/26.
//

#include "util.hpp"

void clearTerminal() {
    cout << "\033[2J\033[H" << flush;
}
