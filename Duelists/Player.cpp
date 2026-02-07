#include "Player.h"
#include <iostream>
#include "raylib.h"

Player::Player(int Health, int Attackpower, int Armor, std::string Name) : Character(Health, Attackpower, Armor, Name)
{

}

Action Player::ChooseAction()
{
	int Input;

	while (true)
	{
		DrawText("Choose an action! - (1: Attack, 2: parry, 3: defend)", 230, 130, 20, LIGHTGRAY);
		std::cin >> Input;

		if (std::cin.fail() || Input < 1 || Input > 3)
		{
			std::cin.clear();
			std::cin.ignore(std::numeric_limits <std::streamsize>::max(), '\n');

			DrawText("Invalid input : You must enter 1, 2, or 3 (1: Attack, 2: Parry, 3: Defend)", 230, 220, 20, LIGHTGRAY);
		}
		else
		{
			break;
		}
	}

	Input -= 1;

	return GetActionFromInput(Input);

}