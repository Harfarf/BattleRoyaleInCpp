#pragma once
#include <string>
#include <vector>
#include <iostream>
#include "Character.h"

class UI
{
	friend class GameManager;

	private:
		int ShowMenu(std::string title, std::vector<std::string> options);
		void ShowMessage(std::string text);
		void DisplayCharacterStats(Character* character);
		void DisplayBattleStatus();
		int AskInt(std::string reason, int min, int max);
		bool AskBool(std::string reason);
		std::string AskString(std::string reason);
		UI() = default;

	public:
		~UI() = default;
};

