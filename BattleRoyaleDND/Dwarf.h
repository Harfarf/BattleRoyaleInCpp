#pragma once
#include "Character.h"
class Dwarf : public Character
{
	public:
		Dwarf(float str, float man, int hp, float spd, float def, Weapon* weapon, string name)
			: Character(str, man, hp, spd, def, weapon, name)
		{
			characterType = CharacterType::Dwarf;
		}
		void Attack(Character* target) override;
};

