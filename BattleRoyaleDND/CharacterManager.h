#pragma once
#include "Character.h"

class CharacterManager
{
    public:
        Character* GetRandomEnemy();
        void ModifyCharacterHealth(Character*& character, int amount);
};

