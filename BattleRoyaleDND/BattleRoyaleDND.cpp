#include <iostream>
#include "GameManager.h"

int main()
{
	//---- Initialize Seed for Random Number Generation
	srand(static_cast<unsigned int>(time(nullptr)));

	//---- Start Game Loop
	GameManager gameManager;
	gameManager.StartGame();

    return 0;
}