#include "CopyCardAction.h"
#include "Grid.h"
// done
CopyCardAction::CopyCardAction(ApplicationManager* pApp) : Action(pApp)
{
	// The constructor initializes the ApplicationManager pointer data member
}

CopyCardAction::~CopyCardAction()
{
}

void CopyCardAction::ReadActionParameters()
{
	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();
	Input* pIn = pGrid->GetInput();

	pOut->PrintMessage("Click on the source cell");
	cardPosition = pIn->GetCellClicked();
	pOut->ClearStatusBar();
}

void CopyCardAction::Execute()
{
	Grid* pGrid = pManager->GetGrid();
	ReadActionParameters();

	// 1. Validate that the clicked cell is inside the grid
	if (!cardPosition.IsValidCell())
	{
		pGrid->GetOutput()->PrintMessage("Error: Invalid cell! Operation cancelled.");
		return;
	}

	// 2. Check if there is a card at the clicked position
	Card* pCard = pGrid->HasCard(cardPosition);
	if (pCard)
	{
		pGrid->SetClipboard(pCard);
		pGrid->GetOutput()->PrintMessage("Card copied to clipboard.");
	}
	else
	{
		pGrid->GetOutput()->PrintMessage("Error: the selected cell does not contain a card. Operation cancelled.");
	}
}