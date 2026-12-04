#pragma once
#include "Character.h"
class Player : public Character
{
	protected:
		CharacterType characterType = CharacterType::Player;

	public:
		Player(float str, float man, int hp, float spd, float def, Weapon* weapon)
			: Character(str, man, hp, spd, def, weapon)
		{
			characterType = CharacterType::Player;
		}
		void Attack(Character* target) override;
		void Die() override;
};

