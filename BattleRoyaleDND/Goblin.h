#pragma once
#include "Character.h"
class Goblin : public Character
{
	protected:
		CharacterType characterType = CharacterType::Goblin;

	public:
		void Attack(Character* target) override;
		void Die() override;
};

