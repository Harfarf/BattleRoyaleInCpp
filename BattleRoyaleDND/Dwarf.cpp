#include "Dwarf.h"

void Dwarf::Attack(Character* target)
{
	(*target).ModifyHealth(-GetStrength());
}

void Dwarf::Die()
{

}