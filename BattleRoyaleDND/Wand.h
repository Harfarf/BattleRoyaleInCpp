#pragma once
#include "MagicalWeapon.h"

class Wand : public MagicalWeapon
{
    private:
        void SkipTurn();

    protected:
        WeaponType weaponType = WeaponType::Wand;

    public:
        using MagicalWeapon::MagicalWeapon;
        void SpecialAttack(Character* target) override;
};

