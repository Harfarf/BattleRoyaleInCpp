#pragma once
#include "Character.h"
class Player : public Character
{
	public:
		Player(float str, float man, int hp, float spd, float def, Weapon* weapon, CharacterType type = CharacterType::Player)
			: Character(str, man, hp, spd, def, weapon)
		{
			characterType = type;
		}
		void Attack(Character* target) override;
		void Die() override;
};

