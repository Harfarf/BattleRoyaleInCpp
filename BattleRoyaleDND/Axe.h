#pragma once
#include "PhysicalWeapon.h"

class Axe : public PhysicalWeapon
{
    public:
        using PhysicalWeapon::PhysicalWeapon;
        void ReduceDefense(Character* character);
};

