#include "UI.h"
#include <limits>
#include "GameManager.h"

using namespace std;

UI* UI::instance = nullptr;

UI* UI::getInstance()
{
	if (instance == nullptr)
	{
		instance = new UI();
	}
	return instance;
}

int UI::ShowMenu(string title, vector<string> options)
{
	if (options.empty())
	{
		// No options to choose from; signal it to the caller instead of showing an empty menu.
		return -1;
	}

	ShowMessage("\n" + title + "\n");

	for (int i = 0; i < options.size(); ++i)
	{
		ShowMessage(to_string(i + 1) + ". " + options[i] + "\n");
	}

	int choice = AskInt("Select an option: ", 1, static_cast<int>(options.size()));
	return choice - 1;
}

void UI::ShowMessage(string text)
{
	cout << text;
}

void UI::DisplayCharacterStats(Character* character)
{
	if (character == nullptr)
	{
		// Nothing to display; avoid dereferencing a null character.
		return;
	}

	ShowMessage("\x1b[36m\n--- CHARACTER STATS ---\n");
	ShowMessage("Health: " + to_string(character->GetHealth()) + "\n");
	ShowMessage("Strength: " + to_string(character->GetStrength()) + "\n");
	ShowMessage("Mana: " + to_string(character->GetMana()) + "\n");
	ShowMessage("Defense: " + to_string(character->GetDefense()) + "\n");
	ShowMessage("\nWeapon: " + WeaponManager::getInstance()->GetWeaponName(character->GetCurrentWeapon()) + "\n");
	ShowMessage("-----------------------\n\x1b[0m");
}

void UI::DisplayBattleStatus(list<Character*> contendants, int turn)
{
	ShowMessage("\x1b[33m\n=== TURN " + to_string(turn) + " STATUS ===\n");
	for (Character* c : contendants)
	{
		if (c->GetHealth() > 0)
		{
			string type = (c->GetCharacterType() == CharacterType::Player) ? "\n[YOU] " : "\n[ENEMY] ";
			ShowMessage(type + CharacterManager::getInstance()->GetCharacterName(c) 
				+ "\n - HP: " + to_string(c->GetHealth()) + "\n"+
				+ " - Strength: " + to_string(c->GetStrength()) + "\n" +
				+ " - Speed: " + to_string(c->GetSpeed()) + "\n" +
				+ " - Defense: " + to_string(c->GetDefense()) + "\n" +
				+ " - Mana: " + to_string(c->GetMana())
				+ "\n");
		}
	}
	ShowMessage("\n Current Attack Order: ");

	// Show the attack order (sorted by speed) with the index used for targeting.
	int num = 0;
	for (Character* c : contendants)
	{
		ShowMessage(" " + to_string(num++)+ " " + c->GetName() + " ");
	}

	ShowMessage("\n=====================\n\x1b[0m");
}

int UI::AskInt(string reason, int min, int max)
{
	int value;
	while (true)
	{
		ShowMessage(reason + " (" + to_string(min) + "-" + to_string(max) + "): ");
		try
		{
			if (cin >> value && value >= min && value <= max)
			{
				cin.ignore(numeric_limits<streamsize>::max(), '\n');
				return value;
			}
		}
		catch (exception)
		{
			ShowMessage("Invalid input. Please enter a valid number between " + to_string(min) + " and " + to_string(max) + ".\n");
		}

		ShowMessage("Invalid input. Please enter a valid number between " + to_string(min) + " and " + to_string(max) + ".\n");
		cin.clear();
		cin.ignore(numeric_limits<streamsize>::max(), '\n');
	}
}

bool UI::ReadInt(int& out)
{
	if (!(std::cin >> out))
	{
		std::cin.clear();
		std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
		return false;
	}
	return true;
}

bool UI::AskBool(string reason)
{
	while (true)
    {
        ShowMessage(reason + " (y/n): ");
        string input;
        getline(cin >> ws, input); // ws skips leading whitespace left by previous >> reads

		if (input == "y")
		{
			return true;
		}
		if (input == "n")
		{
			return false;
		}

		ShowMessage("Invalid input. Please answer with 'y' (yes) or 'n' (no).\n");
	}
}

string UI::AskString(string reason)
{
    string input;
    while (true)
    {
        ShowMessage(reason);
        getline(cin >> ws, input); // ws skips leading whitespace left by previous >> reads.
		
		if (!input.empty())
		{
			return input;
		}

		ShowMessage("Input cannot be empty. Please try again.\n");
	}
}

void UI::DrawRandomEventASCII(RandomEvents event)
{
	switch (event)
	{
		case RandomEvents::ReduceAttack:
			ShowMessage("\x1b[35m" + string(R"(
                 .--.
              .-(    ).
             (___.__)__)
              * . * . *
            * . * . * . *
			)") + "\x1b[0m\n");
		break;
		case RandomEvents::ReduceDefense:
			ShowMessage("\x1b[35m" + string(R"(
                  .--.
               .-(    ).
              (___.__)__)
               ' ' ' ' '
                ' ' ' ' '
			)") + "\x1b[0m\n");
		break;
		case RandomEvents::ReduceMana:
			ShowMessage("\x1b[35m" + string(R"(
                 .--.  ~ ~ ~>
              .-(    ).  ~ ~ ~ ~>
             (___.__)__) ~ ~ ~>
			)") + "\x1b[0m\n");
		break;
	}
}

void UI::DrawGameStartASCII()
{
	ShowMessage(
		"\x1b[91m" + string(R"(                  ___  _ _  ___    ___   _   ___ ___ _   ___    ___  ___ __ __  _   _   ___ )") + "\n"
		+ "\x1b[93m" + string(R"(                 | . \| \ || . \  | . > / \ |_ _|_ _| | | __>  | . \|   |\ \ / / \ | | | __>)") + "\n"
		+ "\x1b[92m" + string(R"(                 | | ||   || | |  | . \| o | | | | || |_| _>   |   /| O | \ / | o || |_| _> )") + "\n"
		+ "\x1b[94m" + string(R"(                 |___/|_\_||___/  |___/|_n_| |_| |_||___|___>  |_\_\`___' |_| |_n_||___|___>)")
		+ "\x1b[0m\n"
	);
}

void UI::DrawGameWonASCII()
{
	ShowMessage("\x1b[32m" + string(R"(
                  _ _ _  ___  ___  ___  ___ __ __  ___
                 | | | |/  _||_ _||   || . \\ \ /  | |
                 | ' | || |_  | | | O ||   / \ /   | |
                  \_/|_|\___/ |_| `___'|_\_\ |_|    O
            )") + "\x1b[0m\n");
}

void UI::DrawGameOverASCII()
{
	ShowMessage("\x1b[31m" + string(R"(
                 ___   _   __ __ ___    ___  _ _ ___ ___ 
                /  _| / \ |  \  | __>  /   \| | | __| . \
                | <_ | o ||     | _>   | O || ' | _>|   /
                `___/|_n_||_|_|_|___>  \___/|__/|___|_\_\
            )") + "\x1b[0m\n");
}

void UI::PrintRules()
{
	ShowMessage("ABILITY STATS DISTRIBUTION\n");
	ShowMessage("Each score starts in " + to_string(kBaseStat) + ".\n");
	ShowMessage("You have " + to_string(kExtraPoints) + " additional points to distribute.\n") ;
	ShowMessage("Maximum per characteristic: " + to_string(kMaxStat) + ".\n") ;
	ShowMessage("Ability stats: strength, mana, speed, defense.\n") ;
	ShowMessage("Health is calculated automatically: 80 + defense * 4 + strength * 2.\n") ;
}

void UI::PrintStatsPreview(int str, int man, int spd, int def)
{
	ShowMessage("Summary\n") ;
	ShowMessage("Strength: "+ to_string(str)+ "\n");
	ShowMessage("Mana: " + to_string(man) + "\n");
	ShowMessage("Speed: " + to_string(spd) + "\n");
	ShowMessage("Defense: " + to_string(def) + "\n");
	ShowMessage("Health: " + to_string(GameManager::getInstance()->ComputeHealth(str, def)) + " (derived)\n");
}

int UI::AskPointsForStat(std::string statName, int currentValue, int remainingPoints)
{
	// A stat cannot exceed kMaxStat, so the addable amount is capped by both kMaxStat and remainingPoints.
	const int maxAddable = kMaxStat - currentValue;
	if (maxAddable <= 0)
	{
		ShowMessage(statName + " is already at maximum (" + to_string(kMaxStat) + ").\n");
		return 0;
	}

	const int cap = std::min(maxAddable, remainingPoints);

	while (true)
	{
		ShowMessage("Points at " + statName
			+ " (current " + to_string(currentValue)
			+ ", you can add 0.." + to_string(cap)
			+ ", you have " + to_string(remainingPoints) + "): \n");

		int input = 0;
		if (!ReadInt(input))
		{
			ShowMessage("Invalid input. Enter an integer.\n") ;
			continue;
		}

		if (input < 0 || input > cap)
		{
			ShowMessage("Quantity out of range. Must be between 0 and " + to_string(cap) + ".\n");
			continue;
		}
		return input;
	}
}


