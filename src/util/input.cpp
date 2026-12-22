#include "header/input.hpp"

#include <climits>
#include <cstdlib>
#include <iostream>

using std::cin;
using std::cout;
using std::endl;
using std::exit;
using std::getline;

// Semua input baris lewat sini
string readLine(const string &prompt) {
    cout << prompt;
    string line;
    if (!getline(cin, line)) {
        exit(0); // stdin ditutup, jangan loop selamanya
    }
    return line;
}

// Balikin -1 kalau bukan angka bulat, atau angkanya kegedean buat int
int parsePositiveInt(const string &text) {
    if (text.empty()) {
        return -1;
    }

    int result = 0;
    for (size_t i = 0; i < text.length(); i++) {
        if (text[i] < '0' || text[i] > '9') {
            return -1;
        }
        const int digit = text[i] - '0';
        if (result > (INT_MAX - digit) / 10) {
            return -1;
        }
        result = result * 10 + digit;
    }
    return result;
}

// Nanya terus sampai user masukin angka yang bener
uint readUint(const string &prompt) {
    while (true) {
        const int value = parsePositiveInt(readLine(prompt));
        if (value >= 0) {
            return static_cast<uint>(value);
        }
        cout << "Input harus berupa angka positif (>= 0)." << endl;
    }
}

// Sama, tapi buat teks. Enter doang gak diterima
string readNonEmptyString(const string &prompt) {
    while (true) {
        string line = readLine(prompt);
        if (!line.empty()) {
            return line;
        }
        cout << "Input tidak boleh kosong." << endl;
    }
}
