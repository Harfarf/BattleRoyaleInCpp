#pragma once
#include "Character.h"
class Giant: public Character
{
	protected:
		CharacterType characterType = CharacterType::Giant;

	public:
		void Attack(Character* target) override;
		void Die() override;
};

