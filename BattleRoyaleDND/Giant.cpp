#include "Giant.h"

void Giant::Attack(Character* target)
{
	(*target).ModifyHealth(-GetStrength()); //TODO: Adjust final value
}

void Giant::Die()
{

}