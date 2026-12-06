#include "Axe.h"

void Axe::ReduceDefense(Character* character)
{
	(*character).ModifyDefense(defenseReduction);
}

void Axe::SpecialAttack(Character* target, Character* attacker)
{
	ReduceDefense(target);
}