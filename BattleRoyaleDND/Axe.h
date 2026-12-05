#pragma once
#include "PhysicalWeapon.h"

class Axe : public PhysicalWeapon
{
    private:
        void ReduceDefense(Character* character);

    public:
        using PhysicalWeapon::PhysicalWeapon;
        Axe(float damage, float durability, float blockingProbability) : PhysicalWeapon(damage, durability, blockingProbability)
        {
            weaponType = WeaponType::Axe;
        }
        void SpecialAttack(Character* target) override;
};

