#include "EditCardAction.h"
#include "Grid.h"
#include "Card.h"
// done
EditCardAction::EditCardAction(ApplicationManager* pApp) : Action(pApp)
{
	// The constructor initializes the ApplicationManager pointer data member
}

EditCardAction::~EditCardAction()
{
}

void EditCardAction::ReadActionParameters()
{
	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();
	Input* pIn = pGrid->GetInput();

	pOut->PrintMessage("Click on the card you want to edit");
	cardPosition = pIn->GetCellClicked(); 
	pOut->ClearStatusBar();
}

void EditCardAction	::Execute()
{
	Grid* pGrid = pManager->GetGrid();
	ReadActionParameters();

	// Check if there is a card at the clicked position
	Card* pCard = pGrid->HasCard(cardPosition);
	if (pCard)
	{
		pCard->ReadCardParameters(pGrid); 
	}
	else
	{
		pGrid->GetOutput()->PrintMessage("Error: the selected cell does not contain a card. Operation cancelled.");
	}
}
