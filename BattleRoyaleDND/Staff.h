#pragma once
#include "MagicalWeapon.h"

class Staff: public MagicalWeapon
{
    private:
        void Heal(Character* character);

    protected:
        WeaponType weaponType = WeaponType::Staff;

    public:
        using MagicalWeapon::MagicalWeapon;
        void SpecialAttack(Character* target) override;
};

