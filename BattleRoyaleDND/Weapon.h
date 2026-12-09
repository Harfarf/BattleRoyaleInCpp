#pragma once
#include "Character.h"
#include "IDrawable.h"
#include <cstdlib>
#include <string>
using namespace std;
class Weapon;

enum class WeaponType
{
	Sword = 0,
	Axe = 1,
	Wand = 2,
	Staff = 3
};

class Weapon : public IDrawable
{
	private:
		friend class WeaponManager;

		float damage;

		/// @brief Reduces durability by amount, clamped at 0. Only callable by WeaponManager.
		/// @param amount Amount to subtract (positive).
		void ReduceDurability(float amount);

	protected:
		WeaponType weaponType;

		/// @brief Returns the weapon's damage, or 0 if the weapon is broken (durability <= 0).
		/// @return Effective damage.
		float GetDamage();

	public:
		float durability; // publicly writable; WeaponManager is the intended writer

		Weapon(float damage, float durability);
		virtual ~Weapon() = default;

		/// @brief Draws the weapon ASCII art through the UI.
		void DrawAscii() override;
		string GetASCII() const override
		{
			return R"(
                o==|====>
			)";
		}

		WeaponType GetWeaponType();

		/// @brief Executes the weapon's special attack.
		/// @param target Primary target; meaning depends on the weapon (may be ignored).
		/// @param attacker Character performing the attack (pays mana, receives buffs, etc.).
		/// @return true if the special attack was executed; false otherwise.
		virtual bool SpecialAttack(Character* target, Character* attacker) = 0;
};

