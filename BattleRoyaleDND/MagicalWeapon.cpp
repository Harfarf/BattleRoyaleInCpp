#include "MagicalWeapon.h"

void MagicalWeapon::MagicalAttack(Character* character)
{
	if ((*character).GetMana() > 0)
	{
		(*character).ModifyMana(-10.0f); //TODO: Adjust final values
		(*character).ModifyHealth(-20);
	}
}