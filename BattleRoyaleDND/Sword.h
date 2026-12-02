#pragma once
#include "PhysicalWeapon.h"

class Sword : public PhysicalWeapon
{
    private:
        void ReduceSpeed(Character* character);

    protected:
        WeaponType weaponType = WeaponType::Sword;

    public:
        using PhysicalWeapon::PhysicalWeapon;
        void SpecialAttack(Character* target) override;
};

