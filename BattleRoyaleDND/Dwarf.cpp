#include "Dwarf.h"

void Dwarf::Attack(Character* target)
{
	(*target).ModifyHealth(-GetStrength()); //TODO: Adjust final value
}