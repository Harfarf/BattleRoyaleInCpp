#pragma once
#include "MagicalWeapon.h"

class Staff: public MagicalWeapon
{
    private:
        void Heal(Character* character);

    public:
        Staff(float damage, float durability) : MagicalWeapon(damage, durability)
        {
            weaponType = WeaponType::Staff;
        }
        void SpecialAttack(Character* target) override;
};

