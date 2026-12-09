#pragma once
#include "Character.h"
class Tiefling: public Character
{
	public:
		Tiefling(float str, float man, int hp, float spd, float def, Weapon* weapon, string name)
			: Character(str, man, hp, spd, def, weapon, name)
		{
			characterType = CharacterType::Tiefling;
		}

		/// @brief Currently delegates to Character::Attack.
		/// @param target Attack target; must not be null.
		void Attack(Character* target) override;

		string GetASCII() const override
		{
			return R"(
                                    
                       .----.
                     .'      '.
                    /  _    _  \
                   |  (o)  (o)  |
                  /|     /\     |\
                 / |   '----'   | \
                 \/ '.        .' \/
                   ___\ \__/ /___
                 /`    \    /    `\
                /       |  |       \
			)";
		}
};

