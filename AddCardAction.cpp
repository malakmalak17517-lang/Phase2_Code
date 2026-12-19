#include "AddCardAction.h"
// done
#include "Input.h"
#include "Output.h"
#include "CardOne.h"
#include "CardTwo.h"
#include "CardThree.h"
#include "CardFour.h"
#include "CardFive.h"
#include "CardSix.h"
#include "CardSeven.h"
#include "CardEight.h"
#include "CardNine.h"
#include "CardTen.h"
#include "CardEleven.h"
#include "CardTwelve.h"
AddCardAction::AddCardAction(ApplicationManager *pApp) : Action(pApp)
{
	// Initializes the pManager pointer of Action with the passed pointer
}

AddCardAction::~AddCardAction()
{
}
//Complete the function with all Card validation 
void AddCardAction::getValidCell(CellPosition& pos)
{
	// Get pointers to Input / Output interfaces from Grid
	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();
	Input* pIn = pGrid->GetInput();


	bool valid = false;
	while (!valid)
	{
		int x = -1; int y = -1;
		pIn->GetPointClicked(x, y);
		if (pIn->IsCancel(x, y))
		{
			CancelAction();
			return;
		}
		if(y < UI.ToolBarHeight || y >= UI.height - UI.StatusBarHeight || x < 0 || x >= UI.width)
		{
			pGrid->PrintErrorMessage("Error: Invalid Cell Position! Click on another cell or Cancel the Action...");
			continue;
		}
		int v = (y - UI.ToolBarHeight) / UI.CellHeight;
		int h = (x / UI.CellWidth);
		CellPosition p(v , h);
		pos = p;

		if (!pos.IsValidCell()) {
			pGrid->PrintErrorMessage("Error: Invalid Cell Position! Click on another cell or Cancel the Action...");
			continue;
		}
		if (pos.GetCellNum() == 1)
		{
			pGrid->PrintErrorMessage("Error : You cannot add a Card in starting Cell #1! Try Again");
			continue;
		}
		else if (pos.GetCellNum() == 99) {
			pGrid->PrintErrorMessage("Error : You cannot add a Card in ending Cell #99! Try Again");
			continue;
		}
		else if (pGrid->HasElevator(pos) != NULL) {
			pGrid->PrintErrorMessage("Error : You cannot add a Card in the cell that contains an Elevator! Try Again");
			continue;
		}
		else if (pGrid->HasCard(pos) != NULL) {
			pGrid->PrintErrorMessage("Error : You cannot add a Card in the cell that contains a card! Try Again");
			continue;
		}
			valid = true;
	}


}
// done hossam
// Implement this function as mentioned in the guideline steps (numbered below) below
void AddCardAction::ReadActionParameters() 
{	
	// == Here are some guideline steps (numbered below) to implement this function ==

	// 1- Get a Pointer to the Input / Output Interfaces
	Grid* pGrid = pManager->GetGrid();
	Input* pIn = pGrid->GetInput();
	Output* pOut = pGrid->GetOutput();
	
	// 2- Read a correct "cardPosition" parameter (its cell position) and set its data member, of course you have to use AddCardAction::getValidCell()
	pOut->PrintMessage("New Card : Click on its Source Cell...");
	CellPosition pos;
	getValidCell(pos);
	if (!pos.IsValidCell()) return;

	// 3- Read a correct "cardNumber" parameter and set its data member
	pOut->PrintMessage("Enter the Number of the Card (1 to 12):");
	int cardNum = 0;
	bool valid = false;
	while (!valid)
	{
		cardNum = pIn->GetInteger(pOut);
		if (cardNum <1 || cardNum > 12)
		{
			pOut->PrintMessage("Error: Number must be between 1 and 12! Enter again:");
			continue;
		}
		valid = true;
	}
	cardPosition = pos;
	cardNumber = cardNum;
	// 4- Clear status bar
	pOut->ClearStatusBar();
}
// Implement this function as mentioned in the guideline steps (numbered below) below
void AddCardAction::Execute() 
{
	// == Here are some guideline steps (numbered below) to implement this function ==

	// 1- The first line of any Action Execution is to read its parameter first
	ReadActionParameters();

	if (!cardPosition.IsValidCell())
		return;

	// 2- Switch case on cardNumber data member and create the appropriate card object type
	Card * pCard = NULL; // will point to the card object type
	switch (cardNumber)
	{
	case 1:
		pCard = new CardOne(cardPosition);
		break;
	case 2:
		pCard = new CardTwo(cardPosition);
		break;
	case 3:
		pCard = new CardThree(cardPosition);
		break;
	case 4:
		pCard = new CardFour(cardPosition);
		break;
	case 5:
		pCard = new CardFive(cardPosition);
		break;
	case 6:
		pCard = new CardSix(cardPosition);
		break;
	case 7:
		pCard = new CardSeven(cardPosition);
		break;
	case 8:
		pCard = new CardEight(cardPosition);
		break;
	case 9:
		pCard = new CardNine(cardPosition);
		break;
	case 10:
		pCard = new CardTen(cardPosition);
		break;
	case 11:
		pCard = new CardEleven(cardPosition);
		break;
	case 12:
		//pCard = new CardTwelve(cardPosition);
		break;
	}

	// 3- if pCard is correctly set in the switch case (i.e. if pCard is pointing to an object -- NOT NULL)
	if (pCard!=NULL)
	{
		// A- We get a pointer to the Grid from the ApplicationManager
		Grid* pGrid = pManager->GetGrid();
		// B- Make the "pCard" reads its card parameters: ReadCardParameters(), It is virtual and depends on the card type
		pCard->ReadCardParameters(pGrid);
		// C- Add the card object to the GameObject of its Cell:
		pGrid->AddObjectToCell(pCard);
	}

	// Here, the card is created and added to the GameObject of its Cell, so we finished executing the AddCardAction

}
void AddCardAction::CancelAction() {
	pManager->GetGrid()->GetOutput()->ClearStatusBar();
}