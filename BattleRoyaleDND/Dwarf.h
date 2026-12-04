#pragma once
#include "Character.h"
class Dwarf : public Character
{
	protected:
		CharacterType characterType = CharacterType::Dwarf;

	public:
		Dwarf(float str, float man, int hp, float spd, float def, Weapon* weapon)
			: Character(str, man, hp, spd, def, weapon)
		{
			characterType = CharacterType::Dwarf;
		}
		void Attack(Character* target) override;
		void Die() override;
};

