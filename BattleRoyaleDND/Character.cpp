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
void Character::ModifyStrength(float amount)
{
	strength += amount;
}
void Character::ModifyMana(float amount)
{
	mana += amount;
	if (mana < 0)
	{
		mana = 0;
	}
}
void Character::ModifyHealth(int amount)
{
	health += amount;
	if (health < 0)
	{
		health = 0;
	}
}
void Character::AssignWeapon(Weapon* weapon)
{
	currentWeapon = weapon;
}



float Character::GetMana()
{
	return mana;
}
CharacterType Character::GetCharacterType()
{
	return characterType;
}



void Character::Attack(Character* target)
{
	//(*target).ModifyHealth(-20);
}

void Character::Die()
{
	
}
