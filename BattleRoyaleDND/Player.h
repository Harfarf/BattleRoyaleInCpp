#pragma once
#include "Character.h"
class Player : public Character
{
	public:
		Player(float str, float man, int hp, float spd, float def, Weapon* weapon);

		void Attack(Character* target) override;
		void Die() override;
};

