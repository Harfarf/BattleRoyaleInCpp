#pragma once
#include "Character.h"
class Tiefling: public Character
{
	protected:
		CharacterType characterType = CharacterType::Tiefling;

	public:
		using Character::Character;
		void Attack(Character* target) override;
		void Die() override;
};

