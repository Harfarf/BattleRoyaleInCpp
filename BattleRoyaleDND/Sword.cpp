#include "Sword.h"

void Sword::ReduceSpeed(Character* character)
{
	(*character).ModifySpeed(-10); //TODO: Adjust final value
}

void Sword::SpecialAttack(Character* target)
{
	ReduceSpeed(target);
}