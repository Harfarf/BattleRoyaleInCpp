#pragma once
#include "Character.h"
class Tiefling: public Character
{
	public:
		Tiefling(float str, float man, int hp, float spd, float def, Weapon* weapon, CharacterType type = CharacterType::Tiefling)
			: Character(str, man, hp, spd, def, weapon)
		{
			characterType = type;
		}
		void Attack(Character* target) override;
		void Die() override;
};

