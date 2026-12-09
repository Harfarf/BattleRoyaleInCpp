#pragma once
#include "Character.h"
class Dwarf : public Character
{
	public:
		Dwarf(float str, float man, int hp, float spd, float def, Weapon* weapon, string name)
			: Character(str, man, hp, spd, def, weapon, name)
		{
			characterType = CharacterType::Dwarf;
		}

		/// @brief Currently delegates to Character::Attack.
		/// @param target Attack target; must not be null.
		void Attack(Character* target) override;

		string GetASCII() const override
		{
			return R"(
                            
                       .8888.
                     .'      '.
                    /  _    _  \
                   |  (0)  (0)  |
                   |     /\     |
                   8\  '8888'  /8
                    __.888888-.__
                  /    \8888/    \
                 |    |  88  |    |
                 |    |      |    |
			)";
		}
};

