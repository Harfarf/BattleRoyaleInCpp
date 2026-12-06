#include "Character.h"
#include "Weapon.h"
#include "PhysicalWeapon.h"
#include "WeaponManager.h"
#include <iostream>


Character::Character(float str, float man, int hp, float spd, float def, Weapon* weapon, string name)
	: strength(str), mana(man), health(hp), speed(spd), defense(def), currentWeapon(weapon), name(name)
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
    if (amount < 0 && currentWeapon != nullptr)
    {
        PhysicalWeapon* physicalWeapon = dynamic_cast<PhysicalWeapon*>(currentWeapon);

        if (physicalWeapon != nullptr && (*physicalWeapon).CanBlockAttack())
        {
            return; // Attack blocked
        }
    }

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



int Character::GetHealth() const
{
	return health;
}
float Character::GetMana() const
{
	return mana;
}
float Character::GetStrength() const
{
	return strength;
}
float Character::GetSpeed() const
{
	return speed;
}
float Character::GetDefense() const
{
	return defense;
}
CharacterType Character::GetCharacterType() const
Weapon* Character::GetCurrentWeapon()
{
	return currentWeapon;
}
CharacterType Character::GetCharacterType()
{
	return characterType;
}

string Character::GetName()
{
	return name;
}

void Character::Attack(Character* target)
{
	if (target != nullptr)
	{
		float weaponDamage = WeaponManager::getInstance()->GetWeaponDamage(GetCurrentWeapon());
		int totalDamage = weaponDamage + GetStrength();
		(*target).ModifyHealth(-totalDamage);
	}
}

void Character::DrawAscii()
{
	cout << GetASCII() << endl;
}