#include "Axe.h"

void Axe::ReduceDefense(Character* character)
{
	(*character).ModifyDefense(-3.0f);
}

void Axe::SpecialAttack(Character* target)
{
	ReduceDefense(target);
}