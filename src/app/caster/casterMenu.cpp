#include "header/casterMenu.hpp"
#include "../../util/header/audio.hpp"
#include "../../util/header/input.hpp"
#include "../../util/header/util.hpp"

#include <cctype>
#include <iostream>
#include <sstream>

using std::cin;
using std::cout;
using std::endl;
using std::ostringstream;
using std::tolower;

// Nomor di menu itu urutan tampil (mulai dari 1), bukan ID
static typeAdr getMagicTypeByIndex(const List &magicList, const int index) {
    if (index <= 0) {
        return nullptr;
    }

    int currentIdx = 1;
    typeAdr q = magicList.first;
    while (q != nullptr && currentIdx < index) {
        q = q->next;
        currentIdx++;
    }
    return q;
}

// Sama kayak di atas, tapi buat spell dalam satu type
static spellAdr getMagicSpellByIndex(typeAdr selectedType, const int index) {
    if (selectedType == nullptr || index <= 0) {
        return nullptr;
    }

    int currentIdx = 1;
    spellAdr r = selectedType->spells;
    while (r != nullptr && currentIdx < index) {
        r = r->next;
        currentIdx++;
    }
    return r;
}

// Huruf besar/kecil dianggap sama, biar "reido" gak lolos jadi kembaran "Reido"
static bool isNameTaken(const CasterList &casterList, const string &name) {
    for (casterAdr p = casterList.first; p != nullptr; p = p->next) {
        const string &other = p->info.name;
        if (other.size() != name.size()) {
            continue;
        }
        size_t i = 0;
        while (i < name.size() &&
               tolower(static_cast<unsigned char>(name[i])) == tolower(static_cast<unsigned char>(other[i]))) {
            i++;
        }
        if (i == name.size()) {
            return true;
        }
    }
    return false;
}

static string readUniqueName(const CasterList &casterList) {
    while (true) {
        string name = readNonEmptyString("Input Name: ");
        // Spasi di ujung dibuang, kalau gak "Reido " bisa lolos
        name.erase(0, name.find_first_not_of(" \t"));
        name.erase(name.find_last_not_of(" \t") + 1);

        if (name.empty()) {
            cout << "Input tidak boleh kosong." << endl;
        } else if (isNameTaken(casterList, name)) {
            cout << "Nama sudah dipakai, pilih nama lain." << endl;
        } else {
            return name;
        }
    }
}

void inputMagicType(casterAdr caster, const List &magicList) {
    if (caster == nullptr) {
        return;
    }

    string choice;
    ostringstream message; // pesan disimpen dulu, kalau langsung di-print keburu kehapus
    while (true) {
        clearTerminal();
        cout << "\n=== Pilih Magic Type ===" << endl;
        cout << "0. Finish" << endl;

        int num = 1;
        typeAdr q = magicList.first;
        while (q != nullptr) {
            cout << num << ". " << q->info.name << endl;
            q = q->next;
            num++;
        }

        cout << "\nSelected (Max " << MAX_CASTER_MAGIC_TYPES << "): ";
        if (caster->info.magicTypeCount == 0) {
            cout << "-";
        } else {
            for (uint i = 0; i < caster->info.magicTypeCount; i++) {
                typeAdr selected = findMagicType(magicList, caster->info.magicTypeIDs[i]);
                if (selected != nullptr) {
                    cout << selected->info.name;
                } else {
                    cout << "ID:" << caster->info.magicTypeIDs[i];
                }
                if (i + 1 < caster->info.magicTypeCount) {
                    cout << ", ";
                }
            }
        }
        cout << endl;

        cout << "\nTo Deselect, Input 'D' Followed By The Magic Type Number (e.g. D2)" << endl;
        if (!message.str().empty()) {
            cout << "\n" << message.str();
            message.str("");
        }
        choice = readLine("\n> Select (Select 0 to finish) : ");

        if (choice == "0") {
            if (caster->info.magicTypeCount == 0) {
                message << "Minimal harus memilih 1 Magic Type!" << endl;
            } else {
                break;
            }
        } else if (!choice.empty() && (choice[0] == 'D' || choice[0] == 'd')) {
            int idx = parsePositiveInt(choice.substr(1));
            typeAdr target = getMagicTypeByIndex(magicList, idx);
            if (target == nullptr) {
                message << "Nomor Magic Type tidak valid." << endl;
            } else if (!removeCasterMagicType(caster, target->info.id)) {
                message << target->info.name << " belum dipilih." << endl;
            } else {
                message << target->info.name << " berhasil dibatalkan." << endl;
            }
        } else {
            int idx = parsePositiveInt(choice);
            typeAdr target = getMagicTypeByIndex(magicList, idx);
            if (target == nullptr) {
                message << "Pilihan tidak valid." << endl;
            } else if (hasCasterMagicType(caster, target->info.id)) {
                message << target->info.name << " sudah dipilih." << endl;
            } else if (caster->info.magicTypeCount >= MAX_CASTER_MAGIC_TYPES) {
                message << "Maksimal hanya bisa memilih " << MAX_CASTER_MAGIC_TYPES << " Magic Type!" << endl;
            } else {
                addCasterMagicType(caster, target->info.id);
                message << target->info.name << " dipilih." << endl;
            }
        }
    }
}

void inputMagicSpell(casterAdr caster, typeAdr selectedType) {
    if (caster == nullptr || selectedType == nullptr) {
        return;
    }

    string choice;
    ostringstream message; // pesan disimpen dulu, kalau langsung di-print keburu kehapus
    while (true) {
        clearTerminal();
        cout << "\n=== Pilih Magic Spell (" << selectedType->info.name << ") ===" << endl;
        cout << "Caster Proficiency: " << caster->info.magicProficiency << endl;
        cout << "0. Return to Magic Type Selection" << endl;

        int num = 1;
        spellAdr r = selectedType->spells;
        if (r == nullptr) {
            cout << "(Belum ada spell pada Magic Type ini)" << endl;
        }
        while (r != nullptr) {
            cout << num << ". " << r->info.name << " (Proficiency: " << r->info.proficiency << ")";

            if (findCasterSpellByName(caster, r->info.name) != nullptr) {
                cout << " [Selected]";
            } else if (caster->info.magicProficiency < r->info.proficiency) {
                cout << " [Locked]";
            }
            cout << endl;

            r = r->next;
            num++;
        }

        uint totalSpells = countCasterSpells(caster);
        cout << "\nSelected " << totalSpells << " out of " << MAX_CASTER_SPELLS << ": ";
        casterSpellAdr cs = caster->spells;
        if (cs == nullptr) {
            cout << "-";
        }
        while (cs != nullptr) {
            cout << cs->info.name;
            if (cs->next != nullptr) {
                cout << ", ";
            }
            cs = cs->next;
        }
        cout << endl;

        cout << "\nTo Deselect, Input 'D' Followed By The Magic Spell Number (e.g. D2)" << endl;
        if (!message.str().empty()) {
            cout << "\n" << message.str();
            message.str("");
        }
        choice = readLine("\n> Select (Select 0 to return) : ");

        if (choice == "0") {
            break;
        } else if (!choice.empty() && (choice[0] == 'D' || choice[0] == 'd')) {
            int idx = parsePositiveInt(choice.substr(1));
            spellAdr target = getMagicSpellByIndex(selectedType, idx);
            if (target == nullptr) {
                message << "Nomor spell tidak valid." << endl;
            } else if (const auto owned = findCasterSpellByName(caster, target->info.name); owned == nullptr) {
                message << target->info.name << " belum dipilih oleh caster." << endl;
            } else {
                deleteCasterSpell(caster, owned->info.magicTypeID, owned->info.id);
                message << target->info.name << " berhasil dibatalkan." << endl;
            }
        } else {
            int idx = parsePositiveInt(choice);
            spellAdr target = getMagicSpellByIndex(selectedType, idx);
            if (target == nullptr) {
                message << "Pilihan tidak valid." << endl;
            } else if (findCasterSpellByName(caster, target->info.name) != nullptr) {
                message << target->info.name << " sudah dipilih (tidak boleh duplikat)." << endl;
            } else if (countCasterSpells(caster) >= MAX_CASTER_SPELLS) {
                message << "Kuota maksimal " << MAX_CASTER_SPELLS << " spell sudah penuh!" << endl;
            } else if (caster->info.magicProficiency < target->info.proficiency) {
                message << "Magic Proficiency tidak mencukupi untuk " << target->info.name
                     << " (Butuh: " << target->info.proficiency << ", Kamu: " << caster->info.magicProficiency << ")."
                     << endl;
            } else {
                casterSpellAdr newSpell = createCasterSpell(target->info);
                if (insertCasterSpell(caster, newSpell)) {
                    message << target->info.name << " ditambahkan ke caster." << endl;
                } else {
                    deallocateCasterSpell(newSpell);
                    message << "Gagal menambahkan spell." << endl;
                }
            }
        }
    }
}

void selectCharacterMagicType(casterAdr caster, const List &magicList) {
    if (caster == nullptr || caster->info.magicTypeCount == 0) {
        cout << "Caster belum memiliki Magic Type. Pilih Magic Type terlebih dahulu." << endl;
        return;
    }

    string choice;
    ostringstream message; // pesan disimpen dulu, kalau langsung di-print keburu kehapus
    while (true) {
        clearTerminal();
        cout << "\n=== Select Magic Type For Spells (Total Spell: " << countCasterSpells(caster) << "/"
             << MAX_CASTER_SPELLS << ") ===" << endl;
        cout << "0. Finish" << endl;

        for (uint i = 0; i < caster->info.magicTypeCount; i++) {
            typeAdr t = findMagicType(magicList, caster->info.magicTypeIDs[i]);
            cout << (i + 1) << ". ";
            if (t != nullptr) {
                cout << t->info.name << endl;
            } else {
                cout << "Magic Type ID " << caster->info.magicTypeIDs[i] << endl;
            }
        }
        cout << "R. Ubah Magic Type" << endl;

        if (!message.str().empty()) {
            cout << "\n" << message.str();
            message.str("");
        }
        choice = readLine("\n> Select (Select 0 to finish) : ");

        if (choice == "0") {
            if (countCasterSpells(caster) == 0) {
                message << "Minimal harus memilih 1 Magic Spell sebelum selesai!" << endl;
            } else {
                break;
            }
        } else if (choice == "R" || choice == "r") {
            inputMagicType(caster, magicList);
        } else {
            int idx = parsePositiveInt(choice);
            if (idx >= 1 && static_cast<uint>(idx) <= caster->info.magicTypeCount) {
                typeAdr selectedType = findMagicType(magicList, caster->info.magicTypeIDs[idx - 1]);
                if (selectedType != nullptr) {
                    inputMagicSpell(caster, selectedType);
                } else {
                    message << "Magic Type tidak ditemukan di MLL 1." << endl;
                }
            } else {
                message << "Pilihan tidak valid." << endl;
            }
        }
    }
}

casterAdr createCharacter(CasterList &casterList, const List &magicList) {
    if (magicList.first == nullptr) {
        cout << "Data Magic (MLL 1) masih kosong. Isi seeder MLL 1 terlebih dahulu." << endl;
        return nullptr;
    }

    playMusic(CREATION_MUSIC);
    clearTerminal();
    cout << "=== Create Character ===" << endl;
    const string name = readUniqueName(casterList);
    uint hp = 0;
    while (hp == 0) {
        hp = readUint("Input HP (> 0): ");
    }
    uint def = readUint("Input DEF: ");
    uint magicEnergy = readUint("Input Magic Energy: ");
    // 0 juga ditolak: semua spell ke-lock, user nyangkut di menu spell
    uint magicProficiency = readUint("Input Magic Proficiency (1-3): ");
    while (magicProficiency < 1 || magicProficiency > MAX_MAGIC_PROFICIENCY) {
        cout << "Magic Proficiency harus 1 sampai " << MAX_MAGIC_PROFICIENCY << "." << endl;
        magicProficiency = readUint("Input Magic Proficiency (1-3): ");
    }

    casterAdr newCaster = createCaster(name, hp, def, magicEnergy, magicProficiency);

    inputMagicType(newCaster, magicList);
    if (newCaster->info.magicTypeCount == 0) {
        deallocateCaster(newCaster);
        return nullptr;
    }

    selectCharacterMagicType(newCaster, magicList);
    insertCaster(casterList, newCaster);

    clearTerminal();
    cout << "Character berhasil dibuat!" << endl;
    printCasterSet(newCaster);
    cout << "\nPress [Enter] to Return..." << endl;
    cin.get();
    return newCaster;
}

uint deleteCharacter(CasterList &casterList) {
    if (casterList.first == nullptr) {
        clearTerminal();
        cout << "=== Delete Character ===" << endl;
        cout << "Belum ada caster." << endl;
        cout << "\nPress [Enter] to Return..." << endl;
        cin.get();
        return 0;
    }

    string message;
    while (true) {
        clearTerminal();
        cout << "=== Delete Character ===" << endl;
        printAllCasters(casterList);
        cout << "\n0. Cancel" << endl;

        if (!message.empty()) {
            cout << "\n" << message << endl;
            message.clear();
        }

        const uint id = readUint("\n> Input ID to Delete (0 to cancel): ");
        if (id == 0) {
            return 0;
        }

        const casterAdr target = findCaster(casterList, id);
        if (target == nullptr) {
            message = "ID caster tidak ditemukan.";
            continue;
        }

        const string deletedName = target->info.name;
        deleteCaster(casterList, id);

        clearTerminal();
        cout << "Character \"" << deletedName << "\" berhasil dihapus!" << endl;
        cout << "\nPress [Enter] to Return..." << endl;
        cin.get();
        return id;
    }
}
