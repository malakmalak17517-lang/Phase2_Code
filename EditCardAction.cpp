#include "EditCardAction.h"
#include "Grid.h"
#include "Card.h"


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

    if (!cardPosition.IsValidCell())
    {
        pGrid->GetOutput()->PrintMessage("Error: Invalid cell! Operation cancelled.");
        return;
    }

    Card* pCard = pGrid->HasCard(cardPosition);
    if (pCard == NULL)
    {
        pGrid->GetOutput()->PrintMessage("Error: the selected cell does not contain a card. Operation cancelled.");
        return;
    }

    if (!pCard->HasParameters())
    {
        pGrid->GetOutput()->PrintMessage("Error: this card has no values to edit. Operation cancelled.");
        return;
    }

    pCard->PrepareForEdit();
    pCard->ReadCardParameters(pGrid);
    pGrid->GetOutput()->PrintMessage("Card updated successfully.");
}