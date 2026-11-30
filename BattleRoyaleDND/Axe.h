#pragma once
#include "PhysicalWeapon.h"

class Axe : public PhysicalWeapon
{
    private:
        void ReduceDefense(Character* character);

    protected:
        WeaponType weaponType = WeaponType::Axe;

    public:
        using PhysicalWeapon::PhysicalWeapon;
        void SpecialAttack(Character* target) override;
};

