#pragma once
#include "character.h"

class Player : public Character
{
public:
	//pass arguments to chracter parent
	Player(int Health, int AttackPower, int Armor, std::string Name);

	Action ChooseAction() override;

};