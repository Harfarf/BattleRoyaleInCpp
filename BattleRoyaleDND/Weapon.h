#pragma once
#include "Character.h"
#include <cstdlib>
using namespace std;

enum class WeaponType
{
	Sword = 0,
	Axe = 1,
	Wand = 2,
	Staff = 3
};

class Weapon
{
	private:
		friend class WeaponManager;

		float damage;

		void ReduceDurability(float amount);

	protected:
		WeaponType weaponType;

		float GetDamage();

	public:
		float durability;

		Weapon(float damage, float durability);
		virtual ~Weapon() = default;

		WeaponType GetWeaponType();
		virtual void SpecialAttack(Character* target, Character* attacker) = 0;
};

