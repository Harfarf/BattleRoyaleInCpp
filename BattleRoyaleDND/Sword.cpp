#include "Sword.h"

void Sword::ReduceSpeed(Character* character)
{
	(*character).ModifySpeed(speedReduction);
}

void Sword::SpecialAttack(Character* target, Character* attacker)
{
	ReduceSpeed(target);
}