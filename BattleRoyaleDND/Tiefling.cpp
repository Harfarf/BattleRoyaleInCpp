#include "Tiefling.h"

void Tiefling::Attack(Character* target)
{
	(*target).ModifyHealth(-GetStrength()); //TODO: Adjust final value
}

void Tiefling::Die()
{

}