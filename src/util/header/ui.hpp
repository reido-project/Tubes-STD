#ifndef STRUKDAT_UI_HPP
#define STRUKDAT_UI_HPP

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>

// Warna & layout buat layar combat. ASCII doang biar aman di console Windows
namespace ui {
    inline constexpr const char *RESET = "\033[0m";
    inline constexpr const char *BOLD = "\033[1m";
    inline constexpr const char *DIM = "\033[2m";
    inline constexpr const char *RED = "\033[91m";
    inline constexpr const char *GREEN = "\033[92m";
    inline constexpr const char *YELLOW = "\033[93m";
    inline constexpr const char *CYAN = "\033[96m";

    inline constexpr int WIDTH = 72;

    inline std::string paint(const std::string &color, const std::string &text) {
        return color + text + RESET;
    }

    // 280000 -> 280,000
    inline std::string num(const long long value) {
        std::string s = std::to_string(value);
        for (int i = static_cast<int>(s.size()) - 3; i > (value < 0 ? 1 : 0); i -= 3) {
            s.insert(i, ",");
        }
        return s;
    }

    // Padding dihitung dari teks polos, jadi warnai SETELAH di-pad
    inline std::string padRight(const std::string &s, const int width) {
        std::ostringstream out;
        out << std::left << std::setw(width) << s;
        return out.str();
    }

    inline std::string padLeft(const std::string &s, const int width) {
        std::ostringstream out;
        out << std::right << std::setw(width) << s;
        return out.str();
    }

    inline void title(const std::string &text, const char *color = CYAN) {
        const std::string line(WIDTH, '=');
        const int pad = (std::max)(0, (WIDTH - static_cast<int>(text.size())) / 2);
        std::cout << color << line << "\n" << BOLD << std::string(pad, ' ') << text << RESET << "\n"
                  << color << line << RESET << "\n";
    }

    inline void section(const std::string &text) {
        const int rest = (std::max)(0, WIDTH - static_cast<int>(text.size()) - 4);
        std::cout << "\n" << CYAN << "-- " << BOLD << text << RESET << CYAN << " " << std::string(rest, '-') << RESET << "\n";
    }

    inline void error(const std::string &text) {
        std::cout << "\n" << paint(RED, "[!] " + text) << "\n";
    }

    // Sisa sedikit pun tetep kelihatan 1 kotak, biar gak dikira udah mati
    inline std::string bar(const long long value, const long long max, const char *color) {
        constexpr int SIZE = 24;
        int filled = max > 0 ? static_cast<int>(value * SIZE / max) : 0;
        filled = (std::min)(SIZE, (std::max)(value > 0 ? 1 : 0, filled));
        return "[" + paint(color, std::string(filled, '#')) + paint(DIM, std::string(SIZE - filled, '-')) + "] "
               + num(value) + " / " + num(max);
    }
}

#endif //STRUKDAT_UI_HPP
