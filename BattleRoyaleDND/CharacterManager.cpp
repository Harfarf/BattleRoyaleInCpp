#include "CharacterManager.h"
#include "WeaponManager.h"
#include "UI.h"

#include "Dwarf.h"
#include "Giant.h"
#include "Goblin.h"
#include "Tiefling.h"
#include "Player.h"

string names[] =
{
    "White",
    "Dark",
    "Brave",
    "Ancient",
    "Golden",
    "Silent",
	"Cunning",
	"Fierce",
	"Reckless",
    "Mysterious",
	"Shadowy",
};

string surnames[] =
{
    "Proud",
    "Grim",
    "Wicked",
    "Humble",
    "Greedy",
    "Charming",
    "Ruthless",
    "Cheerful",
    "Grumpy",
    "Clever",
    "Fearless"
};

CharacterManager* CharacterManager::instance = nullptr;

CharacterManager* CharacterManager::getInstance()
{
    if (instance == nullptr)
    {
        // Lazy init: not thread-safe on purpose; the game is single-threaded.
        instance = new CharacterManager();
    }

    return instance;

}

void CharacterManager::ModifyCharacterHealth(Character* character, int amount)
{
    if (character == nullptr) return;

    bool attackPerformed = character->ModifyHealth(amount);
    // ModifyHealth returns false when a physical weapon blocked the hit; surface it to the player.
    if (!attackPerformed) UI::getInstance()->ShowMessage(
        "\x1b[32mAttack Blocked!\x1b[0m\n"
    );
}

string CharacterManager::GetRandomEnemyName(CharacterType type)
{
    string race;

    switch (type)
    {
    case CharacterType::Dwarf:
        race = "Dwarf";
        break;

    case CharacterType::Giant:
        race = "Giant";
        break;

    case CharacterType::Goblin:
        race = "Goblin";
        break;

    case CharacterType::Tiefling:
        race = "Tiefling";
        break;

    default:
        race = "Unknown";
        break;
    }

    string adjective = names[rand() % 11];
    string adjective2 = surnames[rand() % 11];

    return adjective + " " + adjective2 + " " + race;
}

Character* CharacterManager::GetRandomEnemy()
{
    // 4 = number of enemy races; Player is excluded on purpose.
    CharacterType randomEnemy = CharacterType(rand() % 4);

    switch (randomEnemy)
    {
        case CharacterType::Dwarf:
            return new Dwarf(12.0f, 5.0f, 130, 0.8f, 12.0f, WeaponManager::getInstance()->GetRandomWeapon(), GetRandomEnemyName(CharacterType::Dwarf));

        case CharacterType::Giant:
            return new Giant(20.0f, 3.0f, 200, 0.4f, 15.0f, WeaponManager::getInstance()->GetRandomWeapon(), GetRandomEnemyName(CharacterType::Giant));

        case CharacterType::Goblin:
            return new Goblin(8.0f, 8.0f, 90, 1.5f, 4.0f, WeaponManager::getInstance()->GetRandomWeapon(), GetRandomEnemyName(CharacterType::Goblin));

        case CharacterType::Tiefling:
            return new Tiefling(10.0f, 15.0f, 110, 1.0f, 7.0f, WeaponManager::getInstance()->GetRandomWeapon(), GetRandomEnemyName(CharacterType::Tiefling));
    }
}

string CharacterManager::GetCharacterName(Character* character)
{
	if (character == nullptr) return "Unknown";
	switch ((*character).GetCharacterType())
	{
		case CharacterType::Dwarf:
			return character->GetName();
		case CharacterType::Giant:
			return character->GetName();
		case CharacterType::Goblin:
			return character->GetName();
		case CharacterType::Tiefling:
			return character->GetName();
		case CharacterType::Player:
			return character->GetName();
		default:
			return "Unknown";
	}
}