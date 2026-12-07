#include "Staff.h"
#include "CharacterManager.h"

void Staff::Heal(Character* character, Character* attacker)
{
	CharacterManager::getInstance()->ModifyCharacterHealth(attacker, healAmount);
	(*attacker).ModifyMana(manaCost);
}

void Staff::SpecialAttack(Character* target, Character* attacker)
{
	Heal(target, attacker);
}