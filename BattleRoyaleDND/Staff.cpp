#include "Staff.h"

void Staff::Heal(Character* character)
{
	(*character).ModifyHealth(+25);
}

void Staff::SpecialAttack(Character* target)
{
	Heal(target);
}