#pragma once
#include <String>
#include "Character.h"

class CharacterManager
{
    public:
        Character* GetRandomEnemy();
        void ModifyCharacterHealth(Character*& character, int amount);
        string GetCharacterName(Character* character);
};

