#pragma once
#include "MagicalWeapon.h"

class Wand : public MagicalWeapon
{
    private:
        void ReduceAttack(Character* target);

    public:
        Wand(float damage, float durability) : MagicalWeapon(damage, durability)
        {
            weaponType = WeaponType::Wand;
        }
        void SpecialAttack(Character* target) override;
};

