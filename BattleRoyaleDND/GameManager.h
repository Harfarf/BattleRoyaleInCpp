#pragma once
#include <string>
#include <list>
#include <cstdlib>
#include <typeinfo>
#include "UI.h"
#include "CharacterManager.h"
#include "WeaponManager.h"
#include "Player.h"

enum class BattleAction {
	Attack = 0,
	SpecialAttack = 1,
	CheckPlayerStats = 2,
	CheckBattleStats = 3
};

enum class RandomEvents {
	ReduceAttack = 0,
	ReduceDefense = 1,
	ReduceMana = 2
};

class GameManager
{
	private:
		static GameManager* instance;
		bool battleEnded = false;
		int numberOfEnemies = 99;
		bool wantRandomEvents = false;
		int probabilityOfRandomEvents = 50;
		bool endBattleDecision;
		bool endGame = false;
		bool win = false;
		Player* player;
		std::string playerName;
		std::list<Character*> enemyPool;
		int turn = 0;
		int day = 0;

		void DrawGameOverASCII() const
		{
			cout << "\x1b[31m" << R"(
                 ___   _   __ __ ___    ___  _ _ ___ ___ 
                /  _| / \ |  \  | __>  /   \| | | __| . \
                | <_ | o ||     | _>   | O || ' | _>|   /
                `___/|_n_||_|_|_|___>  \___/|__/|___|_\_\
            )" << "\x1b[0m" << endl;
		}
		void DrawGameWonASCII() const
		{
			cout << "\x1b[32m" << R"(
                  _ _ _  ___  ___  ___  ___ __ __  ___
                 | | | |/  _||_ _||   || . \\ \ /  | |
                 | ' | || |_  | | | O ||   / \ /   | |
                  \_/|_|\___/ |_| `___'|_\_\ |_|    O
            )" << "\x1b[0m" << endl;
		}
		void DrawGameStartASCII() const
		{
			cout
				<< "\x1b[91m" << R"(                  ___  _ _  ___    ___   _   ___ ___ _   ___    ___  ___ __ __  _   _   ___ )" << "\n"
				<< "\x1b[93m" << R"(                 | . \| \ || . \  | . > / \ |_ _|_ _| | | __>  | . \|   |\ \ / / \ | | | __>)" << "\n"
				<< "\x1b[92m" << R"(                 | | ||   || | |  | . \| o | | | | || |_| _>   |   /| O | \ / | o || |_| _> )" << "\n"
				<< "\x1b[94m" << R"(                 |___/|_\_||___/  |___/|_n_| |_| |_||___|___>  |_\_\`___' |_| |_n_||___|___>)"
				<< "\x1b[0m" << endl;
		}
		void DrawRandomEventASCII(RandomEvents event);

		GameManager() = default;
		void ConfigureGame();
		void ConfigurePlayer();
		void ConfigureWorld();
		void NextDay();
		void OnSunrise();
		void ConfigureRandomEvent();
		void StartBattle();
		bool EndBattle();
		void OnDayFinished();
		void EndGame();
		Character* SelectPlayerTarget(std::list<Character*> listOfContendants);

	public:
		GameManager(const GameManager&) = delete;
		GameManager& operator=(const GameManager&) = delete;
		~GameManager() = default;
		static GameManager* getInstance();
		void StartGame();
};

