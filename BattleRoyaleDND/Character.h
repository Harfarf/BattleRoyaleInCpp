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
		Weapon* currentWeapon;

	protected:
		CharacterType characterType;

	public:
		Character(float str, float man, int hp, float spd, float def, Weapon* weapon, string name);
		virtual ~Character() = default;

		CharacterType GetCharacterType() const;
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
		void ModifyHealth(int amount);
		void ModifyStrength(float amount);
		void ModifyMana(float amount);
		void ModifySpeed(float amount);
		void ModifyDefense(float amount);
		void AssignWeapon(Weapon* weapon);

		int GetHealth() const;
		float GetMana() const;
		float GetStrength() const;
		float GetSpeed() const;
		float GetDefense() const;

		virtual void Attack(Character* target) = 0;
		virtual void Die() = 0;
};
		int GetHealth();
		float GetMana();
		float GetStrength();
		float GetSpeed();
		float GetDefense();
		string GetName();
		Weapon* GetCurrentWeapon();
		virtual void Attack(Character* target) = 0;
};

