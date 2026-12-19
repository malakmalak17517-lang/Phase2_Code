#pragma once
#include "Action.h"
class InputDiceAction : public Action
{
	int diceNumber; // the number entered by the user

public:
	InputDiceAction(ApplicationManager* pApp); // a constructor
	virtual void ReadActionParameters(); // Reads the parameters (diceNumber) 
	virtual void Execute(); // does the action
	virtual ~InputDiceAction(); // a virtual destructor
};

