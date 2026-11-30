#pragma once
class Character
{
	private:
		float strength;
		float mana;
		int health;
		float speed;
		float defense;
		Weapon currentWeapon;

	public:
		Character(float str, float man, int hp, float spd, float def, Weapon weapon);
		virtual ~Character() = default;

		float ModifySpeed(float amount);
		float ModifyDefense(float amount);
		int ModifyHealth(int amount);
};

