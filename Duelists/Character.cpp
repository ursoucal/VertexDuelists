#include "Character.h"
#include <iostream>


Character::Character(int Health, int AttackPower, int Armor, std::string Name) : Health(Health), AttackPower(AttackPower), Armor(Armor), Name(Name) {}

void Character::UpdateHealth(int Amount)
{
	Health += Amount;
	if (Health <= 0) Health = 0;
	std::cout << Name << " has " << Health << " health remaining!" << std::endl;
}

void Character::UpdateStamina(int Amount)
{
	Stamina += Amount;
}

bool Character::isAlive() const
{
	if (Health > 0)
	{
		return true;
	}
	else {
		return false;
	}

}

Action Character::GetActionFromInput(int Input)
{
	switch (Input)
	{
	case 0: return ATTACK;
	case 1: return PARRY;
	case 2: return DEFEND;
	}
	return NONE;
}
