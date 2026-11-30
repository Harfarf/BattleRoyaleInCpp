#pragma once
#include "Character.h"
class Tiefling: public Character
{
	protected:
		CharacterType characterType = CharacterType::Tiefling;

	public:
		void Attack(Character* target) override;
		void Die() override;
};

