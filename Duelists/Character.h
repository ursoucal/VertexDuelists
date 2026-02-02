#pragma once
#include <string>

enum Action
{
	ATTACK,
	PARRY,
	DEFEND,
	NONE
};


class Character
{

public:
	Character(int Health, int AttackPower, int Armor, std::string Name);

	int GetHealth() const { return Health; }
	std::string GetName() const { return Name; }
	void UpdateHealth(int Amount);
	void UpdateStamina(int Amount);
	bool isAlive() const;
	int GetAtkPower() const { return AttackPower; }

	virtual Action ChooseAction() = 0;
	Action GetActionFromInput(int Input);

protected:
	std::string Name;
	int Health;
	int AttackPower;
	int Armor;
	int Stamina;
};