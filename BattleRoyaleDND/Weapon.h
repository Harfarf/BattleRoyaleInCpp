#pragma once
#include "Character.h"
#include "IDrawable.h"
#include <cstdlib>
#include <string>
using namespace std;
class Weapon;

enum class WeaponType
{
	Sword = 0,
	Axe = 1,
	Wand = 2,
	Staff = 3
};

class Weapon : public IDrawable
{
	private:
		friend class WeaponManager;

		float damage;

		void ReduceDurability(float amount);

	protected:
		WeaponType weaponType;

		float GetDamage();

	public:
		float durability;

		Weapon(float damage, float durability);
		virtual ~Weapon() = default;

		void DrawAscii() override;
		string GetASCII() const override
		{
			return R"(
                o==|====>
			)";
		}

		WeaponType GetWeaponType();
		virtual bool SpecialAttack(Character* target, Character* attacker) = 0;
};

