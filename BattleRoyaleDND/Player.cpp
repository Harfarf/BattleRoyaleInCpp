#include "Player.h"

Player::Player(float str, float man, int hp, float spd, float def, Weapon* weapon)
    : Character(str, man, hp, spd, def, weapon)
{
    characterType = CharacterType::Player;
}

void Player::Attack(Character* target)
{
	(*target).ModifyHealth(-GetStrength());//TODO: define what is exactly attack
}