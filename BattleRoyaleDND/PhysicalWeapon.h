#pragma once
#include "Weapon.h"

class PhysicalWeapon : public Weapon
{
	private:
		/// @brief Block chance in the range [0.0, 1.0].
		float blockingProbability;

	public:
		PhysicalWeapon(float damage, float durability, float blockingProbability);

		/// @brief Rolls the block chance. Each call consumes one rand() value, so results vary.
		/// @return true if the attack is blocked.
		bool CanBlockAttack();
};

