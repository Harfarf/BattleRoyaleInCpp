#include "Wand.h"

void Wand::ReduceAttack(Character* target)
{
	target->ModifyStrength(strengthReduction);
}

void Wand::SpecialAttack(Character* target)
{
	ReduceAttack(target);
}