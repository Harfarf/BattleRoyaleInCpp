#pragma once
#include "Character.h"
#include "UI.h"

class Player : public Character
{
	public:
        Player(float str, float man, int hp, float spd, float def, Weapon* weapon, std::string name = "Player");
		void Attack(Character* target) override;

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

