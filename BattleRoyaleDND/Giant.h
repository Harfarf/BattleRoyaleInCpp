#pragma once
#include "Character.h"
class Giant: public Character
{
	public:
		Giant(float str, float man, int hp, float spd, float def, Weapon* weapon, string name)
			: Character(str, man, hp, spd, def, weapon, name)
		{
			characterType = CharacterType::Giant;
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
                   |   ()  ()   |
                   |     /\     |
                    \  '----'  /
                  ___'.      .'___
                 /   / \____/ \   \
                |   |  |    |  |   |
                |   |  |    |  |   |
			)";
		}
};

