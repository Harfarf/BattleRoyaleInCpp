#pragma once
#include "Character.h"
class Goblin : public Character
{
	public:
		Goblin(float str, float man, int hp, float spd, float def, Weapon* weapon, CharacterType type = CharacterType::Goblin)
			: Character(str, man, hp, spd, def, weapon)
		{
			characterType = type;
		}
		void Attack(Character* target) override;
		void Die() override;
};

