#include "Staff.h"

void Staff::Heal(Character* character, Character* attacker)
{
	(*attacker).ModifyHealth(healAmount);
	(*attacker).ModifyMana(manaCost);
}

void Staff::SpecialAttack(Character* target, Character* attacker)
{
	Heal(target, attacker);
}