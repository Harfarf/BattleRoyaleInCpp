#pragma once
class Weapon;


class Character
{
	private:
		float strength;
		float mana;
		int health;
		float speed;
		float defense;
		Weapon* currentWeapon;

	public:
		Character(float str, float man, int hp, float spd, float def, Weapon* weapon);
		virtual ~Character() = default;

		void ModifySpeed(float amount);
		void ModifyDefense(float amount);
		void ModifyHealth(int amount);
};

