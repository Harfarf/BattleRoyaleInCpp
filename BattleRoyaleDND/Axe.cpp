#include "Axe.h"

void Axe::ReduceDefense(Character* character)
{
	(*character).ModifyDefense(GetDamage());
}

void Axe::SpecialAttack(Character* target)
{
	ReduceDefense(target);
}