#pragma once
#include "MagicalWeapon.h"

class Wand : public MagicalWeapon
{
    public:
        using MagicalWeapon::MagicalWeapon;
        void SkipTurn();
};

