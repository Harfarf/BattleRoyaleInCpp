#include "PhysicalWeapon.h"

PhysicalWeapon::PhysicalWeapon(float damage, float durability, float blockingProbability): Weapon(damage, durability)
{
	this->blockingProbability = blockingProbability;
};
PhysicalWeapon::~PhysicalWeapon() {};

bool PhysicalWeapon::CanBlockAttack(float blockingProbability)
{
	static random_device randomSeedGenerator;
	static mt19937 randomNumberGenerator(randomSeedGenerator());

	bernoulli_distribution distribution(blockingProbability);
	bool canBlock = distribution(randomNumberGenerator);

	return canBlock;
};