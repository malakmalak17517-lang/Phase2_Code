#pragma once
#include "Action.h"

class NewGameAction :
    public Action
{
public:
	NewGameAction(ApplicationManager* pApp);
	virtual void Execute(); // Executes action
	virtual void ReadActionParameters();// will not be used as there are no parameters but we need to implement it as it is a pure virtual function in the base class
	virtual ~NewGameAction();
};

