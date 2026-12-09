#pragma once
#include "PhysicalWeapon.h"

class Axe : public PhysicalWeapon
{
    private:
		float defenseReduction = -3.0f;

        /// @brief Applies the defense reduction to the character hit. Called from SpecialAttack.
        /// @param character Target of the reduction; must not be null.
        void ReduceDefense(Character* character);

    public:
        using PhysicalWeapon::PhysicalWeapon;
        Axe(float damage, float durability, float blockingProbability) : PhysicalWeapon(damage, durability, blockingProbability)
        {
            weaponType = WeaponType::Axe;
        }

        /// @brief Performs the axe special attack: reduces the target's defense.
        /// @param target Character receiving the attack; must not be null.
        /// @param attacker Unused by this weapon; kept for interface compatibility.
        /// @return Always true; the attack cannot fail.
        bool SpecialAttack(Character* target, Character* attacker) override;

        string GetASCII() const override
        {
            return R"(
                                    /---\
              ____                 /  *  \
             (____)===============|  <*>  |
                                   \  *  /
                                    \---/
			)";
        }
};

