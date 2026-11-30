#pragma once
#include "Weapon.h"

class WeaponManager
{
	public:
		Weapon* GetRandomWeapon();
		void ReduceWeaponDurability(Weapon* weapon, float amount);
};