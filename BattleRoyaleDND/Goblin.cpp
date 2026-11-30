#include "Goblin.h"

void Goblin::Attack(Character* target)
{
	(*target).ModifyHealth(-10);
}

void Goblin::Die()
{

}