#include "Weapon.h"
#include "UI.h"

Weapon::Weapon(float damage, float durability)
	: damage(damage), durability(durability)
{}


float Weapon::GetDamage() {
	// Broken weapons (durability <= 0) deal no damage.
	if (durability <= 0.0f) {
		return 0.0f;
	}
	return damage;
}

void Weapon::ReduceDurability(float amount) {
    durability -= amount;

    if (durability <= 0.0f)
    {
		durability = 0.0f;
    }
}

WeaponType Weapon::GetWeaponType() {
	return weaponType;
}

void Weapon::DrawAscii()
{
	UI::getInstance()->ShowMessage("\x1b[34m" + GetASCII() + "\x1b[0m\n");
}