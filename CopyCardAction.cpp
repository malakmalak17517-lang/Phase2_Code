#include "CopyCardAction.h"
#include "Grid.h"
CopyCardAction::CopyCardAction(ApplicationManager* pApp) : Action(pApp)
{
	// The constructor initializes the ApplicationManager pointer data member
}

CopyCardAction::~CopyCardAction()
{
}

void CopyCardAction::ReadActionParameters(Grid* pGrid)
{
	Output* pOut = pGrid->GetOutput();
	Input* pIn = pGrid->GetInput();

	pOut->PrintMessage("Click on the source cell");
	cardPosition = pIn->GetCellClicked(); 
	pOut->ClearStatusBar();
}

void CopyCardAction::Execute()
{
	Grid* pGrid = pManager->GetGrid();
	ReadActionParameters(pGrid);

	// Check if there is a card at the clicked position
	Card* pCard = pGrid->HasCard(cardPosition);
	if (pCard)
	{
		pGrid->SetClipboard(pCard);
	}
	else
	{
		pGrid->GetOutput()->PrintMessage("Error: the selected cell does not contain a card. Operation cancelled.");
	}
}