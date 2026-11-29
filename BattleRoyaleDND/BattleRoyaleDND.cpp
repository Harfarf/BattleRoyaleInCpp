#include <iostream>
#include "Weapon.h"
#include "PhysicalWeapon.h"
#include "MagicalWeapon.h"

int main()
{
    std::cout << "Hello World!\n";
	PhysicalWeapon testWeaponPhysical(10.0f, 100.0f, 0.5f);
	MagicalWeapon testWeaponMagical(15.0f, 80.0f);

    testWeaponPhysical.CanBlockAttack();

    return 0;
}

