#pragma once
#include "MagicalWeapon.h"

class Staff: public MagicalWeapon
{
    private:
		float healAmount = 20.0f; // positive: added to the target's health
		float manaCost = -3.0f; // negative: consumed from the attacker (shadows MagicalWeapon::manaCost)

        /// @brief Heals the attacker and consumes mana from them.
        /// @param character Unused; kept for signature symmetry with MagicalAttack.
        /// @param attacker Character to heal and whose mana is consumed; must not be null.
        /// @note Precondition: attacker has enough mana (checked by SpecialAttack).
        void Heal(Character* character, Character* attacker);

    public:
        Staff(float damage, float durability) : MagicalWeapon(damage, durability)
        {
            weaponType = WeaponType::Staff;
        }

        /// @brief Staff special attack: heals the attacker instead of damaging an enemy.
        /// @param target Ignored by this weapon; kept for interface compatibility.
        /// @param attacker Character to heal and whose mana is consumed; must not be null.
        /// @return true if the heal was applied; false if the attacker had not enough mana
        /// (a UI message is shown by HasEnoughMana in that case).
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

