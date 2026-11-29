#pragma once

using namespace std;

class Weapon
{
	private:
		float damage;

	public:
		float durability;

		Weapon(float damage, float durability);
		virtual ~Weapon() = default;
		float GetDamage();
};

