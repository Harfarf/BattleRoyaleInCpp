#include "Player.h"

void Player::Attack(Character* target)
{
	(*target).ModifyHealth(-GetStrength());//TODO: define what is exactly attack
}

void Player::Die()
{

}