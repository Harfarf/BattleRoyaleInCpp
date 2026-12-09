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

        /// @brief Returns the singleton instance, lazily created on first call.
        /// @return Non-owning pointer; do not delete it. The instance is never freed.
        /// @note Not thread-safe; assumes single-threaded use.
        static CharacterManager* getInstance();

        /// @brief Creates a random enemy of a random race with a random name.
        /// @return Heap-allocated Character owned by the caller; must be deleted.
        /// Returns nullptr if the race cannot be resolved.
        Character* GetRandomEnemy();

        /// @brief Forwards the health change to the given character and reports blocks through the UI.
        /// @param character Target character; null is ignored.
        /// @param amount Amount to add (negative for damage).
        void ModifyCharacterHealth(Character* character, int amount);

        /// @brief Returns the name of the given character.
        /// @param character Character whose name is queried; null yields "Unknown".
        /// @return The character's name, or "Unknown" if character is null.
        std::string GetCharacterName(Character* character);
};

