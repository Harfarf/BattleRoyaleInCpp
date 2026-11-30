#include "Tiefling.h"

void Tiefling::Attack(Character* target)
{
	(*target).ModifyHealth(-GetStrength());
}

void Tiefling::Die()
{

}