#include "Enemy.h"
#include <random>

Enemy::Enemy(int Health, int Attackpower, int Armor, std::string Name) : Character(Health, Attackpower, Armor, Name), RNG(std::random_device{}()), Distribution(0, 2)
{

}

Action Enemy::ChooseAction()
{
	int Input = Distribution(RNG);
	
	return GetActionFromInput(Input);
}

void Enemy::IncreaseDifficulty(int RoundNumber)
{
	switch (RoundNumber)
	{
	case 1:
		return;
	case 2:
		Health += RoundNumber;
		Name = "Goblin Warrior";
		break;
	case 3:
		Health += RoundNumber;
		AttackPower += RoundNumber;
		Name = "Gladiator";
		break;
	case 4:
		Health += RoundNumber;
		AttackPower += RoundNumber;
		Name = "Beserker";
		break;
	case 5:
		Health += RoundNumber;
		AttackPower += RoundNumber;
		Armor += RoundNumber / 2;
		Name = "Knight Champion";
		break;
	}

}