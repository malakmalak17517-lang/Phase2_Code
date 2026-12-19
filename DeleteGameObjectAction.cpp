#include "DeleteGameObjectAction.h"
#include "Grid.h"
#include "Card.h"
// done
DeleteGameObjectAction::DeleteGameObjectAction(ApplicationManager* pApp) : Action(pApp)
{
	// The constructor initializes the ApplicationManager pointer data member
}

DeleteGameObjectAction::~DeleteGameObjectAction()
{
}

void DeleteGameObjectAction::ReadActionParameters()
{
	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();
	Input* pIn = pGrid->GetInput();
	pOut->PrintMessage("Click on the object you want to delete");
	objectPosition = pIn->GetCellClicked();
	pOut->ClearStatusBar();
}

void DeleteGameObjectAction::Execute()
{
	Grid* pGrid = pManager->GetGrid();
	ReadActionParameters();
	if (!objectPosition.IsValidCell())
	{
		pGrid->GetOutput()->PrintMessage("Error: Invalid cell! Operation cancelled.");
		return;
	}
	// Check if there is a game object at the clicked position
	Card* pCard = pGrid->HasCard(objectPosition);
	Elevator* pElevator = pGrid->HasElevator(objectPosition);
	if (pCard || pElevator)
	{
		pGrid->RemoveObjectFromCell(objectPosition);
		pGrid->GetOutput()->PrintMessage("Game object deleted successfully.");
	}
	else
	{
		pGrid->GetOutput()->PrintMessage("Error: the selected cell does not contain a game object. Operation cancelled.");
	}
	
}
