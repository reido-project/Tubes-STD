#!/usr/bin/env python3
"""
Bot pasrah: selalu spell damage terkecil, tidak pernah heal,
skip hanya kalau tidak ada serangan yang bisa dipakai. Butuh bot.py di folder yang sama.

  python bot_kalah.py --player 1 --enemy 2
  python bot_kalah.py --all --quiet
"""
import re
import sys

import bot


class Pasrah:
    def __init__(self, duel):
        pass

    def choose(self, screen):
        # Cuma baris DMG tanpa keterangan di belakang (cooldown / no energy), jadi heal gak pernah kepilih
        rows = re.findall(r"^ *(\d+)  (.+?) +[\d,]+  DMG +([\d,]+) +\d$", bot.plain(screen), re.M)
        if not rows:
            return "S", "Skip"
        number, name, _ = min(rows, key=lambda r: int(r[2].replace(",", "")))
        return number, name


if __name__ == "__main__":
    if "--sim" in sys.argv:
        sys.exit("--sim tidak didukung di bot_kalah.py")
    bot.Brain = Pasrah
    bot.main()
