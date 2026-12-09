#pragma once
#include "MagicalWeapon.h"

class Staff: public MagicalWeapon
{
    private:
		float healAmount = 20.0f;
		float manaCost = -3.0f;
        void Heal(Character* character, Character* attacker);

    public:
        Staff(float damage, float durability) : MagicalWeapon(damage, durability)
        {
            weaponType = WeaponType::Staff;
        }
        bool SpecialAttack(Character* target, Character* attacker) override;

        string GetASCII() const override
        {
            return R"(
                                                     .---.
                 ___________________________________/  _  \
                (_____________________________________/ \__)
			)";
        }
};

