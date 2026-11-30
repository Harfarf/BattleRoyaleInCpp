#include "PhysicalWeapon.h"

PhysicalWeapon::PhysicalWeapon(float damage, float durability, float blockingProbability)
	: Weapon(damage, durability)
	, blockingProbability(blockingProbability)
{}


bool PhysicalWeapon::CanBlockAttack()
{
	double randomValue = (double)rand() / RAND_MAX;
	bool canBlock = randomValue < blockingProbability;

	return canBlock;
}