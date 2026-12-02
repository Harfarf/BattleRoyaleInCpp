#include "Staff.h"

void Staff::Heal(Character* character)
{
	(*character).ModifyHealth(+10); //TODO: Adjust final value
}

void Staff::SpecialAttack(Character* target)
{
	Heal(target);
}