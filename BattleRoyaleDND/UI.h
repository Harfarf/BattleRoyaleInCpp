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
		int ShowMenu(std::string title, std::vector<std::string> options);
		void DisplayCharacterStats(Character* character);
		void DisplayBattleStatus(std::list<Character*> contendants, int turn);
		int AskInt(std::string reason, int min, int max);
		bool AskBool(std::string reason);
		std::string AskString(std::string reason);
		void DrawGameOverASCII();
		void DrawGameWonASCII();
		void DrawGameStartASCII();
		void DrawRandomEventASCII(RandomEvents event);
		UI() = default;
		void PrintRules();
		void PrintStatsPreview(int str, int man, int spd, int def);
		int  AskPointsForStat(std::string statName, int currentValue, int remainingPoints);
		bool ReadInt(int& out);

	public:
		~UI() = default;
		static UI* getInstance();
		void ShowMessage(std::string text);
};