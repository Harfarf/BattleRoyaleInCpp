#include "Axe.h"

void Axe::ReduceDefense(Character* character)
{
	(*character).ModifyDefense(defenseReduction);
}

void Axe::SpecialAttack(Character* target)
{
	ReduceDefense(target);
}