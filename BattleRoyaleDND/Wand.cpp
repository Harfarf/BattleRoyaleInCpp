#include "Wand.h"

void Wand::ReduceAttack(Character* target)
{
	target->ModifyStrength(-3.0f);
}

void Wand::SpecialAttack(Character* target)
{
	ReduceAttack(target);
}