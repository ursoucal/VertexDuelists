

#include <iostream>
#include "Player.h"
#include "Enemy.h"
#include "Log.h"



void ProcessOutcome(Player& MainPlayer, Enemy& MainEnemy);

int main()
{
    
    Player MainPlayer(5, 2, 2, "Hero");
    Enemy MainEnemy(1, 1, 0, "Goblin");
    int RoundNumber = 1;

    while (MainPlayer.isAlive())
    {
        Log::Seperator();
        Log::LogMessage(LOG_DEFAULT, "Round " + std::to_string(RoundNumber));
        Log::Seperator();
        ProcessOutcome(MainPlayer, MainEnemy);



        if (!MainEnemy.isAlive())
        {
            Log::LogMessage(LOG_DEFAULT, MainEnemy.GetName() + " has been defeated by our hero!  A new stronger enemy appears!");

            RoundNumber += 1;
            if (RoundNumber > 5)
            {
                Log::LogMessage(LOG_DEFAULT, "Game won!");

                break;
            }
            MainEnemy.IncreaseDifficulty(RoundNumber);
        }

    }

    if (!MainPlayer.isAlive())
    {
        Log::LogMessage(LOG_DEFAULT, " our hero has perished! you must try again!");
    }

    Log::LogMessage(LOG_DEFAULT, "Thanks for playing!");


    return 0;
}

void ProcessOutcome(Player& MainPlayer, Enemy& MainEnemy)
{


    Action PlayerAction = MainPlayer.ChooseAction();
    Action EnemyAction = MainEnemy.ChooseAction();

    std::string PlayerActionString = (PlayerAction == ATTACK) ? "Attack" : (PlayerAction == DEFEND) ? "Defend" : "Parry";
    std::string EnemyActionString = (PlayerAction == ATTACK) ? "Attack" : (PlayerAction == DEFEND) ? "Defend" : "Parry";

    Log::LogMessage(LOG_DEFAULT, "Player " + PlayerActionString + "s");
    Log::LogMessage(LOG_DEFAULT, "Enemy " + EnemyActionString + "s");

    switch (PlayerAction)
    {
    case ATTACK:
        if (EnemyAction == ATTACK)
        {
            Log::LogMessage(LOG_DEFAULT, "It's a clash! The weapons ring as they hit eachother!");
        }
        else if (EnemyAction == PARRY)
        {
            Log::LogMessage(LOG_DEFAULT, MainEnemy.GetName() + " parries the attack! Oh no our hero is struck!");
            MainPlayer.UpdateHealth(-(MainEnemy.GetAtkPower() * 2));
        }
        else if (EnemyAction == DEFEND)
        {
            Log::LogMessage(LOG_DEFAULT, MainEnemy.GetName() + " defends!");
            MainEnemy.UpdateHealth(-(MainPlayer.GetAtkPower() / 2));
        }
        break;
    case PARRY:
        if (EnemyAction == ATTACK)
        {
            Log::LogMessage(LOG_DEFAULT, MainPlayer.GetName() + " defends!");
            MainPlayer.UpdateHealth(-(MainEnemy.GetAtkPower() / 2));
        }
        else if (EnemyAction == PARRY)
        {
            Log::LogMessage(LOG_DEFAULT, MainPlayer.GetName() + " Our hero parries!");
            MainEnemy.UpdateHealth(-(MainPlayer.GetAtkPower() * 2));
        }
        else if (EnemyAction == DEFEND)
        {
            Log::LogMessage(LOG_DEFAULT, MainPlayer.GetName() + " Nothing Happens!");

        }
        break;
    case DEFEND:
        if (EnemyAction == ATTACK)
        {
            Log::LogMessage(LOG_DEFAULT, "our hero defends an attack!");
            MainPlayer.UpdateHealth(-(MainEnemy.GetAtkPower() / 2));
        }
        else if (EnemyAction == PARRY)
        {
            Log::LogMessage(LOG_DEFAULT, MainPlayer.GetName() + " Our hero defends a parry!");
        }
        else if (EnemyAction == DEFEND)
        {
            Log::LogMessage(LOG_DEFAULT, "both defend!");
        }
        break;
    case NONE:
        break;
    default:
        break;
    }
}