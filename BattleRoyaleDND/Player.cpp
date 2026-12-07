#include "Player.h"

Player::Player(float str, float man, int hp, float spd, float def, Weapon* weapon, std::string name)
    : Character(str, man, hp, spd, def, weapon, name)
{
    characterType = CharacterType::Player;
}

void Player::Attack(Character* target)
{
	Character::Attack(target);
}

void Player::DrawAscii() {
	UI::getInstance()->ShowMessage("\x1b[36m" + GetASCII() + "\x1b[0m\n");
}