#pragma once
#include "MagicalWeapon.h"

class Wand : public MagicalWeapon
{
    private:
        void ReduceAttack(Character* target);

    protected:
        WeaponType weaponType = WeaponType::Wand;

    public:
        using MagicalWeapon::MagicalWeapon;
        void SpecialAttack(Character* target) override;
};

