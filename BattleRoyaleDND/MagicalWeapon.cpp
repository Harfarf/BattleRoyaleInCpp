#include "MagicalWeapon.h"
#include "CharacterManager.h"

void MagicalWeapon::MagicalAttack(Character* target, Character* attacker)
{
	if (target == nullptr || attacker == nullptr) return;
	if (!attacker->HasEnoughMana(manaCost)) return;

	(*attacker).ModifyMana(manaCost);
	CharacterManager::getInstance()->ModifyCharacterHealth(target, healthDamage);
}