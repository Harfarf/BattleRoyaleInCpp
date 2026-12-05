#include "Wand.h"

void Wand::ReduceAttack(Character* target, Character* attacker)
{
	target->ModifyStrength(strengthReduction);
	(*attacker).ModifyMana(manaCost);
}

void Wand::SpecialAttack(Character* target, Character* attacker)
{
	ReduceAttack(target, attacker);
}