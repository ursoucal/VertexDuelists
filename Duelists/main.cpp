#include <iostream>
#include "raylib.h"
#include "CombatLog.h"
#include "Player.h"
#include "Enemy.h"
#include <map>
#include <functional>

float SHORT_MESSAGE_DURATION = 3.0f;
float LONG_MESSAGE_DURATION = 6.0f;
bool CAN_INPUT = true;
float INPUT_COOLDOWN = 2.9f;
float TIME_SINCE_LAST_INPUT = 0.0f;


enum GameState {WAITING_FOR_INPUT, PROCESSING, GAME_OVER};
void DrawOutcome(Player& MainPlayer, Enemy& MainEnemy, Action PlayerAction, GameState& State, int& RoundNumber);
void ProcessOutcome(Player& Mainplayer, Enemy& MainEnemy, Action PlayerAction);
void DrawWaitForInput(Action& PlayerAction, GameState& State, Player& MainPlayer);


struct CombatOutcome 
{
	std::string OutcomeText;
	Color TextColor;
	std::function<void(Player&, Enemy&)> GameplayResult = [](Player&, Enemy&) {};
};

int main(void)
{
	// Raylib Init
	const int screenWidth = 800;
	const int screenHeight = 600;
	InitWindow(screenWidth, screenHeight, "Dueling Game");


	// Game Init
	Texture2D Background = LoadTexture("../SourceArt/Arena.png");
	int FramesCounter = 0;
	int FramesSpeed = 6;
	int CurrentFrame = 0;
	SetTargetFPS(60);              

	// Player Init
	Player MainPlayer(5, 2, 2, 2, "Hero");
	Vector2 PlayerPosition = { 255.0f, 150.0f };
	
	MainPlayer.AddTextureSprite("../SourceArt/Characters/Knight/Knight_IdleBlinking_Sprite.png");
	MainPlayer.AddTextureSprite("../SourceArt/Characters/Knight/Knight_Attacking_Sprite.png");
	MainPlayer.AddTextureSprite("../SourceArt/Characters/Knight/Knight_Taunt_Sprite.png");
	MainPlayer.AddTextureSprite("../SourceArt/Characters/Knight/Knight_Hurt_Sprite.png");

	Rectangle PlayerRect = { 0.0f, 0.0f, static_cast<float>(MainPlayer.SpriteC.TextureArray[MainPlayer.SpriteC.CurrentSprite].width / 4), static_cast<float>(MainPlayer.SpriteC.TextureArray[MainPlayer.SpriteC.CurrentSprite].height / 3) };


	// Enemy Init
	Enemy MainEnemy(2, 1, 0, 1, "Goblin");
	Vector2 EnemyPosition = { 380.0f, 160.0f };

	MainEnemy.AddTextureSprite("../SourceArt/Characters/Goblin/Goblin_IdleBlinking_Sprite.png");
	MainEnemy.AddTextureSprite("../SourceArt/Characters/Goblin/Goblin_Attacking_Sprite.png");
	MainEnemy.AddTextureSprite("../SourceArt/Characters/Goblin/Goblin_Attacking_Sprite.png");
	MainEnemy.AddTextureSprite("../SourceArt/Characters/Goblin/Goblin_Hurt_Sprite.png");
	
	Rectangle EnemyRect = { 0.0f, 0.0f, static_cast<float>(MainEnemy.SpriteC.TextureArray[MainEnemy.SpriteC.CurrentSprite].width / 4), static_cast<float>(MainEnemy.SpriteC.TextureArray[MainEnemy.SpriteC.CurrentSprite].height / 3) };
	EnemyRect.width = -EnemyRect.width; //Flip image
	
	int RoundNumber = 1;
	bool GameOver = false;

	GameState State = WAITING_FOR_INPUT;
	Action PlayerAction = NONE;

	while (!WindowShouldClose())
	{

		TIME_SINCE_LAST_INPUT += GetFrameTime();

		// Player Sprite Test
		FramesCounter++;
		if (FramesCounter >= (60/FramesSpeed))
		{
		
			FramesCounter = 0;
			CurrentFrame++;

			if (CurrentFrame > 3)
			{
				CurrentFrame = 0;
			}

			PlayerRect.x = static_cast<float>(CurrentFrame) * MainPlayer.GetCurrentTexture().width / 4; 
			PlayerRect.y = static_cast<float>(CurrentFrame) * MainPlayer.GetCurrentTexture().height/ 3;

			EnemyRect.x = static_cast<float>(CurrentFrame) * MainEnemy.GetCurrentTexture().width / 4;
			EnemyRect.y = static_cast<float>(CurrentFrame) * MainEnemy.GetCurrentTexture().height / 3;
		
		}


		BeginDrawing(); // Begin frame rendering
		ClearBackground(BLACK);
		DrawTexture(Background, 0, 0, WHITE);

		// Player Sprite Test
		DrawTextureRec(MainPlayer.GetCurrentTexture(), PlayerRect, PlayerPosition, WHITE);
		DrawTextureRec(MainEnemy.GetCurrentTexture(), EnemyRect, EnemyPosition, WHITE);

		CombatLog::DrawMessages();

		if (State == GAME_OVER)
		{
			DrawText("Game Over. Press ESC to exit.", 200, 200, 20, RED);
			EndDrawing(); // Finalize frame rendering
			continue;
		}

		DrawText(("Round " + std::to_string(RoundNumber)).c_str(), 10, 10, 20, LIGHTGRAY);

		if (State == WAITING_FOR_INPUT)
		{
			DrawWaitForInput(PlayerAction, State, MainPlayer);
		}
		else if (State == PROCESSING)
		{
			DrawOutcome(MainPlayer, MainEnemy, PlayerAction, State, RoundNumber);
		}

		// Reset animations to Idle
		if (CAN_INPUT)
		{
			MainPlayer.SpriteC.CurrentSprite = 0;
			MainEnemy.SpriteC.CurrentSprite = 0;
		}

		EndDrawing();
	}

	UnloadTexture(Background);
	MainPlayer.UnloadAllTextures();
	MainEnemy.UnloadAllTextures();
	CloseWindow();
	return 0;
}


void DrawWaitForInput(Action& PlayerAction, GameState& State, Player& MainPlayer)
{

	
	if (State != WAITING_FOR_INPUT) return;

	DrawText("Choose an Action - (1: Attack, 2: Parry, 3: Defend)", 10, 30, 20, YELLOW);


	if(CAN_INPUT)
	{
		switch (GetKeyPressed())
		{

		case KEY_ONE:
			PlayerAction = ATTACK;
			State = PROCESSING;
			CAN_INPUT = false;
			TIME_SINCE_LAST_INPUT = 0.0f;
			MainPlayer.SpriteC.CurrentSprite = 1;
			break;

		case KEY_TWO:
			if (MainPlayer.GetStamina() > 0)
			{
				PlayerAction = PARRY;
				State = PROCESSING;
				CAN_INPUT = false;
				TIME_SINCE_LAST_INPUT = 0.0f;
				MainPlayer.SpriteC.CurrentSprite = 2;

				break;
			}
			else
			{
				CombatLog::AddMessage("You are exhausted: You cannot Parry until you Defend!", RED, SHORT_MESSAGE_DURATION);
				break;
			}

		case KEY_THREE:
			if (MainPlayer.GetStamina() >= MainPlayer.GetMaxStamina())
			{
				CombatLog::AddMessage("The hero is already at max stamina!", RED, SHORT_MESSAGE_DURATION);
				PlayerAction = DEFEND;
				State = PROCESSING;
				MainPlayer.SpriteC.CurrentSprite = 3;
				CAN_INPUT = false;
				TIME_SINCE_LAST_INPUT = 0.0f;
				break;
			}
			else 
			{
				PlayerAction = DEFEND;
				State = PROCESSING;
				CAN_INPUT = false;
				TIME_SINCE_LAST_INPUT = 0.0f;
				MainPlayer.SpriteC.CurrentSprite = 3;
				break;
			}

		default:
			break;

		}

	}

	if (TIME_SINCE_LAST_INPUT > INPUT_COOLDOWN)
	{
		CAN_INPUT = true;
	}

}


void DrawOutcome(Player& MainPlayer, Enemy& MainEnemy, Action PlayerAction, GameState& State, int& RoundNumber)
{

	ProcessOutcome(MainPlayer, MainEnemy, PlayerAction);
	State = WAITING_FOR_INPUT;

	if (!MainEnemy.GetIsAlive())
	{
		MainPlayer.HealtoFull();
		RoundNumber++;
		

		if (RoundNumber >= 5)
		{
			CombatLog::AddMessage("Our Hero has defeated all his opponents and is now champion of the arena !!!", GREEN, SHORT_MESSAGE_DURATION);
			State = GAME_OVER;
		}

		else
		{
			CombatLog::AddMessage((MainEnemy.GetName() + " has been defeated by our Hero! A new stronger enemy appears").c_str(), LIGHTGRAY, SHORT_MESSAGE_DURATION);
			MainEnemy.IncreaseDifficulty(RoundNumber);
			CombatLog::AddMessage((MainEnemy.GetName() + " enters the fray!").c_str(), YELLOW, SHORT_MESSAGE_DURATION);
			MainPlayer.InitStats();
			CombatLog::AddMessage("Our Hero Recovers his stamina and energy ready for a new round!", LIGHTGRAY, SHORT_MESSAGE_DURATION);
		}

	}

	if (!MainPlayer.GetIsAlive())
	{
		CombatLog::AddMessage("Our Hero has perished! You must try again!", RED, 15.5f);
		State = GAME_OVER;
	}

}


void ProcessOutcome(Player& MainPlayer, Enemy& MainEnemy, Action PlayerAction)
{
	// Process the round logic based on actions
	Action EnemyAction = MainEnemy.ChooseAction();

	// Lambda for mapping Action to String
	auto GetActionString = [](Action action) -> std::string
		{
			switch (action)
			{
			case ATTACK: return "Attack";
			case DEFEND: return "Defend";
			case PARRY: return "Parry";
			default: return "";
			}
		};

	std::string PlayerActionStr = GetActionString(PlayerAction);
	std::string EnemyActionStr = GetActionString(EnemyAction);

	// Display player and enemy actions
	CombatLog::AddMessage(("Player " + PlayerActionStr + "s").c_str(), LIGHTGRAY, SHORT_MESSAGE_DURATION);
	CombatLog::AddMessage(("Enemy " + EnemyActionStr + "s").c_str(), LIGHTGRAY, SHORT_MESSAGE_DURATION);

	static std::map<std::pair<Action, Action>, CombatOutcome> OutcomeMap =
	{
	{{ATTACK, ATTACK}, {"It's a clash! The weapons ring as they hit each other!", DARKGRAY,	[](Player& player, Enemy& enemy) {}}},
	{{ATTACK, PARRY}, {"Enemy parries the attack!Oh no, our hero is struck!", RED,[](Player& player, Enemy& enemy) {player.UpdateHealth(-(enemy.GetAtkPower() * 2)); }}},
	{{ATTACK, DEFEND}, {"Enemy is defending!The attack is less successful!", LIGHTGRAY,[](Player& player, Enemy& enemy) {enemy.UpdateHealth(-(player.GetAtkPower() / 2));; }}},
	{{PARRY, ATTACK}, {"Our hero masterfully parries! Enemy takes double damage!", GREEN,	[](Player& player, Enemy& enemy) {enemy.UpdateHealth(-(player.GetAtkPower() * 2)); }}},
	{{PARRY, PARRY}, {"Both combatants drain their stamina!", DARKGRAY,	[](Player& player, Enemy& enemy) {player.UpdateStamina(false); enemy.UpdateStamina(false); }}},
	{{PARRY, DEFEND}, {"Our hero misreads the tell and drains his stamina, the enemy recovers!", DARKGRAY, [](Player& player, Enemy& enemy) {player.UpdateStamina(false); enemy.UpdateStamina(true); }}},
	{{DEFEND, ATTACK}, {"Our hero is defending and regains energy! The enemy's attack is less successful!", BLUE,[](Player& player, Enemy& enemy) {	player.UpdateHealth(-(enemy.GetAtkPower() / 2)); player.UpdateStamina(true); }}},
	{{DEFEND, PARRY}, {"The enemy misreads the tell and drains his stamina, our hero recovers!", LIGHTGRAY,	[](Player& player, Enemy& enemy) {player.UpdateStamina(true); enemy.UpdateStamina(false);}}},
	{{DEFEND, DEFEND}, {"Both combatants are recovering energy!", DARKGRAY,	[](Player& player, Enemy& enemy) {player.UpdateStamina(true); enemy.UpdateStamina(true); }}}
	};

	CombatOutcome Outcome = OutcomeMap[{PlayerAction, EnemyAction}];

	// Display the outcome text
	CombatLog::AddMessage(Outcome.OutcomeText.c_str(), Outcome.TextColor, SHORT_MESSAGE_DURATION);
	Outcome.GameplayResult(MainPlayer, MainEnemy);

}