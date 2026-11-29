#include "PhysicalWeapon.h"

PhysicalWeapon::PhysicalWeapon(float damage, float durability, float blockingProbability)
	: Weapon(damage, durability)
	, blockingProbability(blockingProbability)
{}
PhysicalWeapon::~PhysicalWeapon() {}


bool PhysicalWeapon::CanBlockAttack()
{
	static random_device randomSeedGenerator;
	static mt19937 randomNumberGenerator(randomSeedGenerator());

	bernoulli_distribution distribution(blockingProbability);
	bool canBlock = distribution(randomNumberGenerator);

	return canBlock;
}