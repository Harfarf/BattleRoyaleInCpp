#include "Staff.h"

void Staff::Heal(Character* character)
{
	(*character).ModifyHealth(GetDamage());
}

void Staff::SpecialAttack(Character* target)
{
	Heal(target);
}