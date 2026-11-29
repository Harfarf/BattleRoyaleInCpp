#pragma once
#include "Weapon.h"

class MagicalWeapon: public Weapon
{
	private:
		void MagicalAttack();

	public:
		using Weapon::Weapon;
};

