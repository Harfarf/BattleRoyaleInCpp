#pragma once
#include "MagicalWeapon.h"

class Staff: public MagicalWeapon
{
    public:
        using MagicalWeapon::MagicalWeapon;
        void Heal(Character* character);
};

