#pragma once
#include "Character.h"
class Player : public Character
{
	protected:
		CharacterType characterType = CharacterType::Player;

	public:
		void Attack(Character* target) override;
		void Die() override;
};

