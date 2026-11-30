#include "MagicalWeapon.h"

void MagicalWeapon::MagicalAttack(Character* character)
{
	if ((*character).GetMana() > 0)
	{
		(*character).ModifyMana(-10.0f);
		(*character).ModifyHealth(-20);
	}
}