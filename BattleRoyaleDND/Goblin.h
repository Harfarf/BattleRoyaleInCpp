#pragma once
#include "Character.h"
class Goblin : public Character
{
	protected:
		CharacterType characterType = CharacterType::Goblin;

	public:
		using Character::Character;
		void Attack(Character* target) override;
		void Die() override;
};

