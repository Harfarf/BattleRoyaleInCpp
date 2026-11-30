#pragma once
#include "PhysicalWeapon.h"

class Sword : public PhysicalWeapon
{
    public:
        using PhysicalWeapon::PhysicalWeapon;
        void ReduceSpeed(Character* character);
};

