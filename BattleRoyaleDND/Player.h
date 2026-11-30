#pragma once
#include "Character.h"
class Player : public Character
{
	protected:
		CharacterType characterType = CharacterType::Player;
};

