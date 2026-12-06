#pragma once
#include "PhysicalWeapon.h"

class Sword : public PhysicalWeapon
{
    private:
		float speedReduction = -0.2f;
        void ReduceSpeed(Character* character);

    public:
        Sword(float damage, float durability, float blockingProbability) : PhysicalWeapon(damage, durability, blockingProbability)
        {
            weaponType = WeaponType::Sword;
        }
        void SpecialAttack(Character* target, Character* attacker) override;

        string GetASCII() const override
        {
            return R"( 
                         __
                  ____  |  |______________________
                 (____)=|  |______________________\
                        |__|
			)";
        }
};

