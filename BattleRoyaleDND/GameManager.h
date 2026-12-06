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
	    static constexpr int kBaseStat = 1;
	    static constexpr int kExtraPoints = 16;
	    static constexpr int kMaxStat = 10;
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
	    void PrintRules() const;
	    void PrintStatsPreview(int str, int man, int spd, int def) const;
	    int  ComputeHealth(int strength, int defense) const;
	    // Asks the user how many points to allocate to a specific stat.
		// Returns the allocated points (0 if the user decides not to allocate any).
	    int  AskPointsForStat(const char* statName, int currentValue, int remainingPoints) const;
		// Reads an integer from the console with validation. Returns false if the input is invalid.
	    bool ReadInt(int& out) const;

	public:
		GameManager(const GameManager&) = delete;
		GameManager& operator=(const GameManager&) = delete;
		~GameManager() = default;
		static GameManager* getInstance();
		void StartGame();	
};
