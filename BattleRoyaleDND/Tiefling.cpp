#include "Tiefling.h"

void Character::Attack(Character* target)
{
	(*target).ModifyHealth(-10);
}

void Character::Die()
{

}