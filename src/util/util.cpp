//
// Created by reido on 12/5/26.
//

#include "header/util.hpp"

#include <cstdlib>
#include <string>

void clearTerminal() {
    // Console yang bukan terminal asli (CLion Run) ngabaiin escape code, jadi dorong layar lama pakai baris kosong
    cout << std::string(100, '\n');
#ifdef _WIN32
    std::system("cls");
#else
    cout << "\033[2J\033[3J\033[H" << flush;
#endif
}
