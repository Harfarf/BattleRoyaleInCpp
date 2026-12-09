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

		/// @brief Returns the singleton instance, lazily created on first call.
		/// @return Non-owning pointer; do not delete it.
		/// @note Not thread-safe; assumes single-threaded use.
		static WeaponManager* getInstance();

		/// @brief Creates a random weapon of a random type.
		/// @return Heap-allocated Weapon owned by the caller; must be deleted.
		/// Returns nullptr only if the weapon type cannot be resolved.
		Weapon* GetRandomWeapon();

		/// @brief Reduces the weapon's durability; if it breaks, frees it and nulls the caller's pointer.
		/// @param weapon Weapon to wear down; may be null (no-op). Set to null if the weapon breaks.
		/// @param amount Amount to subtract (positive).
		void ReduceWeaponDurability(Weapon*& weapon, float amount);


		/// @brief Dispatches the weapon's SpecialAttack.
		/// @param weapon Weapon performing the attack; may be null (returns false).
		/// @param target Primary target; may be null (returns false). Meaning depends on the weapon.
		/// @param attacker Character performing the attack; forwarded to SpecialAttack as-is.
		/// @return true if the special attack was executed; false otherwise.
		bool TriggerSpecialAttack(Weapon* weapon, Character* target, Character* attacker);

		/// @brief Dispatches a magical attack (only for MagicalWeapon instances).
		/// @param weapon Weapon performing the attack; may be null or non-magical (returns false).
		/// @param target Target of the magical attack; may be null (returns false).
		/// @param attacker Character paying the mana cost; forwarded to MagicalAttack as-is.
		/// @return true if the magical attack was executed; false otherwise.
		bool TriggerMagicalAttack(Weapon* weapon, Character* target, Character* attacker);

		/// @brief Returns a human-readable description of the weapon's special action.
		/// @param weapon Weapon to describe; may be null (returns "None").
		/// @return Action text, or "None" if weapon is null.
		string GetWeaponActionText(Weapon* weapon);

		/// @brief Returns the weapon's display name.
		/// @param weapon Weapon to query; may be null (returns "Unknown").
		/// @return Weapon name, or "Unknown" if weapon is null.
		string GetWeaponName(Weapon* weapon);

		/// @brief Returns the weapon's effective damage (0 if broken or null).
		/// @param weapon Weapon to query; may be null (returns 0).
		/// @return Effective damage.
		float GetWeaponDamage(Weapon* weapon);	
};