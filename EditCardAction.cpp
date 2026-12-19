#include "EditCardAction.h"
#include "Grid.h"
#include "Card.h"
#include "CardEleven.h"
#include "CardTwelve.h"

EditCardAction::EditCardAction(ApplicationManager* pApp) : Action(pApp)
{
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

void EditCardAction::Execute()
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
		if (pCard->getcardNumber() == 11) // reset flag to edit static price and fees
		{
			CardEleven::ResetPriceEntered();
		}
		else if (pCard->getcardNumber() == 12) // reset flag to edit static price
		{
			CardTwelve::ResetPriceEntered();
		}

		pCard->ReadCardParameters(pGrid);
		pGrid->GetOutput()->PrintMessage("Card updated successfully.");
	}
	else
	{
		pGrid->GetOutput()->PrintMessage("Error: the selected cell does not contain a card. Operation cancelled.");
	}
}