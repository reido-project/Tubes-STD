#include "header/casterMenu.hpp"

// Helper sederhana: mengubah string angka positif menjadi int (-1 jika tidak valid)
static int parsePositiveInt(const string &text) {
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
static uint readUint(const string &prompt) {
    int value = -1;
    string line;

    while (value < 0) {
        cout << prompt;
        getline(cin, line);
        value = parsePositiveInt(line);
        if (value < 0) {
            cout << "Input harus berupa angka positif (>= 0)." << endl;
        }
    }
    return (uint)value;
}

// Helper sederhana: membaca string yang tidak kosong
static string readNonEmptyString(const string &prompt) {
    string line;
    while (true) {
        cout << prompt;
        getline(cin, line);
        if (!line.empty()) {
            return line;
        }
        cout << "Input tidak boleh kosong." << endl;
    }
}

// Helper sederhana: mengambil node MagicType berdasarkan nomor urut tampilan (1..N)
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

// Helper sederhana: mengambil node MagicSpell berdasarkan nomor urut tampilan (1..M)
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

void inputMagicType(casterAdr caster, const List &magicList) {
    if (caster == nullptr) {
        return;
    }

    string choice;
    while (true) {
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
        cout << "\n> Select (Select 0 to finish) : ";
        getline(cin, choice);

        if (choice == "0") {
            if (caster->info.magicTypeCount == 0) {
                cout << "Minimal harus memilih 1 Magic Type!" << endl;
            } else {
                break;
            }
        } else if (!choice.empty() && (choice[0] == 'D' || choice[0] == 'd')) {
            int idx = parsePositiveInt(choice.substr(1));
            typeAdr target = getMagicTypeByIndex(magicList, idx);
            if (target == nullptr) {
                cout << "Nomor Magic Type tidak valid." << endl;
            } else if (!removeCasterMagicType(caster, target->info.id)) {
                cout << target->info.name << " belum dipilih." << endl;
            } else {
                cout << target->info.name << " berhasil dibatalkan." << endl;
            }
        } else {
            int idx = parsePositiveInt(choice);
            typeAdr target = getMagicTypeByIndex(magicList, idx);
            if (target == nullptr) {
                cout << "Pilihan tidak valid." << endl;
            } else if (hasCasterMagicType(caster, target->info.id)) {
                cout << target->info.name << " sudah dipilih." << endl;
            } else if (caster->info.magicTypeCount >= MAX_CASTER_MAGIC_TYPES) {
                cout << "Maksimal hanya bisa memilih " << MAX_CASTER_MAGIC_TYPES << " Magic Type!" << endl;
            } else {
                addCasterMagicType(caster, target->info.id);
                cout << target->info.name << " dipilih." << endl;
            }
        }
    }
}

void inputMagicSpell(casterAdr caster, typeAdr selectedType) {
    if (caster == nullptr || selectedType == nullptr) {
        return;
    }

    string choice;
    while (true) {
        cout << "\n=== Pilih Magic Spell (" << selectedType->info.name << ") ===" << endl;
        cout << "Caster Proficiency: " << caster->info.magicProficiency << endl;
        cout << "0. Return to Magic Type Selection" << endl;

        int num = 1;
        spellAdr r = selectedType->spells;
        if (r == nullptr) {
            cout << "(Belum ada spell pada Magic Type ini)" << endl;
        }
        while (r != nullptr) {
            cout << num << ". " << r->info.name
                 << " (Proficiency: " << r->info.proficiency << ")";

            if (findCasterSpell(caster, r->info.magicTypeID, r->info.id) != nullptr) {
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
        cout << "\n> Select (Select 0 to return) : ";
        getline(cin, choice);

        if (choice == "0") {
            break;
        } else if (!choice.empty() && (choice[0] == 'D' || choice[0] == 'd')) {
            int idx = parsePositiveInt(choice.substr(1));
            spellAdr target = getMagicSpellByIndex(selectedType, idx);
            if (target == nullptr) {
                cout << "Nomor spell tidak valid." << endl;
            } else if (!deleteCasterSpell(caster, target->info.magicTypeID, target->info.id)) {
                cout << target->info.name << " belum dipilih oleh caster." << endl;
            } else {
                cout << target->info.name << " berhasil dibatalkan." << endl;
            }
        } else {
            int idx = parsePositiveInt(choice);
            spellAdr target = getMagicSpellByIndex(selectedType, idx);
            if (target == nullptr) {
                cout << "Pilihan tidak valid." << endl;
            } else if (findCasterSpell(caster, target->info.magicTypeID, target->info.id) != nullptr) {
                cout << target->info.name << " sudah dipilih (tidak boleh duplikat)." << endl;
            } else if (countCasterSpells(caster) >= MAX_CASTER_SPELLS) {
                cout << "Kuota maksimal " << MAX_CASTER_SPELLS << " spell sudah penuh!" << endl;
            } else if (caster->info.magicProficiency < target->info.proficiency) {
                cout << "Magic Proficiency tidak mencukupi untuk " << target->info.name
                     << " (Butuh: " << target->info.proficiency
                     << ", Kamu: " << caster->info.magicProficiency << ")." << endl;
            } else {
                casterSpellAdr newSpell = createCasterSpell(target->info);
                if (insertCasterSpell(caster, newSpell)) {
                    cout << target->info.name << " ditambahkan ke caster." << endl;
                } else {
                    delete newSpell;
                    cout << "Gagal menambahkan spell." << endl;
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
    while (true) {
        cout << "\n=== Select Magic Type For Spells (Total Spell: "
             << countCasterSpells(caster) << "/" << MAX_CASTER_SPELLS << ") ===" << endl;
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

        cout << "\n> Select (Select 0 to finish) : ";
        getline(cin, choice);

        if (choice == "0") {
            if (countCasterSpells(caster) == 0) {
                cout << "Minimal harus memilih 1 Magic Spell sebelum selesai!" << endl;
            } else {
                break;
            }
        } else if (choice == "R" || choice == "r") {
            inputMagicType(caster, magicList);
        } else {
            int idx = parsePositiveInt(choice);
            if (idx >= 1 && (uint)idx <= caster->info.magicTypeCount) {
                typeAdr selectedType = findMagicType(magicList, caster->info.magicTypeIDs[idx - 1]);
                if (selectedType != nullptr) {
                    inputMagicSpell(caster, selectedType);
                } else {
                    cout << "Magic Type tidak ditemukan di MLL 1." << endl;
                }
            } else {
                cout << "Pilihan tidak valid." << endl;
            }
        }
    }
}

casterAdr createCharacter(CasterList &casterList, const List &magicList) {
    if (magicList.first == nullptr) {
        cout << "Data Magic (MLL 1) masih kosong. Isi seeder MLL 1 terlebih dahulu." << endl;
        return nullptr;
    }

    cout << "\n=== Create Character ===" << endl;
    string name = readNonEmptyString("Input Name: ");
    uint hp = readUint("Input HP: ");
    uint def = readUint("Input DEF: ");
    uint magicEnergy = readUint("Input Magic Energy: ");
    uint magicProficiency = readUint("Input Magic Proficiency: ");

    // side default false (player)
    casterAdr newCaster = createCaster(name, false, hp, def, magicEnergy, magicProficiency);

    inputMagicType(newCaster, magicList);
    if (newCaster->info.magicTypeCount == 0) {
        delete newCaster;
        return nullptr;
    }

    selectCharacterMagicType(newCaster, magicList);
    insertCaster(casterList, newCaster);

    cout << "\nCharacter berhasil dibuat!" << endl;
    printCasterSet(newCaster);
    return newCaster;
}
