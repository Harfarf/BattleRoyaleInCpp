#pragma once
#include "Character.h"
#include "UI.h"

class Player : public Character
{
	public:
        Player(float str, float man, int hp, float spd, float def, Weapon* weapon, std::string name = "Player");

        /// @brief Currently delegates to Character::Attack.
        /// @param target Attack target; must not be null.
		void Attack(Character* target) override;

        /// @brief Draws the player ASCII art in cyan through the UI.
        void DrawAscii() override;
		string GetASCII() const override
		{
			return R"(
                                   
                      .vvvvvv.
                     /  _  _  \
                    |  --  --  |
                   (|    ..    |)
                     \  \__/  /
                   ___'-.  .-'___
                 /`    \ \/ /    `\
                /       |  |       \
			)";
		}
};

