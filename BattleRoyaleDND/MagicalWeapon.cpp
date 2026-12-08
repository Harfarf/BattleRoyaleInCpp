#include "MagicalWeapon.h"
#include "CharacterManager.h"

void MagicalWeapon::MagicalAttack(Character* target, Character* attacker)
{
	if (target == nullptr || attacker == nullptr) return;
	if (!attacker->HasEnoughMana(manaCost)) return;

	if ((*target).GetMana() > 0)
	{
		(*attacker).ModifyMana(manaCost);
		CharacterManager::getInstance()->ModifyCharacterHealth(target, healthDamage);
	}
}