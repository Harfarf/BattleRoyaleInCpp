#include "Staff.h"

void Staff::Heal(Character* character)
{
	(*character).ModifyHealth(healAmount);
}

void Staff::SpecialAttack(Character* target)
{
	Heal(target);
}