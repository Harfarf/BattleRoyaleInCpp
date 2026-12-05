#include <string>
#include "WeaponManager.h"

#include "Sword.h"
#include "Axe.h"
#include "Wand.h"
#include "Staff.h"

WeaponManager* WeaponManager::instance = nullptr;

WeaponManager* WeaponManager::getInstance()
{
    if (instance == nullptr)
    {
        instance = new WeaponManager();
    }

    return instance;

}

Weapon* WeaponManager::GetRandomWeapon()
{
    WeaponType randomWeapon = WeaponType(rand() % 4);

    switch (randomWeapon)
    {
        case WeaponType::Sword:
            return new Sword(15.0f, 100.0f, 0.5f); //TODO: Adjust proper values randomized¿?

        case WeaponType::Axe:
			return new Axe(20.0f, 120.0f, 0.3f);

        case WeaponType::Wand:
			return new Wand(12.0f, 80.0f);

        case WeaponType::Staff:
			return new Staff(18.0f, 110.0f);

        default:
            return nullptr; // No weapon
    }
}

void WeaponManager::ReduceWeaponDurability(Weapon*& weapon, float amount)
{
    if (weapon == nullptr) return;

    (*weapon).ReduceDurability(amount);

    if ((*weapon).durability <= 0.0f)
    {
        delete weapon;
        weapon = nullptr;
    }
}

void WeaponManager::TriggerSpecialAttack(Weapon* weapon, Character* target)
{
	if (weapon == nullptr || target == nullptr) return;

	(*weapon).SpecialAttack(target);
}

void WeaponManager::TriggerMagicalAttack(Weapon* weapon, Character* target)
{
	if (weapon == nullptr || target == nullptr) return;

    MagicalWeapon* magicalWeapon = dynamic_cast<MagicalWeapon*>(weapon);

    if (magicalWeapon == nullptr) return; // Not a magical weapon

    (*magicalWeapon).MagicalAttack(target);
}

std::string WeaponManager::GetWeaponName(Weapon* weapon)
{
    if (weapon == nullptr) return "Unknown";
    switch ((*weapon).GetWeaponType())
    {
    case WeaponType::Sword:
        return "Sword";
    case WeaponType::Axe:
        return "Axe";
    case WeaponType::Wand:
        return "Wand";
    case WeaponType::Staff:
        return "Staff";
    default:
        return "Unknown";
    }
}