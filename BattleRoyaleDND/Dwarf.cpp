#include "Dwarf.h"

void Dwarf::Attack(Character* target)
{
	(*target).ModifyHealth(-10);
}

void Dwarf::Die()
{

}