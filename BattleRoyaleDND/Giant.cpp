#include "Giant.h"

void Giant::Attack(Character* target)
{
	(*target).ModifyHealth(-10);
}

void Giant::Die()
{

}