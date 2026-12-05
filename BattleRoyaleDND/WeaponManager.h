#pragma once
#include "Weapon.h"

class WeaponManager
{
	private:
		static WeaponManager* instance;
		WeaponManager() = default;

	public:
		WeaponManager(const WeaponManager&) = delete;
		WeaponManager& operator=(const WeaponManager&) = delete;
		static WeaponManager* getInstance();
		Weapon* GetRandomWeapon();
		void ReduceWeaponDurability(Weapon*& weapon, float amount);
		void TriggerSpecialAttack(Weapon* weapon, Character* target);
		void TriggerMagicalAttack(Weapon* weapon, Character* target);
		std::string GetWeaponName(Weapon* weapon);
};