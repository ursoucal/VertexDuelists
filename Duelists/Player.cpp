#include "Player.h"
#include <iostream>
#include "Log.h"

Player::Player(int Health, int Attackpower, int Armor, std::string Name) : Character(Health, Attackpower, Armor, Name)
{

}

Action Player::ChooseAction()
{
	int Input;
	while (true)
	{
		Log::LogMessage(LOG_DEFAULT, "Choose an action! - (1: Attack, 2: parry, 3: defend)");
		std::cin >> Input;

		if (std::cin.fail() || Input < 1 || Input > 3)
		{
			std::cin.clear();
			std::cin.ignore(std::numeric_limits <std::streamsize>::max(), '\n');

			Log::LogMessage(LOG_ERROR, "Invalid input : You must enter 1, 2, or 3 (1: Attack, 2: Parry, 3: Defend)");
		}
		else
		{
			break;
		}
	}

	Input -= 1;

	return GetActionFromInput(Input);

}