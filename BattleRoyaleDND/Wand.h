#pragma once
#include "MagicalWeapon.h"

class Wand : public MagicalWeapon
{
    private:
		float strengthReduction = -3.0f;
        float manaCost = -1.0f;
        void ReduceAttack(Character* target, Character* attacker);

    public:
        Wand(float damage, float durability) : MagicalWeapon(damage, durability)
        {
            weaponType = WeaponType::Wand;
        }
        void SpecialAttack(Character* target, Character* attacker) override;

        string GetASCII() const override
        {
            return R"(
                                        *        *     *
                                       / \    *
                    O===============< * > *    *
                                       \ /    *       *
                                        *          *     *
			)";
        }
};

