#include "WeaponManager.h"
#include "UI.h"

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
    // 4 = number of weapon types; relies on WeaponType values being 0..3.
    WeaponType randomWeapon = WeaponType(rand() % 4);

    switch (randomWeapon)
    {
        case WeaponType::Sword:
            return new Sword(15.0f, 5.0f, 0.25f);

        case WeaponType::Axe:
            return new Axe(22.0f, 5.0f, 0.10f);

        case WeaponType::Wand:
            return new Wand(12.0f, 5.0f);

        case WeaponType::Staff:
            return new Staff(16.0f, 5.0f);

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
        // Broken weapon: free it and null the caller's pointer to prevent dangling access.
        delete weapon;
        weapon = nullptr;
        UI::getInstance()->ShowMessage(
            "\x1b[31mYour weapon has broken!\x1b[0m\n"
        );
    }
}

bool WeaponManager::TriggerSpecialAttack(Weapon* weapon, Character* target, Character* attacker)
{
	if (weapon == nullptr || target == nullptr) return false;

	return (*weapon).SpecialAttack(target, attacker);
}

bool WeaponManager::TriggerMagicalAttack(Weapon* weapon, Character* target, Character* attacker)
{
	if (weapon == nullptr || target == nullptr) return false;

    MagicalWeapon* magicalWeapon = dynamic_cast<MagicalWeapon*>(weapon);

    if (magicalWeapon == nullptr) return false; // Not a magical weapon

    (*magicalWeapon).MagicalAttack(target, attacker);
    return true;
}


string WeaponManager::GetWeaponName(Weapon* weapon)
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

string WeaponManager::GetWeaponActionText(Weapon* weapon)
{
	if (weapon == nullptr) return "None";
	switch (weapon->GetWeaponType())
	{
	case WeaponType::Sword:
		return "Speed Decreased";
	case WeaponType::Axe:
		return "Defense Reduced";
	case WeaponType::Wand:
		return "Attack Reduced";
	case WeaponType::Staff:
		return "You Healed yourself!";
	default:
		return "Unknown";
	}
}

float WeaponManager::GetWeaponDamage(Weapon* weapon)
{
	if (weapon == nullptr) return 0.0f;
	return weapon->GetDamage();
}