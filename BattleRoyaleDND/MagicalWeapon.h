#pragma once
#include "Weapon.h"

class MagicalWeapon: public Weapon
{
	public:
		using Weapon::Weapon;
		void MagicalAttack(Character* target);
};

