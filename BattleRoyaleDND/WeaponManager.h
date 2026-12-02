#pragma once
#include "Weapon.h"

class WeaponManager
{
	public:
		Weapon* GetRandomWeapon();
		void ReduceWeaponDurability(Weapon*& weapon, float amount);
		void TriggerSpecialAttack(Weapon* weapon, Character* target);
		void TriggerMagicalAttack(Weapon* weapon, Character* target);
};