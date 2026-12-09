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
		int numberOfEnemies = 99; // default = max allowed; overwritten by ConfigureGame
		bool wantRandomEvents = false;
		int probabilityOfRandomEvents = 50; // percentage (0-100)
		bool endGame = false;
		bool win = false;
		Player* player; // owned by GameManager; freed in StartGame
		std::string playerName;
		std::list<Character*> enemyPool; // owned by GameManager; each element must be freed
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
		void StartBattle();
		bool EndBattle();
		void OnDayFinished();
		void EndGame();

		/// @brief Frees every enemy in the list except the player, then clears the list.
		/// @param enemies List to free; left empty on return.
		void DeleteEnemies(std::list<Character*>& enemies);
		int CountEnemiesAlive(const std::list<Character*>& battle) const;

		/// @brief Prompts the player to choose a living enemy from the given list.
		/// @param listOfContendants Candidates; may be empty or contain dead/player entries (filtered out).
		/// @return Selected target, or nullptr if no valid target exists.
		Character* SelectPlayerTarget(std::list<Character*> listOfContendants);
	    int  ComputeHealth(int strength, int defense) const;


	public:
		GameManager(const GameManager&) = delete;
		GameManager& operator=(const GameManager&) = delete;
		~GameManager() = default;

		/// @brief Returns the singleton instance, lazily created on first call.
		/// @return Non-owning pointer; do not delete it.
		/// @note Not thread-safe; assumes single-threaded use.
		static GameManager* getInstance();

		/// @brief Runs the full game loop: configuration, day cycle, battles and end screen.
		void StartGame();
};

