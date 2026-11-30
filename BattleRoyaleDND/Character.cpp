#include "Character.h"


Character::Character(float str, float man, int hp, float spd, float def, Weapon* weapon)
	: strength(str), mana(man), health(hp), speed(spd), defense(def), currentWeapon(weapon)
{}


void Character::ModifySpeed(float amount)
{
	speed += amount;
}

void Character::ModifyDefense(float amount)
{
	defense += amount;
}

void Character::ModifyHealth(int amount)
{
	health += amount;
	if (health < 0)
	{
		health = 0;
	}
}