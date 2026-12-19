#pragma once
#include "Action.h"

class SaveGridAction : public Action
{
private:
	string filename; // Name of the file to save the grid state
public:
	SaveGridAction(ApplicationManager* pApp); // Constructor
	virtual void ReadActionParameters(Grid* pGrid); // Reads parameters required for action to execute 
	virtual void Execute(); // Executes action 
	~SaveGridAction(); // Destructor
};

