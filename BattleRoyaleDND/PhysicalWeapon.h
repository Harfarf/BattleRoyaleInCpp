#pragma once
#include "Weapon.h"
#include <random>

class PhysicalWeapon : public Weapon
{
	private:
		/// @brief Value between 0.0f and 1.0f
		float blockingProbability;

	public:
		PhysicalWeapon(float damage, float durability, float blockingProbability);
		~PhysicalWeapon();
		bool CanBlockAttack();
};

