#pragma once
#include "PhysicalWeapon.h"

class Sword : public PhysicalWeapon
{
    private:
        void ReduceSpeed(Character* character);

    public:
        Sword(float damage, float durability, float blockingProbability) : PhysicalWeapon(damage, durability, blockingProbability)
        {
            weaponType = WeaponType::Sword;
        }
        void SpecialAttack(Character* target) override;
};

