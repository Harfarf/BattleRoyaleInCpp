#include "Weapon.h"

Weapon::Weapon(float damage, float durability)
	: damage(damage), durability(durability)
{}
Weapon::~Weapon(){};


float Weapon::GetDamage() {
	return this->damage;
}
