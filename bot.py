#!/usr/bin/env python3
"""
Bot pemain untuk game duel Caster. Taruh di root project (sejajar CMakeLists.txt).

  python bot.py --player 1 --enemy 2       # mainkan satu duel di game asli
  python bot.py --all --quiet              # semua 25 matchup, cuma hasil akhir
  python bot.py --sim --all                # cuma simulasi, tanpa game

Data karakter, spell, dan angka balancing dibaca dari source C++.
"""
import argparse
import os
import re
import subprocess
import sys
import time
from collections import namedtuple
from pathlib import Path

ROOT = Path(__file__).resolve().parent
Spell = namedtuple("Spell", "name prof cost atk")
Char = namedtuple("Char", "name hp df energy prof spells")
# State tepat saat player diminta memilih. pending = spell mematikan musuh (last counter)
# pc/ec = sisa cooldown per spell, player & musuh
State = namedtuple("State", "php pe pg ehp ee eg streak pending pc ec")
CFG = {}


def load_data(src):
    main = (src / "main.cpp").read_text(encoding="utf-8", errors="replace")
    header = (src / "app/combat/header/combat.hpp").read_text(encoding="utf-8", errors="replace")
    for name, val in re.findall(r"const \w+ (\w+) = ([\d.]+);", header):
        CFG[name] = float(val) if "." in val else int(val)

    spells = {}
    pat = r'\{(\d+),\s*(\d+),\s*"([^"]+)",\s*"[^"]*",\s*(\d+),\s*(\d+),\s*(-?\d+)\}'
    for sid, tid, name, prof, cost, atk in re.findall(pat, main):
        spells[int(sid)] = (int(tid), Spell(name, int(prof), int(cost), int(atk)))

    chars = []
    pat = r'\{"([^"]+)",\s*(\d+),\s*(\d+),\s*(\d+),\s*(\d+),\s*\{([\d, ]+)\},\s*\{([\d, ]+)\}\}'
    for name, hp, df, energy, prof, types, ids in re.findall(pat, main):
        types = [int(x) for x in types.split(",")]
        own = []
        for sid in dict.fromkeys(int(x) for x in ids.split(",")):
            if sid in spells:
                tid, sp = spells[sid]
                # Nama kembar (Iasis) cuma masuk sekali, sama kayak game
                if tid in types and sp.prof <= int(prof) and len(own) < 11 and sp.name not in [o.name for o in own]:
                    own.append(sp)
        chars.append(Char(name, int(hp), int(df), int(energy), int(prof), tuple(own)))
    if not chars:
        sys.exit("Gagal baca data karakter dari main.cpp")
    return chars


class Duel:
    """Tiruan aturan di combat.cpp. Index 0 = player, 1 = musuh."""

    def __init__(self, player, enemy):
        self.c = (player, enemy)

    def start(self):
        p, e = self.c
        self.load(State(p.hp, p.energy, False, e.hp, e.energy, False, 0, None,
                        (0,) * len(p.spells), (0,) * len(e.spells)))
        return self.player_turn()[1]

    def load(self, s):
        self.hp, self.en, self.guard = [s.php, s.ehp], [s.pe, s.ee], [s.pg, s.eg]
        self.streak = s.streak
        self.cd = [list(s.pc), list(s.ec)]
        self.queue = [] if s.pending is None else [(s.pending, 1)]

    def save(self, pending=None):
        return State(self.hp[0], self.en[0], self.guard[0], self.hp[1], self.en[1],
                     self.guard[1], self.streak, pending, tuple(self.cd[0]), tuple(self.cd[1]))

    def regen(self, i, amount):
        self.en[i] = min(self.en[i] + amount, self.c[i].energy)

    def regen_of(self, i):
        return self.c[i].energy * (CFG["REGEN_BASE_PERCENT"] + self.c[i].prof) // 100

    def tick(self, i):
        self.cd[i] = [max(x - 1, 0) for x in self.cd[i]]

    def damage(self, spell, target):
        dr = 0.0
        if spell.atk > 0:
            dr = min(CFG["DR_CAP"], self.c[target].df / CFG["DR_DIVISOR"]
                     + (CFG["GUARD_DR"] if self.guard[target] else 0.0))
        return int(spell.atk * (1.0 - dr))

    def cast(self, i, index):
        if index is None:  # skip
            self.guard[i] = True
            self.streak += 1
            if self.streak == 2:
                self.regen(0, CFG["STALEMATE_REGEN"])
                self.regen(1, CFG["STALEMATE_REGEN"])
                self.streak = 0
        else:
            spell = self.c[i].spells[index]
            self.en[i] -= spell.cost
            self.cd[i][index] = spell.prof + 1
            self.queue.append((spell, i))
            self.streak = 0

    def resolve(self, is_counter):
        q = self.queue
        if is_counter and len(q) == 2 and q[1][0].atk < 0:
            q.reverse()
        for spell, who in q:
            target = 1 - who if spell.atk > 0 else who
            hp = self.hp[target] - self.damage(spell, target)
            if spell.atk < 0:
                hp = min(hp, self.c[target].hp)
            hp = max(hp, 0)
            if not is_counter and hp == 0:
                return True  # fatal: lawan dapat last counter
            self.hp[target] = hp
        q.clear()
        return False

    def enemy_choice(self):
        """Sama persis dengan Combat::autoSelectSpell. Return index spell atau None (skip)."""
        player, me = self.c
        counter = bool(self.queue)
        energy = min(self.en[0] + (0 if counter else self.regen_of(0)), player.energy)

        was_guarding, self.guard[1] = self.guard[1], False
        threat = heal = 0
        for i, s in enumerate(player.spells):
            if self.cd[0][i] > 1 or s.cost > energy or s.prof > player.prof:
                continue
            threat = max(threat, self.damage(s, 1))
            heal = max(heal, -s.atk)
        self.guard[1] = was_guarding

        strongest = max([1] + [self.damage(s, 0) for s in me.spells])
        danger = min(1.0, 2.5 * threat / max(1.0, self.hp[1]))
        thrift = CFG["BOT_THRIFT"] * (2 if self.guard[0] else 1)
        best_score = (CFG["BOT_SAVING"] * (1.0 - self.en[1] / max(1, me.energy))
                      + CFG["BOT_GUARD"] * min(1.0, threat / max(1, self.hp[1])))
        if self.streak == 1:
            my_gain = min(CFG["STALEMATE_REGEN"], me.energy - self.en[1])
            their_gain = min(CFG["STALEMATE_REGEN"], player.energy - self.en[0])
            best_score += (my_gain - their_gain) / CFG["STALEMATE_REGEN"]

        best = kill = savior = None
        kill_sure = False
        for i, s in enumerate(me.spells):
            if self.cd[1][i] > 0 or s.cost > self.en[1] or s.prof > me.prof:
                continue
            price = s.cost / max(1, self.en[1])
            if s.atk < 0:
                healed = min(self.hp[1] - s.atk, me.hp)
                if counter and healed > self.damage(self.queue[0][0], 1):
                    savior = i
                score = CFG["BOT_CAUTION"] * danger * ((healed - self.hp[1]) / -s.atk) - thrift * price
            else:
                damage = self.damage(s, 0)
                score = damage / strongest - thrift * price
                if damage >= self.hp[0]:
                    sure = damage >= min(self.hp[0] + heal, player.hp)
                    if (kill is None or (sure and not kill_sure)
                            or (sure == kill_sure and s.cost < me.spells[kill].cost)):
                        kill, kill_sure = i, sure
            if score > best_score or (counter and best is None):
                best_score, best = score, i

        for choice in (savior, kill, best):
            if choice is not None:
                return choice
        return None

    def legal(self, s):
        me = self.c[0]
        return [i for i, sp in enumerate(me.spells)
                if sp.cost <= s.pe and sp.prof <= me.prof and not s.pc[i]] + [None]

    def result(self):
        if self.hp[0] and self.hp[1]:
            return None
        return "draw" if not any(self.hp) else ("win" if self.hp[0] else "lose")

    def player_turn(self):
        self.guard[0] = False
        self.regen(0, self.regen_of(0))
        self.tick(0)
        return None, self.save()

    def enemy_turn(self):
        self.guard[1] = False
        self.regen(1, self.regen_of(1))
        self.tick(1)
        self.cast(1, self.enemy_choice())
        pending = self.queue[0][0] if self.queue else None
        if self.resolve(False):
            self.tick(0)  # last counter juga dihitung turn
            return None, self.save(pending)
        return self.player_turn()

    def step(self, s, action):
        """Return (hasil, state). hasil None berarti duel masih jalan."""
        self.load(s)
        self.cast(0, action)
        if s.pending is None:
            if not self.resolve(False):
                return self.enemy_turn()
            self.tick(1)
            self.cast(1, self.enemy_choice())
        self.resolve(True)
        if self.result():
            return self.result(), self.save()
        # Selamat dari counter: penyerang jalan lagi
        return self.player_turn() if s.pending is None else self.enemy_turn()


def plan(duel, start, sizes=(6, 30), depth=300, budget=20):
    """
    Beam search. State dikelompokkan per rentang HP kedua pihak supaya jalur
    "sabar" (nahan/heal dulu) tidak terbuang. Return (hasil, [(state, aksi), ...]).
    """
    p, e = duel.c

    def score(item):
        s = item[0]
        return s.pe / max(p.energy, 1) - s.ee / max(e.energy, 1), s.php - s.ehp

    def unwind(node):
        path = []
        while node:
            path.append(node[:2])
            node = node[2]
        return path[::-1]

    draw, closest, lowest = None, None, float("inf")
    for per_cell in sizes:  # coba sempit dulu, kalau gagal perlebar
        layer, seen, began = [(start, None)], {start}, time.time()
        for _ in range(depth):
            cells = {}
            for state, hist in layer:
                for a in duel.legal(state):
                    node = (state, a, hist)
                    res, new = duel.step(state, a)
                    closest = closest or node
                    if res == "win":
                        return "win", unwind(node)
                    if res == "draw":
                        draw = draw or node
                    elif res is None and new not in seen:
                        seen.add(new)
                        key = (new.php * 12 // p.hp, new.ehp * 24 // e.hp, new.pending is None)
                        cells.setdefault(key, []).append((new, node))
            layer = []
            for items in cells.values():
                items.sort(key=score, reverse=True)
                layer += items[:per_cell]
            if not layer or time.time() - began > budget:
                break
            best = min(layer, key=lambda x: x[0].ehp)
            if best[0].ehp < lowest:
                lowest, closest = best[0].ehp, best[1]
    if draw:
        return "draw", unwind(draw)
    return "belum ketemu jalan menang", unwind(closest)


def plain(text):
    """Buang kode warna ANSI."""
    return re.sub(r"\x1b\[[0-9;]*m", "", text)


def read_status(screen, tag):
    """(HP, energy, guard) dari blok STATUS. tag: YOU atau ENEMY."""
    m = re.search(rf"^ {tag} +.*?DEF \d+(.*)\n +HP +\[[#-]*\] ([\d,]+) /.*\n +Energy +\[[#-]*\] ([\d,]+) /",
                  screen, re.M)
    if not m:
        sys.exit(f"Blok status {tag} tidak terbaca. Tampilan game berubah? Layar terakhir:\n{screen}")
    return int(m[2].replace(",", "")), int(m[3].replace(",", "")), "[GUARD]" in m[1]


class Brain:
    """Ikutin state sendiri: cooldown musuh & streak skip gak kelihatan di layar."""

    def __init__(self, duel):
        self.duel, self.table = duel, {}
        self.state = duel.start()
        self.expect = self.think(self.state)

    def think(self, state):
        res, path = plan(self.duel, state)
        self.table.update(path)
        return res

    def choose(self, screen):
        s = self.state
        seen = (*read_status(screen, "YOU"), *read_status(screen, "ENEMY"), "Last counter!" in screen)
        if seen != (s.php, s.pe, s.pg, s.ehp, s.ee, s.eg, s.pending is not None):
            sys.exit(f"Simulasi gak sinkron sama game. Layar: {seen}, simulasi: {s}")
        if s not in self.table:  # rencananya habis: pikir ulang
            self.think(s)
        action = self.table[s]
        self.state = self.duel.step(s, action)[1]
        if action is None:
            return "S", "Skip"
        return str(action + 1), self.duel.c[0].spells[action].name


class Game:
    PROMPTS = (b"> Select: ", b"> Select Player: ", b"> Select Enemy: ", b"> Select Spell : ",
               b"Press [Enter] to Return...", b"Press [Enter] to Continue...")

    def __init__(self, exe):
        self.proc = subprocess.Popen([str(exe)], stdin=subprocess.PIPE,
                                     stdout=subprocess.PIPE, stderr=subprocess.DEVNULL)

    def read(self):
        buf = b""
        while not buf.rstrip(b"\r\n").endswith(self.PROMPTS):
            chunk = self.proc.stdout.read1(4096)
            if not chunk:
                sys.exit("Game tertutup tiba-tiba:\n" + buf.decode(errors="replace"))
            buf += chunk
        text = buf.decode(errors="replace").replace("\r", "")
        text = re.sub(r"\x1b\[[0-9;]*[JH]|\x0c", "", text)
        return re.sub(r"\n{3,}", "\n\n", text).strip("\n")

    def send(self, line=""):
        self.proc.stdin.write((line + "\n").encode())
        self.proc.stdin.flush()


def play(exe, chars, pid, eid, quiet, delay):
    brain = Brain(Duel(chars[pid - 1], chars[eid - 1]))
    game = Game(exe)

    def show(text):
        if not quiet:
            print(text, flush=True)

    def answer(value, note=""):
        show(f"  [BOT] {value or 'Enter'} {note}")
        time.sleep(delay)
        game.send(value)
        return game.read()

    screen = game.read()
    if "to Continue" in screen:  # peringatan audio
        screen = answer("")
    screen = answer("2")          # Combat
    for value in ("1", str(pid), "2", str(eid), "3"):
        show(screen)
        screen = answer(value)
    turns = 0
    while "> Select Spell" in screen:
        turns += 1
        if turns > 400:  # buntu: daripada muter terus, abort
            screen = answer("Q", "(Abort, kelamaan)")
            break
        show("\n" + "-" * 60 + "\n" + screen)
        number, name = brain.choose(plain(screen))
        screen = answer(number, f"({name})")
    show(screen)
    # Dibaca dari judulnya (sisi player): di mirror match nama pemenangnya ambigu
    outcome = re.search(r"^ *(V I C T O R Y|D E F E A T|D R A W|A B O R T E D)$", plain(screen), re.M)
    if not quiet and sys.stdin.isatty():  # biar hasil battle sempat dibaca
        input("\n>>> Tekan Enter buat nutup bot...")
    screen = answer("")
    screen = answer("0")          # keluar Combat Menu
    game.send("0")                # Exit
    game.proc.wait(timeout=10)
    return outcome[1].replace(" ", "") if outcome else "?"


def find_exe():
    for pattern in ("Strukdat*", "build*/**/Strukdat*", "cmake-build*/**/Strukdat*"):
        for path in ROOT.glob(pattern):
            if path.is_file() and path.suffix in ("", ".exe"):
                return path
    sys.exit("Executable Strukdat tidak ketemu. Build dulu, atau pakai --game PATH")


def main():
    ap = argparse.ArgumentParser(description="Bot pemain duel Caster")
    ap.add_argument("--player", type=int, default=1)
    ap.add_argument("--enemy", type=int, default=2)
    ap.add_argument("--all", action="store_true", help="semua matchup")
    ap.add_argument("--sim", action="store_true", help="simulasi saja, tanpa game")
    ap.add_argument("--quiet", action="store_true", help="hanya hasil akhir")
    ap.add_argument("--delay", type=float, default=0.3, help="jeda tiap input (detik)")
    ap.add_argument("--game", type=Path, help="path executable")
    ap.add_argument("--src", type=Path, default=ROOT / "src")
    args = ap.parse_args()
    os.system("")  # aktifkan warna ANSI di console Windows

    chars = load_data(args.src)
    ids = range(1, len(chars) + 1)
    if not args.all and not (args.player in ids and args.enemy in ids):
        sys.exit(f"ID karakter harus 1-{len(chars)}")
    exe = None if args.sim else (args.game.resolve() if args.game else find_exe())
    matches = [(p, e) for p in ids for e in ids] if args.all else [(args.player, args.enemy)]

    for p, e in matches:
        if args.sim:
            res, path = plan(Duel(chars[p - 1], chars[e - 1]), Duel(chars[p - 1], chars[e - 1]).start())
            out = f"{res} ({len(path)} keputusan)"
        else:
            out = play(exe, chars, p, e, args.quiet, 0 if args.quiet else args.delay)
        print(f"{p}. {chars[p - 1].name} vs {e}. {chars[e - 1].name}: {out}", flush=True)


if __name__ == "__main__":
    main()
