#include "Wand.h"

void Wand::ReduceAttack(Character* target, Character* attacker)
{
	target->ModifyStrength(strengthReduction);
	(*attacker).ModifyMana(manaCost);
}

bool Wand::SpecialAttack(Character* target, Character* attacker)
{
	if (attacker == nullptr || target == nullptr || !attacker->HasEnoughMana(manaCost)) return false;
	ReduceAttack(target, attacker);
	return true;
}