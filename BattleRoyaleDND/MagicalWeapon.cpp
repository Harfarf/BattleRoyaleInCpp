#include "MagicalWeapon.h"

void MagicalWeapon::MagicalAttack(Character* target, Character* attacker)
{
	if ((*target).GetMana() > 0)
	{
		(*attacker).ModifyMana(manaCost); //this from the attacker not the target
		(*target).ModifyHealth(healthDamage);
	}
}