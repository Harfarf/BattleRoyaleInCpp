#include <iostream>
#include "WeaponManager.h"

int main()
{
    std::cout << "Hello World!\n";
	WeaponManager weaponManager;
	Weapon testWeapon = weaponManager.GetRandomWeapon();

    return 0;
}