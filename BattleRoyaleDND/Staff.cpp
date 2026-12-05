#include "Staff.h"

void Staff::Heal(Character* character, Character* attacker)
{
	(*attacker).ModifyHealth(healAmount);
	(*attacker).ModifyMana(-10.0f);
}

void Staff::SpecialAttack(Character* target, Character* attacker)
{
	Heal(target, attacker);
}