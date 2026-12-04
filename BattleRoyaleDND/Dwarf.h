#pragma once
#include "Character.h"
class Dwarf : public Character
{
	public:
		Dwarf(float str, float man, int hp, float spd, float def, Weapon* weapon, CharacterType type = CharacterType::Dwarf)
			: Character(str, man, hp, spd, def, weapon)
		{
			characterType = type;
		}
		void Attack(Character* target) override;
		void Die() override;
};

