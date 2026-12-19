#pragma once
#include "Action.h"
// done
class EditCardAction : public Action
{
private:
	CellPosition cardPosition; // Position of the card to be edited
public:
	EditCardAction(ApplicationManager* pApp);
	virtual void ReadActionParameters();
	virtual void Execute();
	~EditCardAction();
};

