#pragma once
#include "Character.h"
class Tiefling: public Character
{
	protected:
		CharacterType characterType = CharacterType::Tiefling;

	public:
		Tiefling(float str, float man, int hp, float spd, float def, Weapon* weapon)
			: Character(str, man, hp, spd, def, weapon)
		{
			characterType = CharacterType::Tiefling;
		}
		void Attack(Character* target) override;
		void Die() override;
};

