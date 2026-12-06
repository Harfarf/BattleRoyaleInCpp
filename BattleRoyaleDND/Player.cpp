#include "Player.h"
#include <iostream>

void Player::Attack(Character* target)
{
	Character::Attack(target);
}

void Player::DrawAscii() {
	std::cout << "\x1b[36m" << GetASCII() << "\x1b[0m\n";
}