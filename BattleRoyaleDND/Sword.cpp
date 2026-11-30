#include "Sword.h"

void Sword::ReduceSpeed(Character* character)
{
	(*character).ModifySpeed(-10);
}

void Sword::SpecialAttack(Character* target)
{
	ReduceSpeed(target);
}