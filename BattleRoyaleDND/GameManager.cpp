#include "GameManager.h"
#include "Player.h"
#include <iostream>
#include <limits>
#include <string>

GameManager::GameManager() = default;
GameManager::~GameManager() = default;

using namespace std;

GameManager* GameManager::instance = nullptr;

GameManager* GameManager::getInstance() 
{
	if(instance == nullptr)
	{
		instance = new GameManager();
	}

	return instance;

}

void GameManager::StartGame()
{
    UI::getInstance()->ShowMessage(
        "###### WELCOME TO D&D BATTLE ROYALE ######\n"
    );
    ConfigureGame();
    ConfigurePlayer();   // <-- esta será la versión fusionada
    ConfigureWorld();

    while (endGame != true)
    {
        NextDay();
    }

    EndGame();
}

void GameManager::ConfigureGame()
{
	// Configure number of enemies
	// Configure if you want Random Events or not and the %

	UI::getInstance()->ShowMessage(
		"\n------ Let's configure the game ------\n"
	);

	//Limitacion gestionarla en la interfaz grafica
	numberOfEnemies = UI::getInstance()->AskInt(
		"\nPlease, select the number of enemies\n",
		1,
		99
	);

	wantRandomEvents = UI::getInstance()->AskBool(
		"\nDo you want random events to occur during the game?\n"
	);

	if (wantRandomEvents)
	{
		probabilityOfRandomEvents = UI::getInstance()->AskInt(
			"\nWhith what probability?\n",
			1,
			100
		);
	}
		
}

  // ---------------------------------------------------------------------------
// Reparto de características
// ---------------------------------------------------------------------------

void GameManager::PrintRules() const
{
    std::cout << "REPARTO DE CARACTERISTICAS" << std::endl;
    std::cout << "Cada caracteristica empieza en " << kBaseStat << "." << std::endl;
    std::cout << "Tienes " << kExtraPoints << " puntos adicionales para repartir." << std::endl;
    std::cout << "Maximo por caracteristica: " << kMaxStat << "." << std::endl;
    std::cout << "Caracteristicas: strength, mana, speed, defense." << std::endl;
    std::cout << "La vida se calcula automaticamente: 80 + defense * 4 + strength * 2." << std::endl;
}

int GameManager::ComputeHealth(int strength, int defense) const
{
    return 80 + defense * 4 + strength * 2;
}

void GameManager::PrintStatsPreview(int str, int man, int spd, int def) const
{
    std::cout << "Resumen actual" << std::endl;
    std::cout << "Strength: " << str << std::endl;
    std::cout << "Mana:     " << man << std::endl;
    std::cout << "Speed:    " << spd << std::endl;
    std::cout << "Defense:  " << def << std::endl;
    std::cout << "Health:   " << ComputeHealth(str, def) << " (derivada)" << std::endl;
}

bool GameManager::ReadInt(int& out) const
{
    if (!(std::cin >> out))
    {
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return false;
    }
    return true;
}

int GameManager::AskPointsForStat(const char* statName, int currentValue, int remainingPoints) const
{
    const int maxAddable = kMaxStat - currentValue;
    if (maxAddable <= 0)
    {
        std::cout << statName << " ya esta al maximo (" << kMaxStat << ")." << std::endl;
        return 0;
    }

    const int cap = std::min(maxAddable, remainingPoints);

    while (true)
    {
        std::cout << "Puntos para " << statName
            << " (actual " << currentValue
            << ", puedes anadir 0.." << cap
            << ", te quedan " << remainingPoints << "): ";

        int input = 0;
        if (!ReadInt(input))
        {
            std::cout << "Entrada no valida. Introduce un numero entero." << std::endl;
            continue;
        }

        if (input < 0 || input > cap)
        {
            std::cout << "Cantidad fuera de rango. Debe estar entre 0 y " << cap << "." << std::endl;
            continue;
        }
        return input;
    }
}
  
void GameManager::ConfigurePlayer()
{
    UI::getInstance()->ShowMessage(
        "\n------ Let's configure your character ------\n"
    );

    PrintRules();

    int strength = kBaseStat;
    int mana     = kBaseStat;
    int speed    = kBaseStat;
    int defense  = kBaseStat;
    int remaining = kExtraPoints;

    auto allocate = [&](int& stat, const char* name) {
        if (remaining <= 0) return;
        int add = AskPointsForStat(name, stat, remaining);
        stat += add;
        remaining -= add;
    };

    allocate(strength, "strength");
    allocate(mana, "mana");
    allocate(speed, "speed");
    allocate(defense, "defense");

    while (remaining > 0)
    {
        PrintStatsPreview(strength, mana, speed, defense);
        UI::getInstance()->ShowMessage(
            "Te quedan " + std::to_string(remaining) + " puntos sin repartir.\n"
        );
        bool repartir = UI::getInstance()->AskBool(
            "Quieres repartirlos?\n"
        );
        if (!repartir) break;

        int which = UI::getInstance()->ShowMenu(
            "Elige stat:",
            {"strength", "mana", "speed", "defense"}
        );

        int* target = nullptr;
        const char* targetName = "";
        switch (which) {
            case 0: target = &strength; targetName = "strength"; break;
            case 1: target = &mana;     targetName = "mana";     break;
            case 2: target = &speed;    targetName = "speed";    break;
            case 3: target = &defense;  targetName = "defense";  break;
        }
        int add = AskPointsForStat(targetName, *target, remaining);
        *target += add;
        remaining -= add;
    }

    const int health = ComputeHealth(strength, defense);
    PrintStatsPreview(strength, mana, speed, defense);

    // --- Creación del Player, coherente con main ---
    player = new Player(
        static_cast<float>(strength),
        static_cast<float>(mana),
        health,
        static_cast<float>(speed),
        static_cast<float>(defense),
        WeaponManager::getInstance()->GetRandomWeapon(),
        "Player"
    );

    player->DrawAscii();
    playerName = UI::getInstance()->AskString(
        "\nWhat's gonna be your name?\n"
    );
}

void GameManager::ConfigureWorld()
{
	// Enemy and Weapon Factory
	for(int i=0; i<numberOfEnemies;i++)
	{
		Character* randomEnemy = CharacterManager::getInstance()->GetRandomEnemy();
		enemyPool.push_back(randomEnemy);
	}
}

void GameManager::NextDay()
{
	OnSunrise();
	do {
		StartBattle();
		if (endGame) 
		{
			return;
		}
		battleEnded = EndBattle();
	} while (battleEnded != true);
	
	OnDayFinished();

}

void GameManager::OnSunrise()
{
	// Increase Daly counter
	// Check if a random event could happen

	day++;

	UI::getInstance()->ShowMessage(
		"\n-#-#-# Day " +to_string(day)+ " #-#-#-\n"
	);

	if (wantRandomEvents)
	{
		float probability = rand() % 100;
		if (probability < probabilityOfRandomEvents)
		{
			ConfigureRandomEvent();
		}
	}
}

void GameManager::ConfigureRandomEvent()
{
	// Randomly Choose one event that will modify the battle

	RandomEvents selection = RandomEvents(rand() % 4);
	
	for (Character* enemy : enemyPool)
	{
		switch (selection)
		{
			case RandomEvents::ReduceAttack:
				enemy->ModifyStrength(-3);
				UI::getInstance()->ShowMessage("\nIt started to snow, the strenght of all players will be reduced\n");
				break;
			case RandomEvents::ReduceDefense:
				enemy->ModifyDefense(-3);
				UI::getInstance()->ShowMessage("\nIt's very windy, the mana of all players will be reduced\n");
				break;
			case RandomEvents::ReduceMana:
				enemy->ModifyMana(-3);
				UI::getInstance()->ShowMessage("\nIt statred to rain, the defense of all players will be reduced\n");
				break;
			defalt:
				enemy->ModifyStrength(-3);
				UI::getInstance()->ShowMessage("\nIt started to snow, the strenght of all players will be reduced\n");
		}
	}

}

void GameManager::StartBattle()
{
	// Reset turn counter
	turn = 0;
	int numberOfContendants = (rand() % 3) + 1;
	//Sacar de la lista a los enemigos que estaran en combate
	//Append del player en la lista de Contendants, revisar creacion del player

	if (numberOfContendants > enemyPool.size())
	{
		numberOfContendants = enemyPool.size();
	}
	
	list<Character*> listOfContendants;
	list<Character*>::iterator range = next(enemyPool.begin(), numberOfContendants);

	listOfContendants.splice(listOfContendants.end(), enemyPool, enemyPool.begin(), range);
	listOfContendants.push_back(player);

	UI::getInstance()->ShowMessage("\n" + to_string(numberOfContendants) + " enemies are approaching you, let's let the battle begin!\n\n");
	
	while (listOfContendants.size() > 1)
	{
		//gestionar defensa - va a hacerse en las armas
		turn++;

		UI::getInstance()->ShowMessage("\n ------ Battle turn: " + to_string(turn) + " ------\n\n");

		listOfContendants.sort([](Character* a,  Character* b) {
			return a->GetSpeed() > b->GetSpeed();
			});

		for (Character* attacker : listOfContendants)
		{
			if (player->GetHealth() <= 0) 
			{
				endGame = true;
				UI::getInstance()->ShowMessage("\n\nThe player has died\n\n");
				return;
			} 

			if (attacker->GetCharacterType() == CharacterType::Player)
			{
				Character* target = nullptr;
				bool playerTurnFinished = false;

				while (!playerTurnFinished)
				{
					int choice = UI::getInstance()->ShowMenu(
						"...\n Your Turn! Battle Menu:",
						{ "Attack", "Special Attack", "Check Your Stats", "Check Battle Stats"}
					);

					switch (static_cast<BattleAction>(choice))
					{
					case BattleAction::Attack:
						target = SelectPlayerTarget(listOfContendants);
						player->Attack(target);
						player->DrawAscii();
						UI::getInstance()->ShowMessage("\n"+
							CharacterManager::getInstance()->GetCharacterName(attacker) +
							" attacked to " + CharacterManager::getInstance()->GetCharacterName(target) +
							" (Remaining HP: " + to_string((int)target->GetHealth()) + ")\n"
						);
						playerTurnFinished = true;
						break;

					case BattleAction::SpecialAttack:
						target = SelectPlayerTarget(listOfContendants);
						WeaponManager::getInstance()->TriggerSpecialAttack(player->GetCurrentWeapon(), target, player);
						UI::getInstance()->ShowMessage("\n" +
							CharacterManager::getInstance()->GetCharacterName(attacker) +
							" used special attack against " + CharacterManager::getInstance()->GetCharacterName(target) +
							" (Effect applied: " + WeaponManager::getInstance()->GetWeaponActionText(player->GetCurrentWeapon()) + ")\n"
						);
						break;

					case BattleAction::CheckPlayerStats:
						UI::getInstance()->DisplayCharacterStats(player);
						break;

					case BattleAction::CheckBattleStats:
						UI::getInstance()->DisplayBattleStatus(listOfContendants, turn);
						break;
					}
				}
			}
			else 
			{
				//Decidir aleatoriamente a quien ataca cada enemigo o que accion va a tomar
				Character* target = nullptr;

				do
				{
					int targetIndex = rand() % listOfContendants.size();
					target = *next(listOfContendants.begin(), targetIndex);

				} while (target == attacker || target->GetHealth() <= 0);
				//Imprimir Mensaje de ataque
				attacker->Attack(target);
				attacker->DrawAscii();
				UI::getInstance()->ShowMessage(
					"\n"+ CharacterManager::getInstance()->GetCharacterName(attacker) + 
					" attacked to "+ CharacterManager::getInstance()->GetCharacterName(target) +
					" (Remaining HP: " + to_string((int)target->GetHealth()) + ")\n"
				);
			}

		}
		listOfContendants.remove_if([this](Character* c) {
			if (c->GetHealth() <= 0)
			{
				if (c != player)
				{
					delete c;
				}
				return true;
			}
			return false;
			});
	}

	if (enemyPool.empty())
	{
		endGame = true;
		win = true;
		return;
	}
}

bool GameManager::EndBattle()
{

	// Mangar arma? y bajar durabilidad
	
	bool swapWeapon;
	Weapon* fallenWeapon = WeaponManager::getInstance()->GetRandomWeapon();
	swapWeapon = UI::getInstance()->AskBool(
		"\nYou've found a " + WeaponManager::getInstance()->GetWeaponName(fallenWeapon) + " from the fallen enemies, do you want to swap it?\n"
	);

	if (swapWeapon)
	{
		player->AssignWeapon(fallenWeapon);
	}
	else
	{
		Weapon* currentWeapon = player->GetCurrentWeapon();
		WeaponManager::getInstance()->ReduceWeaponDurability(currentWeapon, 1.0);
	}

	//Do you want to hide or seach for more battle? CIN

	endBattleDecision = UI::getInstance()->AskBool(
		"\nDo you rather hide and heal until tomorrow? Or go for another battle to gain strength?\n"
	);


	if (endBattleDecision)
	{
		// Heal
		player->ModifyHealth(10);
		return true;
	}
	else 
	{
		// Boost Player Stats
		player->ModifyStrength(10.0);
		return false;
	}

}

void GameManager::OnDayFinished()
{
	// Clear from the pool and print some random deaths among the battlefield reset timers

	if (enemyPool.empty())
	{
		endGame = true;
		win = true;
		return;
	}

	UI::getInstance()->ShowMessage("\n--#-- You've survived to day " + to_string(day) + " --#--\n");

	int numberOfRandomDeaths = (rand() % 10) + 1;

	if (numberOfRandomDeaths > enemyPool.size())
	{
		numberOfRandomDeaths = enemyPool.size();
	}
	for (int i = 0; i < numberOfRandomDeaths; i++)
	{
		Character* enemyToKill = *enemyPool.begin();
		UI::getInstance()->ShowMessage("\nThis " + CharacterManager::getInstance()->GetCharacterName(enemyToKill) + " haven't survived the day\n");
		enemyPool.remove(enemyToKill);
		delete enemyToKill;
	}

}

void GameManager::EndGame()
{
	if(win)
	{
		UI::getInstance()->ShowMessage(
			"\nCongrats! You have conquered the battlefild!!\n You survived " 
			+ to_string(numberOfEnemies) + " enemies in " + to_string(day) + " days\n"
		);
	}
	else
	{
		UI::getInstance()->ShowMessage("\nSorry, you have lost\n You survived "
			+ to_string(numberOfEnemies) + " enemies in " + to_string(day) + " days\n"
		);
	}
}

Character* GameManager::SelectPlayerTarget(list<Character*> listOfContendants) {
	vector<Character*> validTargets;
	vector<string> targetNames;

	for (Character* c : listOfContendants) {
		if (c != player && c->GetHealth() > 0) {
			validTargets.push_back(c);
			targetNames.push_back(CharacterManager::getInstance()->GetCharacterName(c) + " (HP: " + to_string((int)c->GetHealth()) + ")");
		}
	}

	int choice = UI::getInstance()->ShowMenu("\nSelect Your Target:", targetNames);

	return validTargets[choice];
}