#pragma once
#include "Action.h"

class CopyCardAction : public Action
{
private:
	CellPosition cardPosition; // Position of the card to becopied
public:
	CopyCardAction(ApplicationManager* pApp); // Constructor
	virtual void ReadActionParameters(Grid* pGrid); // Reads parameters required for action to execute 
	virtual void Execute(); // Executes action 
	~CopyCardAction(); // Destructor
};

