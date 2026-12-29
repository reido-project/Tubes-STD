#ifndef STRUKDAT_CASTERMENU_HPP
#define STRUKDAT_CASTERMENU_HPP

#include "../../../magic/header/MLL.hpp"
#include "../../../caster/header/MLL.hpp"

casterAdr createCharacter(CasterList &casterList, const List &magicList);
uint deleteCharacter(CasterList &casterList);
void inputMagicType(casterAdr caster, const List &magicList);
void selectCharacterMagicType(casterAdr caster, const List &magicList);
void inputMagicSpell(casterAdr caster, typeAdr selectedType);

#endif //STRUKDAT_CASTERMENU_HPP
