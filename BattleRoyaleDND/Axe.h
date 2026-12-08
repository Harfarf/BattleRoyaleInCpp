#pragma once
#include "PhysicalWeapon.h"

class Axe : public PhysicalWeapon
{
    private:
		float defenseReduction = -3.0f;
        void ReduceDefense(Character* character);

    public:
        using PhysicalWeapon::PhysicalWeapon;
        Axe(float damage, float durability, float blockingProbability) : PhysicalWeapon(damage, durability, blockingProbability)
        {
            weaponType = WeaponType::Axe;
        }
        bool SpecialAttack(Character* target, Character* attacker) override;

        string GetASCII() const override
        {
            return R"(
                                    /---\
              ____                 /  *  \
             (____)===============|  <*>  |
                                   \  *  /
                                    \---/
			)";
        }
};

