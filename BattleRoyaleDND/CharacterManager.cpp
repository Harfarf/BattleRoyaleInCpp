#include "CharacterManager.h"

#include "WeaponManager.h"
#include "Dwarf.h"
#include "Giant.h"
#include "Goblin.h"
#include "Tiefling.h"
#include "Player.h"

CharacterManager* CharacterManager::instance = nullptr;

CharacterManager* CharacterManager::getInstance()
{
    if (instance == nullptr)
    {
        instance = new CharacterManager();
    }

    return instance;

}

void CharacterManager::ModifyCharacterHealth(Character*& character, int amount)
{
    if (character == nullptr) return;

    (*character).ModifyHealth(amount);

    if ((*character).GetHealth() <= 0)
    {
        (*character).Die();

        delete character;
        character = nullptr;
    }
}

Character* CharacterManager::GetRandomEnemy()
{
    CharacterType randomEnemy = CharacterType(rand() % 4);

    switch (randomEnemy)
    {
        case CharacterType::Dwarf:
		    return new Dwarf(10.0f, 5.0f, 100, 1.0f, 5.0f, WeaponManager::getInstance()->GetRandomWeapon()); //TODO: Adjust proper values randomized¿?

        case CharacterType::Giant:
		    return new Giant(20.0f, 10.0f, 150, 0.5f, 10.0f, WeaponManager::getInstance()->GetRandomWeapon());

        case CharacterType::Goblin:
            return new Goblin(20.0f, 10.0f, 150, 0.5f, 10.0f, WeaponManager::getInstance()->GetRandomWeapon());

        case CharacterType::Tiefling:
            return new Tiefling(20.0f, 10.0f, 150, 0.5f, 10.0f, WeaponManager::getInstance()->GetRandomWeapon());
    }
}

string CharacterManager::GetCharacterName(Character* character)
{
	if (character == nullptr) return "Unknown";
	switch ((*character).GetCharacterType())
	{
	case CharacterType::Dwarf:
		return "Dwarf";
	case CharacterType::Giant:
		return "Giant";
	case CharacterType::Goblin:
		return "Goblin";
	case CharacterType::Tiefling:
		return "Tiefling";
	case CharacterType::Player:
		return "Player";
	default:
		return "Unknown";
	}
}