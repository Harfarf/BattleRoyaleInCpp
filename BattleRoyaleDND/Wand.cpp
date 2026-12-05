#include "Wand.h"

void Wand::ReduceAttack(Character* target)
{
	target->ModifyStrength(-5); // Reduce the target's strength by 5 points
}

void Wand::SpecialAttack(Character* target)
{
	ReduceAttack(target);
}