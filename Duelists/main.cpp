

#include <iostream>
#include "Player.h"
#include "Enemy.h"
#include "raylib.h"


enum GameState {WAITING_FOR_INPUT, PROCESSING, GAME_OVER, INFO };

void ProcessOutcome(Player& MainPlayer, Enemy& MainEnemy, Action PlayerAction);

int main(void)
{


	const int screenWidth = 800;
	const int screenHeight = 600;
	InitWindow(screenWidth, screenHeight, "Dueling Game");
	SetTargetFPS(60);

	Player MainPlayer(5, 2, 2, "Hero");
	Enemy MainEnemy(1, 1, 0, "Goblin");
	int RoundNumber = 1;
	bool GameOver = false;

	GameState State = WAITING_FOR_INPUT;
	GameState StateBuffer = WAITING_FOR_INPUT;

	Action PlayerAction = NONE;

	while (!WindowShouldClose())
	{
		if (State == INFO)
		{
			WaitTime(3);
			State = StateBuffer;
		}

		BeginDrawing();
		ClearBackground(BLACK);

		if (State == GAME_OVER)
		{
			
			DrawText("Game Over. Press ESC to exit.", 190, 300, 20, LIGHTGRAY);
			EndDrawing();
			continue;
		}

		std::string RoundMessage = "Round " + std::to_string(RoundNumber);
		DrawText(RoundMessage.c_str(), 10, 15, 20, LIGHTGRAY);

		if (State == WAITING_FOR_INPUT)
		{
			DrawText("Choose an action = (1-Attack, 2-Parry, 3-Defend)", 10, 300, 20, GREEN);
			switch (GetKeyPressed())
			{
			case KEY_ONE:
				PlayerAction = ATTACK;
				State = PROCESSING;
				break;
			case KEY_TWO:
				PlayerAction = PARRY;
				State = PROCESSING;
				break;
			case KEY_THREE:
				PlayerAction = DEFEND;
				State = PROCESSING;
				break;
			default:
				DrawText("Invalid Key Press! Please press 1, 2, or 3", 10, 320, 20, RED);
				break;
			}
		}
		else if (State == PROCESSING)
		{		
			ProcessOutcome(MainPlayer, MainEnemy, PlayerAction);
			StateBuffer = WAITING_FOR_INPUT;

			if (!MainEnemy.isAlive())
			{
				

				RoundNumber += 1;
				if (RoundNumber > 5)
				{
					DrawText("Game won!", 190, 200, 20, LIGHTGRAY);
					StateBuffer = GAME_OVER;
				}
				else
				{
					DrawText((MainEnemy.GetName() + " has been defeated by our hero!  A new stronger enemy appears!").c_str(), 200, 150, 20, LIGHTGRAY);
					MainEnemy.IncreaseDifficulty(RoundNumber);
					DrawText((MainEnemy.GetName() + " enters the fray").c_str(), 200, 125, 20, YELLOW);
					StateBuffer = WAITING_FOR_INPUT;

				}
				
			}


			if (!MainPlayer.isAlive())
			{
				DrawText(" our hero has perished! you must try again!", 220, 200, 20, RED);
				StateBuffer = GAME_OVER;
			}
			State = INFO;
		}


		EndDrawing();
	}

	CloseWindow();
	return 0;
}





void ProcessOutcome(Player& MainPlayer, Enemy& MainEnemy, Action PlayerAction)
{


	Action EnemyAction = MainEnemy.ChooseAction();


	std::string PlayerActionString = (PlayerAction == ATTACK) ? "Attack" : (PlayerAction == DEFEND) ? "Defend" : "Parry";
	std::string EnemyActionString = (PlayerAction == ATTACK) ? "Attack" : (PlayerAction == DEFEND) ? "Defend" : "Parry";

	DrawText(("Player " + PlayerActionString + "s").c_str(), 10, 40, 20, LIGHTGRAY);
	DrawText(("Enemy " + EnemyActionString + "s").c_str(), 10, 60, 20, LIGHTGRAY);

	switch (PlayerAction)
	{
	case ATTACK:
		if (EnemyAction == ATTACK)
		{
			DrawText("It's a clash! The weapons ring as they hit each other!", 100, 100, 20, LIGHTGRAY);
		}
		else if (EnemyAction == PARRY)
		{
			DrawText((MainEnemy.GetName() + " parries the attack! Oh no our hero is struck!").c_str(), 100, 100, 20, LIGHTGRAY);
			MainPlayer.UpdateHealth(-(MainEnemy.GetAtkPower() * 2));
		}
		else if (EnemyAction == DEFEND)
		{
			DrawText((MainEnemy.GetName() + " defends!").c_str(), 100, 100, 20, LIGHTGRAY);
			MainEnemy.UpdateHealth(-(MainPlayer.GetAtkPower() / 2));
		}
		break;
	case PARRY:
		if (EnemyAction == ATTACK)
		{
			DrawText((MainPlayer.GetName() + " defends!").c_str(), 100, 100, 20, LIGHTGRAY);
			MainPlayer.UpdateHealth(-(MainEnemy.GetAtkPower() / 2));
		}
		else if (EnemyAction == PARRY)
		{
			DrawText((MainPlayer.GetName() + " Our hero parries!").c_str(), 100, 100, 20, LIGHTGRAY);
			MainEnemy.UpdateHealth(-(MainPlayer.GetAtkPower() * 2));
		}
		else if (EnemyAction == DEFEND)
		{
			DrawText("Nothing Happens!", 190, 100, 20, LIGHTGRAY);

		}
		break;
	case DEFEND:
		if (EnemyAction == ATTACK)
		{
			DrawText("our hero defends an attack!", 100, 100, 20, LIGHTGRAY);
			MainPlayer.UpdateHealth(-(MainEnemy.GetAtkPower() / 2));
		}
		else if (EnemyAction == PARRY)
		{
			DrawText((MainPlayer.GetName() + " Our hero defends a parry!").c_str(), 100, 100, 20, LIGHTGRAY);
		}
		else if (EnemyAction == DEFEND)
		{
			DrawText("both defend!", 190, 100, 20, LIGHTGRAY);
		}
		break;
	case NONE:
		break;
	default:
		break;
	}
}