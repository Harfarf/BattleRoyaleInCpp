#include "Staff.h"

void Staff::Heal(Character* character)
{
	(*character).ModifyHealth(+10);
}

void Staff::SpecialAttack(Character* target)
{
	Heal(target);
}