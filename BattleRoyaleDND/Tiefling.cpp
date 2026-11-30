#include "Tiefling.h"

void Tiefling::Attack(Character* target)
{
	(*target).ModifyHealth(-10);
}

void Tiefling::Die()
{

}