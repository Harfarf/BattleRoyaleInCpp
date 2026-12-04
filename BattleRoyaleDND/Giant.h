#pragma once
#include "Character.h"
class Giant: public Character
{
	protected:
		CharacterType characterType = CharacterType::Giant;

	public:
		Giant(float str, float man, int hp, float spd, float def, Weapon* weapon)
			: Character(str, man, hp, spd, def, weapon)
		{
			characterType = CharacterType::Giant;
		}
		void Attack(Character* target) override;
		void Die() override;
};

