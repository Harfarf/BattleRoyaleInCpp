#include "Goblin.h"

void Goblin::Attack(Character* target)
{
	(*target).ModifyHealth(-GetStrength());
}

void Goblin::Die()
{

}