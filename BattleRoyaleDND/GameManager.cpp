#include "GameManager.h"

using namespace std;

GameManager* GameManager::instance = nullptr;

GameManager* GameManager::getInstance()
{
	if (instance == nullptr)
	{
		instance = new GameManager();
	}
	return instance;
}

void GameManager::StartGame()
{
	UI::getInstance()->DrawGameStartASCII();
	ConfigureGame();
	ConfigurePlayer();
	ConfigureWorld();

	while (!endGame)
	{
		NextDay();
	}

	EndGame();

	delete player;
	player = nullptr;
}

void GameManager::ConfigureGame()
{
	UI::getInstance()->ShowMessage(
		"\n------ Let's configure the game ------\n"
	);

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
			"\nWith what probability?\n",
			1,
			100
		);
	}
}

// ---------------------------------------------------------------------------
// Ability Stats Distribution
// ---------------------------------------------------------------------------

void GameManager::PrintRules() const
{
    std::cout << "ABILITY STATS DISTRIBUTION" << std::endl;
    std::cout << "Each score starts in " << kBaseStat << "." << std::endl;
    std::cout << "You have " << kExtraPoints << " additional points to distribute." << std::endl;
    std::cout << "Maximum per characteristic: " << kMaxStat << "." << std::endl;
    std::cout << "Ability stats: strength, mana, speed, defense." << std::endl;
    std::cout << "Health is calculated automatically: 80 + defense * 4 + strength * 2." << std::endl;
}

int GameManager::ComputeHealth(int strength, int defense) const
{
    return 80 + defense * 4 + strength * 2;
}

void GameManager::PrintStatsPreview(int str, int man, int spd, int def) const
{
    std::cout << "Summary" << std::endl;
    std::cout << "Strength: " << str << std::endl;
    std::cout << "Mana:     " << man << std::endl;
    std::cout << "Speed:    " << spd << std::endl;
    std::cout << "Defense:  " << def << std::endl;
    std::cout << "Health:   " << ComputeHealth(str, def) << " (derived)" << std::endl;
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
        std::cout << statName << " is already at maximum (" << kMaxStat << ")." << std::endl;
        return 0;
    }

    const int cap = std::min(maxAddable, remainingPoints);

    while (true)
    {
        std::cout << "Points at " << statName
            << " (current " << currentValue
            << ", you can add 0.." << cap
            << ", you have " << remainingPoints << "): ";

        int input = 0;
        if (!ReadInt(input))
        {
            std::cout << "Invalid input. Enter an integer." << std::endl;
            continue;
        }

        if (input < 0 || input > cap)
        {
            std::cout << "Quantity out of range. Must be between 0 and " << cap << "." << std::endl;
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
            "You have " + std::to_string(remaining) + " points left.\n"
        );
        bool repartir = UI::getInstance()->AskBool(
            "Do you want to distribute them?\n"
        );
        if (!repartir) break;

        int which = UI::getInstance()->ShowMenu(
            "Choose a stat:",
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
	for (int i = 0; i < numberOfEnemies; i++)
	{
		Character* randomEnemy = CharacterManager::getInstance()->GetRandomEnemy();
		enemyPool.push_back(randomEnemy);
	}
}

void GameManager::NextDay()
{
	OnSunrise();

	do
	{
		StartBattle();
		if (endGame)
		{
			return;
		}
		battleEnded = EndBattle();
	} while (!battleEnded && !enemyPool.empty());

	if (enemyPool.empty())
	{
		endGame = true;
		win = true;
		return;
	}

	OnDayFinished();
}

void GameManager::OnSunrise()
{
	day++;

	UI::getInstance()->ShowMessage(
		"\n\n---------------------\n|#-#-#- Day " +to_string(day)+ " -#-#-#|\n---------------------"
	);

	if (wantRandomEvents)
	{
		int probability = rand() % 100;
		if (probability < probabilityOfRandomEvents)
		{
			ConfigureRandomEvent();
		}
	}
}

void GameManager::ConfigureRandomEvent()
{	
	RandomEvents selection = RandomEvents(rand() % 3);
	UI::getInstance()->DrawRandomEventASCII(selection);
	string eventMessage;

	switch (selection)
	{
	case RandomEvents::ReduceAttack:
		eventMessage = "\nIt started to snow, the strength of all fighters will be reduced\n";
		player->ModifyStrength(-3);
		break;
	case RandomEvents::ReduceDefense:
		eventMessage = "\nIt started to rain, the defense of all fighters will be reduced\n";
		player->ModifyDefense(-3);
		break;
	case RandomEvents::ReduceMana:
		eventMessage = "\nIt's very windy, the mana of all fighters will be reduced\n";
		player->ModifyMana(-3);
		break;
	}

	UI::getInstance()->ShowMessage(eventMessage);

	for (Character* enemy : enemyPool)
	{
		switch (selection)
		{
		case RandomEvents::ReduceAttack:
			enemy->ModifyStrength(-3);
			break;
		case RandomEvents::ReduceDefense:
			enemy->ModifyDefense(-3);
			break;
		case RandomEvents::ReduceMana:
			enemy->ModifyMana(-3);
			break;
		}
	}

}

void GameManager::StartBattle()
{
	if (enemyPool.empty())
	{
		endGame = true;
		win = true;
		return;
	}

	turn = 0;
	int numberOfContendants = (rand() % 3) + 1;
	if (numberOfContendants > enemyPool.size())
	{
		numberOfContendants = enemyPool.size();
	}

	list<Character*> listOfContendants;
	list<Character*>::iterator range = next(enemyPool.begin(), numberOfContendants);
	listOfContendants.splice(listOfContendants.end(), enemyPool, enemyPool.begin(), range);
	listOfContendants.push_back(player);

	UI::getInstance()->ShowMessage(
		"\n" + to_string(numberOfContendants) + " enemies are approaching you, let's let the battle begin!\n\n"
	);

	while (listOfContendants.size() > 1)
	{
		if (turn > 0)
		{
			this_thread::sleep_for(chrono::milliseconds(turnPauseMs));
		}
		turn++;
		UI::getInstance()->ShowMessage("\n ------ Battle turn: " + to_string(turn) + " ------\n\n");

		listOfContendants.sort([](Character* a, Character* b) {
			return a->GetSpeed() > b->GetSpeed();
			});

		for (Character* attacker : listOfContendants)
		{
			if (player->GetHealth() <= 0) 
			{
				endGame = true;
				enemiesRemaining = CountEnemiesAlive(listOfContendants);
				UI::getInstance()->ShowMessage("\n\n\x1b[31mThe player has died\x1b[0m\n\n");
				return;
			}

			if (attacker->GetHealth() <= 0)
			{
				continue;
			} 

			if (attacker->GetCharacterType() == CharacterType::Player)
			{
				Character* target = nullptr;
				bool playerTurnFinished = false;

				while (!playerTurnFinished)
				{
					int choice = UI::getInstance()->ShowMenu(
						"...\n Your Turn! Battle Menu:",
						{ "Attack", "Special Attack", "Check Your Stats", "Check Battle Stats" }
					);

					switch (static_cast<BattleAction>(choice))
					{
					case BattleAction::Attack:
						target = SelectPlayerTarget(listOfContendants);
						if (target != nullptr)
						{
							player->Attack(target);
							player->DrawAscii();
							UI::getInstance()->ShowMessage(
								"\n" + CharacterManager::getInstance()->GetCharacterName(attacker) +
								" attacked " + CharacterManager::getInstance()->GetCharacterName(target) +
								" (Remaining HP: " + to_string((int)target->GetHealth()) + ")\n"
							);
							if (target->GetHealth() <= 0)
							{
								UI::getInstance()->ShowMessage("\x1b[31m" + CharacterManager::getInstance()->GetCharacterName(target) + " has died\x1b[0m\n");
							}
							this_thread::sleep_for(chrono::milliseconds(actionPauseMs));
						}
						playerTurnFinished = true;
						break;

					case BattleAction::SpecialAttack:
						if (player->GetCurrentWeapon() != nullptr && player->GetCurrentWeapon()->GetWeaponType() == WeaponType::Staff)
						{
							bool performed = WeaponManager::getInstance()->TriggerSpecialAttack(player->GetCurrentWeapon(), player, player);
							if (performed)
							{
								UI::getInstance()->ShowMessage(
									"\n" + WeaponManager::getInstance()->GetWeaponActionText(player->GetCurrentWeapon()) + "\n"
								);
								this_thread::sleep_for(chrono::milliseconds(actionPauseMs));
								playerTurnFinished = true;
							}
						}
						else
						{
							target = SelectPlayerTarget(listOfContendants);
							if (target != nullptr)
							{
								bool performed = WeaponManager::getInstance()->TriggerSpecialAttack(player->GetCurrentWeapon(), target, player);
								if (performed)
								{
									UI::getInstance()->ShowMessage(
										"\n" + CharacterManager::getInstance()->GetCharacterName(attacker) +
										" used special attack against " + CharacterManager::getInstance()->GetCharacterName(target) +
										" (Effect applied: " + WeaponManager::getInstance()->GetWeaponActionText(player->GetCurrentWeapon()) + ")\n"
									);
									this_thread::sleep_for(chrono::milliseconds(actionPauseMs));
									playerTurnFinished = true;
								}
							}
							else
							{
								playerTurnFinished = true;
							}
						}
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
				vector<Character*> validTargets;
				for (Character* candidate : listOfContendants)
				{
					if (candidate != attacker && candidate->GetHealth() > 0)
					{
						validTargets.push_back(candidate);
					}
				}

				if (!validTargets.empty())
				{
					Character* target = validTargets[rand() % validTargets.size()];
					attacker->Attack(target);
					attacker->DrawAscii();
					UI::getInstance()->ShowMessage(
						"\n" + CharacterManager::getInstance()->GetCharacterName(attacker) +
						" attacked " + CharacterManager::getInstance()->GetCharacterName(target) +
						" (Remaining HP: " + to_string((int)target->GetHealth()) + ")\n"
					);
					if (target != player && target->GetHealth() <= 0)
					{
						UI::getInstance()->ShowMessage("\x1b[31m" + CharacterManager::getInstance()->GetCharacterName(target) + " has died\x1b[0m\n");
					}
					this_thread::sleep_for(chrono::milliseconds(actionPauseMs));
				}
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

		if (player->GetHealth() <= 0)
		{
			endGame = true;
			enemiesRemaining = CountEnemiesAlive(listOfContendants);
			UI::getInstance()->ShowMessage("\n\n\x1b[31mThe player has died\x1b[0m\n\n");
			return;
		}
	}

	if (enemyPool.empty())
	{
		endGame = true;
		win = true;
	}
}

bool GameManager::EndBattle()
{
	Weapon* fallenWeapon = WeaponManager::getInstance()->GetRandomWeapon();
	string currentWeaponName = WeaponManager::getInstance()->GetWeaponName(player->GetCurrentWeapon());
	fallenWeapon->DrawAscii();
	bool swapWeapon = UI::getInstance()->AskBool(
		"\nYou've found a " + WeaponManager::getInstance()->GetWeaponName(fallenWeapon) + " from the fallen enemies. You are wearing a " + currentWeaponName + ", do you want to swap it?\n"
	);

	if (swapWeapon)
	{
		delete player->GetCurrentWeapon();
		player->AssignWeapon(fallenWeapon);
	}
	else
	{
		delete fallenWeapon;
		Weapon* currentWeapon = player->GetCurrentWeapon();
		WeaponManager::getInstance()->ReduceWeaponDurability(currentWeapon, 1.0);
		player->AssignWeapon(currentWeapon);
	}

	bool hideAndHeal = UI::getInstance()->AskBool(
		"\nDo you rather hide and heal until tomorrow? Or go for another battle to gain strength?\n"
	);

	if (hideAndHeal)
	{
		// Heal
		CharacterManager::getInstance()->ModifyCharacterHealth(player, 10);
		return true;
	}
	else
	{
		player->ModifyStrength(3);
		UI::getInstance()->ShowMessage("\nYou feel stronger. Strength +3\n");
		return false;
	}
}

void GameManager::OnDayFinished()
{
	if (enemyPool.empty())
	{
		endGame = true;
		win = true;
		return;
	}

	UI::getInstance()->ShowMessage("\n--#-- You've survived day " + to_string(day) + " --#--\n");

	int numberOfRandomDeaths = (rand() % 10) + 1;
	if (numberOfRandomDeaths > enemyPool.size())
	{
		numberOfRandomDeaths = enemyPool.size();
	}

	for (int i = 0; i < numberOfRandomDeaths; i++)
	{
		Character* enemyToKill = *enemyPool.begin();
		UI::getInstance()->ShowMessage(
			"\nThis " + CharacterManager::getInstance()->GetCharacterName(enemyToKill) + " didn't survive the day\n"
		);
		enemyPool.remove(enemyToKill);
		delete enemyToKill;
	}
	
	if (enemyPool.empty())
	{
		endGame = true;
		win = true;
	}
}

int GameManager::CountEnemiesAlive(const std::list<Character*>& battle) const
{
	int alive = static_cast<int>(enemyPool.size());
	for (Character* c : battle)
	{
		if (c != player && c->GetHealth() > 0)
		{
			alive++;
		}
	}
	return alive;
}

void GameManager::EndGame()
{
	if (win)
	{
		UI::getInstance()->ShowMessage(
			"\nCongrats! You have conquered the battlefield!!\nYou faced " +
			to_string(numberOfEnemies) + " enemies in " + to_string(day) + " days\n"
		);
		UI::getInstance()->DrawGameWonASCII();
	}
	else
	{
		UI::getInstance()->ShowMessage(
			"\nSorry, you have lost\nYou lasted " +
			to_string(day) + " days, " + to_string(enemiesRemaining) + " enemies remained\n"
		);
		UI::getInstance()->DrawGameOverASCII();
	}
}

Character* GameManager::SelectPlayerTarget(list<Character*> listOfContendants)
{
	vector<Character*> validTargets;
	vector<string> targetNames;

	for (Character* c : listOfContendants)
	{
		if (c != player && c->GetHealth() > 0)
		{
			validTargets.push_back(c);
			targetNames.push_back(
				CharacterManager::getInstance()->GetCharacterName(c) +
				" (HP: " + to_string((int)c->GetHealth()) + ")"
			);
		}
	}

	if (validTargets.empty())
	{
		return nullptr;
	}

	int choice = UI::getInstance()->ShowMenu("\nSelect Your Target:", targetNames);
	return validTargets[choice];
}
