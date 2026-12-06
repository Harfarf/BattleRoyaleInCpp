#pragma once
using namespace std;
#include <string>
#include "Character.h"

class CharacterManager
{
    private:
        static CharacterManager* instance;
        CharacterManager() = default;
        string GetRandomEnemyName(CharacterType type);

    public:
        CharacterManager(const CharacterManager&) = delete;
        CharacterManager& operator=(const CharacterManager&) = delete;
        static CharacterManager* getInstance();
        Character* GetRandomEnemy();
        void ModifyCharacterHealth(Character*& character, int amount);
        std::string GetCharacterName(Character* character);
};

