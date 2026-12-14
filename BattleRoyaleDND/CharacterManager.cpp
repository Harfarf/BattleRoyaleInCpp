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
        instance = new CharacterManager();
    }

    return instance;

}

void CharacterManager::ModifyCharacterHealth(Character* character, int amount)
{
    if (character == nullptr) return;

    bool attackPerformed = character->ModifyHealth(amount);
    if (!attackPerformed) UI::getInstance()->ShowMessage(
        "\x1b[32m" + character->GetName() + " blocked the attack!\x1b[0m\n"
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

int enemyEnumMaxID = 4;
Character* CharacterManager::GetRandomEnemy()
{
    CharacterType randomEnemy = CharacterType(rand() % enemyEnumMaxID);

    switch (randomEnemy)
    {
        case CharacterType::Dwarf:
            return new Dwarf(5.0f, 4.0f, 55, 0.8f, 6.0f, WeaponManager::getInstance()->GetRandomWeapon(), GetRandomEnemyName(CharacterType::Dwarf));

        case CharacterType::Giant:
            return new Giant(8.0f, 2.0f, 85, 0.4f, 7.0f, WeaponManager::getInstance()->GetRandomWeapon(), GetRandomEnemyName(CharacterType::Giant));

        case CharacterType::Goblin:
            return new Goblin(3.0f, 6.0f, 40, 1.5f, 2.0f, WeaponManager::getInstance()->GetRandomWeapon(), GetRandomEnemyName(CharacterType::Goblin));

        case CharacterType::Tiefling:
            return new Tiefling(4.0f, 10.0f, 50, 1.0f, 3.0f, WeaponManager::getInstance()->GetRandomWeapon(), GetRandomEnemyName(CharacterType::Tiefling));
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