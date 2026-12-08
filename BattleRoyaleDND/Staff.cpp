#include "Staff.h"
#include "CharacterManager.h"

void Staff::Heal(Character* character, Character* attacker)
{
	CharacterManager::getInstance()->ModifyCharacterHealth(attacker, healAmount);
	(*attacker).ModifyMana(manaCost);
}

bool Staff::SpecialAttack(Character* target, Character* attacker)
{
	if (attacker == nullptr || !attacker->HasEnoughMana(manaCost)) return false;
	Heal(target, attacker);
	return true;
}