#include "Axe.h"

void Axe::ReduceDefense(Character* character)
{
	(*character).ModifyDefense(-10);
}

void Axe::SpecialAttack(Character* target)
{
	ReduceDefense(target);
}