#include "Staff.h"

void Staff::Heal(Character* character)
{
	(*character).ModifyHealth(GetDamage());
}