#include "Sword.h"

void Sword::ReduceSpeed(Character* character)
{
	(*character).ModifySpeed(GetDamage());
}

void Sword::SpecialAttack(Character* target)
{
	ReduceSpeed(target);
}