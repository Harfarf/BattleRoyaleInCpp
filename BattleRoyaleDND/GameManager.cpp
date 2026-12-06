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
	UI::getInstance()->ShowMessage(
		"###### WELCOME TO D&D BATTLE ROYALE ######\n"
	);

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

void GameManager::ConfigurePlayer()
{
	UI::getInstance()->ShowMessage(
		"\n------ Let's configure your character ------\n"
	);

	player = new Player(
		20.0f,
		10.0f,
		150,
		0.5f,
		10.0f,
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
		"\n-#-#-# Day " + to_string(day) + " #-#-#-\n"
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
	RandomEvents selection = RandomEvents(rand() % 4);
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
	default:
		eventMessage = "\nIt started to snow, the strength of all fighters will be reduced\n";
		player->ModifyStrength(-3);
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
		default:
			enemy->ModifyStrength(-3);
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
		turn++;
		UI::getInstance()->ShowMessage("\n ------ Battle turn: " + to_string(turn) + " ------\n\n");

		listOfContendants.sort([](Character* a, Character* b) {
			return a->GetSpeed() > b->GetSpeed();
			});

		for (Character* attacker : listOfContendants)
		{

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
							playerTurnFinished = true;
						}
						break;

					case BattleAction::SpecialAttack:
						if (player->GetCurrentWeapon()->GetWeaponType() != WeaponType::Staff)
						{
							target = SelectPlayerTarget(listOfContendants);
							WeaponManager::getInstance()->TriggerSpecialAttack(player->GetCurrentWeapon(), target, player);
							UI::getInstance()->ShowMessage(
								"\n" + CharacterManager::getInstance()->GetCharacterName(attacker) +
								" used special attack against " + CharacterManager::getInstance()->GetCharacterName(target) +
								" (Effect applied: " + WeaponManager::getInstance()->GetWeaponActionText(player->GetCurrentWeapon()) + ")\n"
							);
						}
						else {
							WeaponManager::getInstance()->TriggerSpecialAttack(player->GetCurrentWeapon(), player, player);
							UI::getInstance()->ShowMessage(
								"\n"+WeaponManager::getInstance()->GetWeaponActionText(player->GetCurrentWeapon()) + "\n"
							);
						}
						playerTurnFinished = true;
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

					if (player->GetHealth() <= 0)
					{
						endGame = true;
						UI::getInstance()->ShowMessage("\n\nThe player has died\n\n");
						return;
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
		}

		if (enemyPool.empty())
		{
			endGame = true;
			win = true;
			return;
		}
	}
}

bool GameManager::EndBattle()
{
	Weapon* fallenWeapon = WeaponManager::getInstance()->GetRandomWeapon();
	bool swapWeapon = UI::getInstance()->AskBool(
		"\nYou've found a " + WeaponManager::getInstance()->GetWeaponName(fallenWeapon) +
		" from the fallen enemies, do you want to swap it?\n"
	);

	if (swapWeapon)
	{
		player->AssignWeapon(fallenWeapon);
	}
	else
	{
		delete fallenWeapon;
		Weapon* currentWeapon = player->GetCurrentWeapon();
		WeaponManager::getInstance()->ReduceWeaponDurability(currentWeapon, 1.0f);
	}

	bool hideAndHeal = UI::getInstance()->AskBool(
		"\nDo you rather hide and heal until tomorrow? Or go for another battle to gain strength?\n"
	);

	if (hideAndHeal)
	{
		player->ModifyHealth(10.0f);
		return true;
	}
	else
	{
		player->ModifyStrength(10.0f);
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
}

void GameManager::EndGame()
{
	if (win)
	{
		UI::getInstance()->ShowMessage(
			"\nCongrats! You have conquered the battlefield!!\nYou faced " +
			to_string(numberOfEnemies) + " enemies in " + to_string(day) + " days\n"
		);
	}
	else
	{
		UI::getInstance()->ShowMessage(
			"\nSorry, you have lost\nYou lasted " +
			to_string(day) + " days, " + to_string(numberOfEnemies) + " enemies remained\n"
		);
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