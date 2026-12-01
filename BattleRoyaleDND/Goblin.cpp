#include "Goblin.h"

void Goblin::Attack(Character* target)
{
	(*target).ModifyHealth(-GetStrength()); //TODO: Adjust final value
}

void Goblin::Die()
{

}