#include "Weapon.h"

Weapon::Weapon(float damage, float durability)
	: damage(damage), durability(durability)
{}


float Weapon::GetDamage() {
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

void Weapon::SpecialAttack(Character* target) {}