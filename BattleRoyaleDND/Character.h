#pragma once
class Weapon;

enum class CharacterType
{
	Dwarf = 0,
	Giant = 1,
	Goblin = 2,
	Tiefling = 3,
	Player = 4
};


class Character
{
	private:
		int health = 100;
		float strength;
		float mana;
		float speed;
		float defense;
		Weapon* currentWeapon;

	protected:
		CharacterType characterType;

	public:
		Character(float str, float man, int hp, float spd, float def, Weapon* weapon);
		virtual ~Character() = default;

		CharacterType GetCharacterType();
		void ModifySpeed(float amount);
		void ModifyDefense(float amount);
		void ModifyHealth(int amount);
		void ModifyMana(float amount);
		float GetMana();
		virtual void Attack(Character* target);
		virtual void Die();
};

