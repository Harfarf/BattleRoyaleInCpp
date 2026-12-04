#pragma once
#include "Character.h"
class Giant: public Character
{
	public:
		Giant(float str, float man, int hp, float spd, float def, Weapon* weapon, CharacterType type = CharacterType::Giant)
			: Character(str, man, hp, spd, def, weapon)
		{
			characterType = type;
		}
		void Attack(Character* target) override;
		void Die() override;
};

