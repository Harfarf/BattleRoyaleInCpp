#include "Axe.h"

void Axe::ReduceDefense(Character* character)
{
	(*character).ModifyDefense(defenseReduction);
}

bool Axe::SpecialAttack(Character* target, Character* attacker)
{
	ReduceDefense(target);
	return true;
}