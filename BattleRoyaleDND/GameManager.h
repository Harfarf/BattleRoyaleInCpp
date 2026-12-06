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

		void DrawGameOverASCII();
		void DrawGameWonASCII();
		void DrawGameStartASCII();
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

