#pragma once
#include "Character.h"
#include <random>

class Enemy : public Character
{
public:
	//pass arguments to chracter parent
	Enemy(int Health, int AttackPower, int Armor, std::string Name);

	Action ChooseAction() override;
	void IncreaseDifficulty(int RoundNumber);

private:

	std::mt19937 RNG;
	std::uniform_int_distribution<> Distribution;

};