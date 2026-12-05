#include "MagicalWeapon.h"

void MagicalWeapon::MagicalAttack(Character* target, Character* attacker)
{
	if ((*target).GetMana() > 0)
	{
		(*attacker).ModifyMana(manaCost);
		(*target).ModifyHealth(healthDamage);
	}
}