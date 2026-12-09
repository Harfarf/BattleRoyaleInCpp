#pragma once
#include <cstdlib>
#include <string>
#include "IDrawable.h"
using namespace std;
class Weapon;

enum class CharacterType
{
	Dwarf = 0,
	Giant = 1,
	Goblin = 2,
	Tiefling = 3,
	Player = 4
};


class Character : public IDrawable
{
	private:
		string name;
		int health = 100;
		float strength;
		float mana;
		float speed;
		float defense;
		Weapon* currentWeapon; // owned by Character; freed in the destructor

	protected:
		CharacterType characterType;

	public:
		Character(float str, float man, int hp, float spd, float def, Weapon* weapon, string name);
		virtual ~Character();

		void DrawAscii() override;
		string GetASCII() const override
		{
			return R"(
                 O
                /|\
                / \
			)";
		}

		CharacterType GetCharacterType();
		/// @brief Applies a health change, clamped at 0. Negative amounts may be blocked by a physical weapon.
		/// @param amount Amount to add (negative for damage).
		/// @return true if the change was applied; false if a physical weapon blocked the attack.
		bool ModifyHealth(int amount);

		/// @brief Adds amount to strength, clamped at 0.
		void ModifyStrength(float amount);

		/// @brief Adds amount to mana, clamped at 0.
		void ModifyMana(float amount);

		/// @brief Checks whether the character can pay a mana cost for a special attack.
		/// @param cost Mana to be consumed; its absolute value is used.
		/// @return true if mana >= |cost|.
		/// @note Shows a "not enough mana" message through UI when returning false.
		bool HasEnoughMana(float cost);

		/// @brief Adds amount to speed, clamped at 0.
		void ModifySpeed(float amount);

		/// @brief Adds amount to defense, clamped at 0.
		void ModifyDefense(float amount);

		/// @brief Assigns the current weapon and takes ownership of it.
		/// @param weapon Weapon to equip; the previous one is not freed. May be null to unequip.
		void AssignWeapon(Weapon* weapon);
		void SetName(string newName);

		int GetHealth();
		float GetMana();
		float GetStrength();
		float GetSpeed();
		float GetDefense();
		string GetName();

		/// @return Non-owning pointer; do not delete it.
		Weapon* GetCurrentWeapon();

		/// @brief Executes an attack against another character. Specific implementation per subclass.
		/// @param target Attack target; must not be null.
		virtual void Attack(Character* target) = 0;
};

