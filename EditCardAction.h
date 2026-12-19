#pragma once
#include "Action.h"
class EditCardAction : public Action
{
private:
	CellPosition cardPosition; // Position of the card to be edited
public:
	EditCardAction(ApplicationManager* pApp);
	virtual void ReadActionParameters(Grid* pGrid);
	virtual void Execute();
	~EditCardAction();
};

