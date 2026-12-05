#pragma once
#include <string>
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

		bool TriggerSpecialAttack(Weapon* weapon, Character* target, Character* attacker);
		bool TriggerMagicalAttack(Weapon* weapon, Character* target, Character* attacker);
		string GetWeaponActionText(Weapon* weapon);
		string GetWeaponName(Weapon* weapon);
		float GetWeaponDamage(Weapon* weapon);
};