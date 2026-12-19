#include "SaveGridAction.h"
#include "Grid.h"
#include "fstream"
// done
SaveGridAction::SaveGridAction(ApplicationManager* pApp) : Action(pApp)
{
	// The constructor initializes the ApplicationManager pointer data member
}

SaveGridAction::~SaveGridAction()
{
}

void SaveGridAction::ReadActionParameters()
{
	Grid* pGrid = pManager->GetGrid();
	Output* pOut = pGrid->GetOutput();
	Input* pIn = pGrid->GetInput();
	pOut->PrintMessage("Enter the filename to save the grid: ");
	filename = pIn->GetString(pOut);
	pOut->ClearStatusBar();
	filename += ".txt";
}

void SaveGridAction::Execute()
{
	Grid* pGrid = pManager->GetGrid();
	ReadActionParameters();
	// Open the file for writing (creates it if it doesn't exist)
	ofstream outFile(filename.c_str(), ios::out | ios::trunc);
	if (outFile.fail())
	{
		pGrid->GetOutput()->PrintMessage("Error: Unable to open file for writing.");
		return;
	}
	// Save the grid state to the file
	outFile << pGrid->GetObjectCount(ELEVATOR) << "\n";
	pGrid->SaveAll(outFile, ELEVATOR);
	outFile << pGrid->GetObjectCount(CARD) << "\n";
	pGrid->SaveAll(outFile, CARD);
	outFile.close();
	pGrid->GetOutput()->PrintMessage("Grid saved successfully to " + filename);
}
