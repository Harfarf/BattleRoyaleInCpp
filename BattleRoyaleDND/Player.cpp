#include "Player.h"
#include "UI.h"

void Player::Attack(Character* target)
{
	Character::Attack(target);
}

void Player::DrawAscii() {
	UI::getInstance()->ShowMessage("\x1b[36m" + GetASCII() + "\x1b[0m\n");
}