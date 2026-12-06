#pragma once
#include <string>
#include <vector>
#include <list>
#include <iostream>
#include "Character.h"
#include "WeaponManager.h"

class UI
{
	friend class GameManager;
	friend class WeaponManager;
	friend class CharacterManager;

	private:
		static UI* instance;
		int ShowMenu(std::string title, std::vector<std::string> options);
		void ShowMessage(std::string text);
		void DisplayCharacterStats(Character* character);
		void DisplayBattleStatus(std::list<Character*> contendants, int turn);
		int AskInt(std::string reason, int min, int max);
		bool AskBool(std::string reason);
		std::string AskString(std::string reason);
		UI() = default;

	public:
		~UI() = default;
		static UI* getInstance();
};

