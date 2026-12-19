#pragma once
#include "Action.h"
class DeleteGameObjectAction : public Action
{
private:
	CellPosition objectPosition; // Position of the object to be deleted
public:
	DeleteGameObjectAction(ApplicationManager* pApp); // Constructor
	virtual void ReadActionParameters(Grid* pGrid); // Reads parameters required for action to execute 
	virtual void Execute(); // Executes action 
	~DeleteGameObjectAction(); // Destructor
};

