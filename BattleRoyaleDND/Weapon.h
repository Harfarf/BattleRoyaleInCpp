#pragma once
#include "Character.h"
using namespace std;

class Weapon
{
	private:
		friend class WeaponManager;

		float damage;

		void ReduceDurability(float amount);

	protected:
		float GetDamage();

	public:
		float durability;

		Weapon(float damage, float durability);
		virtual ~Weapon() = default;
};

