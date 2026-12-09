#pragma once
#include "MagicalWeapon.h"

class Wand : public MagicalWeapon
{
    private:
		float strengthReduction = -3.0f; // negative: reduces the target's strength
        float manaCost = -1.0f;  // negative: consumed from the attacker (shadows MagicalWeapon::manaCost)

        /// @brief Applies the strength reduction to the target and consumes mana from the attacker.
        /// @param target Character receiving the reduction; must not be null.
        /// @param attacker Character paying the mana cost; must not be null.
        /// @note Precondition: the attacker has enough mana (checked by SpecialAttack).
        void ReduceAttack(Character* target, Character* attacker);

    public:
        Wand(float damage, float durability) : MagicalWeapon(damage, durability)
        {
            weaponType = WeaponType::Wand;
        }

        /// @brief Wand special attack: reduces the target's strength and consumes mana from the attacker.
        /// @param target Character receiving the attack; null returns false.
        /// @param attacker Character paying the mana cost; null returns false.
        /// @return true if the debuff was applied; false if target/attacker is null or the
        /// attacker had not enough mana (a UI message is shown by HasEnoughMana in that case).
        bool SpecialAttack(Character* target, Character* attacker) override;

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

