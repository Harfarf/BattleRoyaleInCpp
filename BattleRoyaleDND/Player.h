#pragma once
#include "Character.h"
class Player : public Character
{
	protected:
		CharacterType characterType = CharacterType::Player;

	public:
		using Character::Character;
		void Attack(Character* target) override;
		void Die() override;
};

