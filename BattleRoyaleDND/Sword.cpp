#include "Sword.h"

void Sword::ReduceSpeed(Character* character)
{
	(*character).ModifySpeed(speedReduction);
}

bool Sword::SpecialAttack(Character* target, Character* attacker)
{
	ReduceSpeed(target);
	return true;
}