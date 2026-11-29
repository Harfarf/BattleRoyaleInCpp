#include "Weapon.h"

Weapon::Weapon(float damage, float durability)
	: damage(damage), durability(durability)
{}


float Weapon::GetDamage() {
	return this->damage;
}
