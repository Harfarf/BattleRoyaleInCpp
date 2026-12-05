#include "GameManager.h"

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
	interface.ShowMessage(
		"###### WELCOME TO D&D BATTLE ROYALE ######\n"
	);
	ConfigureGame();
	ConfigurePlayer();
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

	interface.ShowMessage(
		"Let's configure the game\n"
	);

	//Limitacion gestionarla en la interfaz grafica
	numberOfEnemies = interface.AskInt(
		"Please, select the number of enemies\n",
		1,
		99
	);

	wantRandomEvents = interface.AskBool(
		"Do you want random events to occur during the game?\n"
	);

	if (wantRandomEvents)
	{
		probabilityOfRandomEvents = interface.AskInt(
			"Whith what probability?\n",
			1,
			100
		);
	}
		
}

void GameManager::ConfigurePlayer()
{
	interface.ShowMessage(
		"Let's configure your character\n"
	);
	
	//Manejar puntos de jugador e ir asignando al player las stats que queremos

	player = new Player(20.0f, 10.0f, 150, 0.5f, 10.0f, WeaponManager::getInstance()->GetRandomWeapon());

	// Configure player stats
	playerName = interface.AskString(
		"What's gonna be your name?\n"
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
		battleEnded = EndBattle();
	} while (battleEnded != true);
	
	OnDayFinished();

}

void GameManager::OnSunrise()
{
	// Increase Daly counter
	// Check if a random event could happen

	day++;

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

	interface.ShowMessage(to_string(numberOfContendants) + " enemies are approaching you, let's let the battle begin!\n\n");
	
	while ((*player).GetHealth() > 0 && listOfContendants.size() > 1)
	{
		//skipear un turno de un enemigo
		//gestionar defensa
		turn++;

		interface.ShowMessage("\n Battle turn: " + to_string(turn) + "\n\n");

		listOfContendants.sort([](Character* a,  Character* b) {
			return a->GetSpeed() > b->GetSpeed();
			});

		for (Character* attacker : listOfContendants)
		{
			if (attacker->GetHealth() <= 0) continue;
			if (player->GetHealth() <= 0) 
			{
				endGame = true;
				break;
			} 

			if (attacker->GetCharacterType() == CharacterType::Player)
			{
				Character* target = nullptr;
				bool playerTurnFinished = false;

				while (!playerTurnFinished)
				{
					int choice = interface.ShowMenu(
						"Your Turn! Battle Menu:",
						{ "Attack", "Special Attack", "Check Your Stats", "Check Battle Stats"}
					);

					switch (static_cast<BattleAction>(choice))
					{
					case BattleAction::Attack:
						target = SelectPlayerTarget(listOfContendants);
						player->Attack(target);
						interface.ShowMessage("\n"+
							CharacterManager::getInstance()->GetCharacterName(attacker) +
							" attacked to " + CharacterManager::getInstance()->GetCharacterName(target) +
							" (Remaining HP: " + to_string((int)target->GetHealth()) + ")\n"
						);
						playerTurnFinished = true;
						break;

					case BattleAction::SpecialAttack:
						target = SelectPlayerTarget(listOfContendants);
						WeaponManager::getInstance()->TriggerSpecialAttack(player->GetCurrentWeapon(), target);
						interface.ShowMessage("\n" +
							CharacterManager::getInstance()->GetCharacterName(attacker) +
							" used special attack against " + CharacterManager::getInstance()->GetCharacterName(target) +
							" (Effect applied: " + to_string((int)target->GetHealth()) + ")\n"
						);
						break;

					case BattleAction::CheckPlayerStats:
						interface.DisplayCharacterStats(player);
						break;

					case BattleAction::CheckBattleStats:
						interface.DisplayBattleStatus(listOfContendants, turn);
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
				interface.ShowMessage(
					CharacterManager::getInstance()->GetCharacterName(attacker) + 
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
}

bool GameManager::EndBattle()
{
	// Mangar arma? y bajar durabilidad
	
	bool swapWeapon;
	Weapon* fallenWeapon = WeaponManager::getInstance()->GetRandomWeapon();
	swapWeapon = interface.AskBool(
		"You've found a " + WeaponManager::getInstance()->GetWeaponName(fallenWeapon) + " from the fallen enemies, do you want to swap it?\n"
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

	endBattleDecision = interface.AskBool(
		"Do you rather hide and heal until tomorrow? Or go for another battle to gain strength?\n"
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
	}
	else
	{
		int numberOfRandomDeaths = (rand() % 10) + 1;

		if (numberOfRandomDeaths > enemyPool.size())
		{
			numberOfRandomDeaths = enemyPool.size();
		}
		for (int i = 0; i < numberOfRandomDeaths; i++)
		{
			Character* enemyToKill = *enemyPool.begin();
			interface.ShowMessage("This " + CharacterManager::getInstance()->GetCharacterName(enemyToKill) + " haven't survived the day\n");
			enemyPool.remove(enemyToKill);
			delete enemyToKill;
		}
	}

}

void GameManager::EndGame()
{
	// No more enemies

	// The Player Died

	// Show Stats either way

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

	int choice = interface.ShowMenu("Select Your Target:", targetNames);

	return validTargets[choice];
}