#pragma once
#include "Weapon.h"

class MagicalWeapon: public Weapon
{
	private:
	float manaCost = -10.0f;  // negative: consumed from the attacker
	float healthDamage = -25.0f; // negative: reduces the target's health

	public:
		using Weapon::Weapon;

		/// @brief Performs a magical attack: consumes mana from the attacker and damages the target.
		/// @param target Character receiving the damage; null is ignored.
		/// @param attacker Character paying the mana cost; null is ignored.
		/// @note No-op if the attacker does not have enough mana (a UI message is shown by HasEnoughMana).
		void MagicalAttack(Character* target, Character* attacker);
};