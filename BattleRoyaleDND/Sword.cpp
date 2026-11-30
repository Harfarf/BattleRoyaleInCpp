#include "Sword.h"

void Sword::ReduceSpeed(Character* character)
{
	(*character).ModifySpeed(GetDamage());
}