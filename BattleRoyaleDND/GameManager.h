#pragma once
#include <string>
#include <list>
#include <cstdlib>
#include <typeinfo>
#include <chrono>
#include <thread>
#include <iostream>
#include <limits>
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

class GameManager
{
	friend class UI;

	private:
		static constexpr int turnPauseMs = 1800;
		static constexpr int actionPauseMs = 1200;
		static GameManager* instance;
		bool battleEnded = false;
		int numberOfEnemies = 99;
		bool wantRandomEvents = false;
		int probabilityOfRandomEvents = 50;
		bool endGame = false;
		bool win = false;
		Player* player;
		std::string playerName;
		std::list<Character*> enemyPool;
		int turn = 0;
		int day = 0;
		int enemiesRemaining = 0;

		GameManager() = default;
		void ConfigureGame();
		void ConfigurePlayer();
		void ConfigureWorld();
		void NextDay();
		void OnSunrise();
		void ConfigureRandomEvent();
		void ResolveAttack(Character* attacker, Character* target);
		void StartBattle();
		bool EndBattle();
		void OnDayFinished();
		void EndGame();
		void DeleteEnemies(std::list<Character*>& enemies);
		int CountEnemiesAlive(const std::list<Character*>& battle) const;
		Character* SelectPlayerTarget(std::list<Character*> listOfContendants);
	    int  ComputeHealth(int strength, int defense) const;


	public:
		GameManager(const GameManager&) = delete;
		GameManager& operator=(const GameManager&) = delete;
		~GameManager() = default;
		static GameManager* getInstance();
		void StartGame();
};

