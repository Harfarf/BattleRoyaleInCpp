#pragma once
#include "Character.h"
class Goblin : public Character
{
	protected:
		CharacterType characterType = CharacterType::Goblin;

	public:
		Goblin(float str, float man, int hp, float spd, float def, Weapon* weapon)
			: Character(str, man, hp, spd, def, weapon)
		{
			characterType = CharacterType::Goblin;
		}
		void Attack(Character* target) override;
		void Die() override;
};

