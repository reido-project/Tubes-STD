//
// Created by reido on 12/5/26.
//

#include "header/util.hpp"

#include <cstdlib>
#include <string>

using std::string;
#ifdef _WIN32
using std::system;
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#endif

void enableColors() {
#ifdef _WIN32
    const HANDLE out = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    if (GetConsoleMode(out, &mode)) {
        SetConsoleMode(out, mode | 0x0004); // ENABLE_VIRTUAL_TERMINAL_PROCESSING
    }
#endif
}

void clearTerminal() {
    // Console yang bukan terminal asli (CLion Run) ngabaiin escape code, jadi dorong layar lama pakai baris kosong
    cout << string(100, '\n');
#ifdef _WIN32
    system("cls");
#else
    cout << "\033[2J\033[3J\033[H" << flush;
#endif
}
