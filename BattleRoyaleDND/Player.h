#pragma once
#include "Character.h"
class Player : public Character
{
	public:
		Player(float str, float man, int hp, float spd, float def, Weapon* weapon);

		Player(float str, float man, int hp, float spd, float def, Weapon* weapon, string name)
			: Character(str, man, hp, spd, def, weapon, name)
		{
			characterType = CharacterType::Player;
		}
		void Attack(Character* target) override;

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

