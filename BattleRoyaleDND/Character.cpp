#include "Character.h"
#include "CharacterManager.h"
#include "Weapon.h"
#include "PhysicalWeapon.h"
#include "WeaponManager.h"
#include "UI.h"


Character::Character(float str, float man, int hp, float spd, float def, Weapon* weapon, string name)
	: strength(str), mana(man), health(hp), speed(spd), defense(def), currentWeapon(weapon), name(name)
{
}

Character::~Character()
{
	// Character owns currentWeapon and is responsible for freeing it.
	delete currentWeapon;
	currentWeapon = nullptr;
}


void Character::ModifySpeed(float amount)
{
	speed += amount;
	if (speed < 0) speed = 0;
}
void Character::ModifyDefense(float amount)
{
	defense += amount;
	if (defense < 0) defense = 0;
}
void Character::ModifyStrength(float amount)
{
	strength += amount;
	if (strength < 0) strength = 0;
}
void Character::ModifyMana(float amount)
{
	mana += amount;
	if (mana < 0) mana = 0;
}
bool Character::HasEnoughMana(float cost)
{
	// Normalize the sign so a negative cost cannot produce a false positive.
	float needed = cost < 0.0f ? -cost : cost;
	if (mana >= needed) return true;

	UI::getInstance()->ShowMessage("\x1b[38;5;208m" + name + " has no enough mana!\x1b[0m\n");
	return false;
}
bool Character::ModifyHealth(int amount)
{
	if (amount < 0 && currentWeapon != nullptr)
	{
		PhysicalWeapon* physicalWeapon = dynamic_cast<PhysicalWeapon*>(currentWeapon);

		// Only physical weapons can block, and only when their probability roll succeeds.
		if (physicalWeapon != nullptr && (*physicalWeapon).CanBlockAttack())
		{
			return false; // Attack blocked: no damage applied.
		}
	}

	health += amount;

	if (health < 0) health = 0;
	return true;
}
void Character::AssignWeapon(Weapon* weapon)
{
	currentWeapon = weapon;
}

void Character::SetName(string newName)
{
	name = newName;
}



int Character::GetHealth()
{
	return health;
}
float Character::GetMana()
{
	return mana;
}
float Character::GetStrength()
{
	return strength;
}
float Character::GetSpeed()
{
	return speed;
}
float Character::GetDefense()
{
	return defense;
}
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
		CharacterManager::getInstance()->ModifyCharacterHealth(target, -totalDamage);
	}
}

void Character::DrawAscii()
{
	UI::getInstance()->ShowMessage("\x1b[33m" + GetASCII() + "\x1b[0m\n");
}