#pragma once
#include "Weapon.h"

class MagicalWeapon: public Weapon
{
	private:
	float manaCost = -10.0f;
	float healthDamage = -25.0f;

	public:
		using Weapon::Weapon;
		void MagicalAttack(Character* target, Character* attacker);
};