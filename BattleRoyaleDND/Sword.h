#pragma once
#include "PhysicalWeapon.h"

class Sword : public PhysicalWeapon
{
    private:
		float speedReduction = -0.2f; // negative: reduces the target's speed

        /// @brief Applies the speed reduction to the character hit. Called from SpecialAttack.
        /// @param character Target of the reduction; must not be null.
        void ReduceSpeed(Character* character);

    public:
        Sword(float damage, float durability, float blockingProbability) : PhysicalWeapon(damage, durability, blockingProbability)
        {
            weaponType = WeaponType::Sword;
        }

        /// @brief Sword special attack: reduces the target's speed.
        /// @param target Character receiving the attack; must not be null.
        /// @param attacker Unused by this weapon; kept for interface compatibility.
        /// @return Always true; the attack cannot fail.
        bool SpecialAttack(Character* target, Character* attacker) override;

        string GetASCII() const override
        {
            return R"( 
                         __
                  ____  |  |______________________
                 (____)=|  |______________________\
                        |__|
			)";
        }
};

