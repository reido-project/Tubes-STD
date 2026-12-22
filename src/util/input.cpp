#include "header/input.hpp"

#include <cstdlib>
#include <iostream>

using std::cin;
using std::cout;
using std::endl;

// Helper sederhana: mengubah string angka positif menjadi int (-1 jika tidak valid)
int parsePositiveInt(const string &text) {
    if (text.empty()) {
        return -1;
    }

    int result = 0;
    for (size_t i = 0; i < text.length(); i++) {
        if (text[i] < '0' || text[i] > '9') {
            return -1;
        }
        result = result * 10 + (text[i] - '0');
    }
    return result;
}

// Helper sederhana: membaca angka uint yang valid dari cin
uint readUint(const string &prompt) {
    int value = -1;
    string line;

    while (value < 0) {
        cout << prompt;
        if (!getline(cin, line)) {
            std::exit(0); // input ditutup, jangan loop selamanya
        }
        value = parsePositiveInt(line);
        if (value < 0) {
            cout << "Input harus berupa angka positif (>= 0)." << endl;
        }
    }
    return static_cast<uint>(value);
}

// Helper sederhana: membaca string yang tidak kosong
string readNonEmptyString(const string &prompt) {
    string line;
    while (true) {
        cout << prompt;
        if (!getline(cin, line)) {
            std::exit(0);
        }
        if (!line.empty()) {
            return line;
        }
        cout << "Input tidak boleh kosong." << endl;
    }
}
