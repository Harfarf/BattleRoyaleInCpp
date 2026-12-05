#include "Sword.h"

void Sword::ReduceSpeed(Character* character)
{
	(*character).ModifySpeed(-0.2f);
}

void Sword::SpecialAttack(Character* target)
{
	ReduceSpeed(target);
}