#pragma once
#include <cstdlib>
#include "Weapon.h"

class PhysicalWeapon : public Weapon
{
	private:
		/// @brief Value between 0.0f and 1.0f
		float blockingProbability;

	public:
		PhysicalWeapon(float damage, float durability, float blockingProbability);
		bool CanBlockAttack();
};

