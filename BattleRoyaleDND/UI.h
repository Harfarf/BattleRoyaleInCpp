#pragma once
#include <string>
#include <vector>
#include <list>
#include <iostream>
#include <stdexcept>
#include "Character.h"
#include "WeaponManager.h"
#include "CharacterManager.h"

enum class RandomEvents {
	ReduceAttack = 0,
	ReduceDefense = 1,
	ReduceMana = 2
};

class UI
{
	friend class GameManager;
	friend class WeaponManager;

	private:
		static constexpr int kBaseStat = 1;
		static constexpr int kExtraPoints = 16;
		static constexpr int kMaxStat = 10;
		static UI* instance;

		/// @brief Shows a numbered menu and returns the selected index (0-based).
		/// @param title Menu title.
		/// @param options Menu entries.
		/// @return Index of the chosen option in [0, options.size() - 1], or -1 if options is empty.
		int ShowMenu(std::string title, std::vector<std::string> options);
		void DisplayCharacterStats(Character* character);

		/// @brief Displays the current battle status, including dead contenders and the full attack order.
		/// @param contendants Characters in the battle, including the player.
		/// @param turn Current turn number.
		void DisplayBattleStatus(std::list<Character*> contendants, int turn);

		/// @brief Asks the user for an integer within [min, max], retrying on invalid input.
		/// @param reason Prompt shown to the user.
		/// @param min Lower bound (inclusive).
		/// @param max Upper bound (inclusive).
		/// @return The validated integer.
		int AskInt(std::string reason, int min, int max);

		/// @brief Asks the user for a yes/no answer.
		/// @param reason Prompt shown to the user.
		/// @return true for 'y', false for 'n'. Other inputs are rejected and re-prompted.
		bool AskBool(std::string reason);

		/// @brief Asks the user for a non-empty string.
		/// @param reason Prompt shown to the user.
		/// @return The entered string.
		std::string AskString(std::string reason);

		void DrawGameOverASCII();
		void DrawGameWonASCII();
		void DrawGameStartASCII();

		/// @brief Draws the ASCII art corresponding to the given random event.
		/// @param event Event to draw.
		void DrawRandomEventASCII(RandomEvents event);
		UI() = default;
		void PrintRules();

		/// @brief Previews the current stats and the points still to allocate.
		/// @param str Current strength.
		/// @param man Current mana.
		/// @param spd Current speed.
		/// @param def Current defense.
		void PrintStatsPreview(int str, int man, int spd, int def);

		/// @brief Asks how many points to assign to a stat, clamped to [0, remainingPoints] and kMaxStat.
		/// @param statName Stat being allocated (for the prompt).
		/// @param currentValue Current value of the stat.
		/// @param remainingPoints Points still available to assign.
		/// @return Number of points to add (0 or more).
		int  AskPointsForStat(std::string statName, int currentValue, int remainingPoints);

		/// @brief Reads an integer from input.
		/// @param out Receives the parsed integer on success; unchanged on failure.
		/// @return true if parsing succeeded; false otherwise.
		bool ReadInt(int& out);

	public:
		~UI() = default;

		/// @brief Returns the singleton instance, lazily created on first call.
		/// @return Non-owning pointer; do not delete it.
		/// @note Not thread-safe; assumes single-threaded use.
		static UI* getInstance();

		/// @brief Prints a message to the console.
		/// @param text Text to print (ANSI escape codes are passed through).
		void ShowMessage(std::string text);
};