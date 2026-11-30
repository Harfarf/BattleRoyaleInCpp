#pragma once
#include "Character.h"
class Dwarf : public Character
{
	protected:
		CharacterType characterType = CharacterType::Dwarf;

	public:
		void Attack(Character* target) override;
		void Die() override;
};

