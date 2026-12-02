#include "Axe.h"

void Axe::ReduceDefense(Character* character)
{
	(*character).ModifyDefense(-10); //TODO: Adjust final value
}

void Axe::SpecialAttack(Character* target)
{
	ReduceDefense(target);
}