#include "OpenGridAction.h"
// done
#include "Grid.h"
#include <fstream>
#include "Elevator.h"
#include "Card.h"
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

OpenGridAction::OpenGridAction(ApplicationManager* pApp) : Action(pApp)
{
}

OpenGridAction::~OpenGridAction()
{
}

void OpenGridAction::ReadActionParameters()
{
	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();
	Input* pIn = pGrid->GetInput();
	pOut->PrintMessage("Enter the filename to open the grid: ");
	filename = pIn->GetString(pOut);
	pOut->ClearStatusBar();
	filename += ".txt";
}

void OpenGridAction::Execute()
{
	Grid* pGrid = pManager->GetGrid();
	ReadActionParameters();

	// Open the file for reading only
	ifstream inFile(filename.c_str());
	if (inFile.fail())
	{
		pGrid->GetOutput()->PrintMessage("Error: Unable to open file for reading.");
		return;
	}

	for (int i = NumVerticalCells - 1; i >= 0; i--)
	{
		for (int j = 0; j < NumHorizontalCells; j++)
		{
			pGrid->RemoveObjectFromCell(CellPosition(i, j));
		}
	}

	// Load the grid state from the file
	int numElevators = 0;
	inFile >> numElevators;
	if (numElevators > 0)
	{
		Elevator** loadedElevators = new Elevator * [numElevators];
		for (int i = 0; i < numElevators; i++)
		{
			Elevator* pElevator = new Elevator(CellPosition::GetCellPositionFromNum(1));
			pElevator->Load(inFile);
			pGrid->AddObjectToCell(pElevator);
			loadedElevators[i] = pElevator;
		}
		for (int i = 0; i < numElevators; i++)
		{
			loadedElevators[i]->LinkTarget(pGrid);
		}
		delete[] loadedElevators;
	}

	int numCards = 0;
	inFile >> numCards;
	for (int i = 0; i < numCards; i++)
	{
		int cardNum, cellNum;
		inFile >> cardNum >> cellNum; // <--- ده السطر اللي كان ناقص
		CellPosition pos = CellPosition::GetCellPositionFromNum(cellNum);

		Card* pCard = nullptr;
		switch (cardNum)
		{
		case 1: pCard = new CardOne(pos); break;
		case 2: pCard = new CardTwo(pos); break;
		case 3: pCard = new CardThree(pos); break;
		case 4: pCard = new CardFour(pos); break;
		case 5: pCard = new CardFive(pos); break;
		case 6: pCard = new CardSix(pos); break;
		case 7: pCard = new CardSeven(pos); break;
		case 8: pCard = new CardEight(pos); break;
		case 9: pCard = new CardNine(pos); break;
		case 10: pCard = new CardTen(pos); break;
		case 11: pCard = new CardEleven(pos); break;
		case 12: pCard = new CardTwelve(pos); break;
		default: break;
		}
		if (pCard)
		{
			pCard->Load(inFile);
			pGrid->AddObjectToCell(pCard);
		}
	}
	inFile.close();
	pGrid->RedrawAll(); // redraw grid after loading
	pGrid->GetOutput()->PrintMessage("Grid loaded successfully from " + filename);
}