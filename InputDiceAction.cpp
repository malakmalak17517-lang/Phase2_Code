#include "InputDiceAction.h"
// done
#include "Grid.h"//we need it to get access to the grid by making a pionter
#include "Input.h"
#include "Output.h"
#include "Player.h"
#include <time.h>// used to in srand to generate random numbers with different seed
InputDiceAction::InputDiceAction(ApplicationManager* pApp) : Action(pApp), diceNumber(0)
{
}

void InputDiceAction::ReadActionParameters()
{
	Grid* pGrid = pManager->GetGrid();//pManager is a pointer to the application manager which is inherited from action class,we call the function GetGrid () to get the pointer to the grid
	Input* pIn = pGrid->GetInput();//get a pointer of input class from grid
	Output* pOut = pGrid->GetOutput();//get a pointer of output class from grid

		//Ask the user to enter a number between 1 and 6
		pOut->PrintMessage("Please enter a number between 1 and 6: ");
		diceNumber = pIn->GetInteger(pOut); // Read the input from the user

		//validation check
		while (diceNumber < 1 || diceNumber > 6)
		{
			pOut->PrintMessage("Invalid input! Please enter a number between 1 and 6: ");
			diceNumber = pIn->GetInteger(pOut); 
		}
		pOut->ClearStatusBar(); // Clear the status bar after reading the input
}

void InputDiceAction::Execute()
{
	//making pointers for every access 
	Grid* pGrid = pManager->GetGrid();
	Input* pIn = pGrid->GetInput();
	Output* pOut = pGrid->GetOutput();

	// check if the game has ended
	if (pGrid->GetEndGame()) {
		pOut->PrintMessage("The game was ended!...");
		return;
	}
	//  Get the "current" player from pGrid
	Player* pPlayer = pGrid->GetCurrentPlayer();
	if (pPlayer->GetSkipTurns() > 0) {
		pGrid->PrintErrorMessage("you are banned from playing this turn. Click to continue...");
		pPlayer->DecreamentSkipTurns();
		pPlayer->SetTotalCancelledTurns(pPlayer->GetTotalCancelledTurns() + 1);
		if (pPlayer->GetTotalCancelledTurns() >= 4 && pPlayer->GetTotalCancelledTurns() % 4 == 0) {
			pPlayer->SetWallet(pPlayer->GetWallet() + 30);
		}
		pGrid->AdvanceCurrentPlayer();
		return;
	}
	// Read the dice number from the user
	ReadActionParameters();
	//the cost 
	int cost = 5 * diceNumber;

	//check if the player has enough coins to pay
	if (pPlayer->GetWallet() < cost)
	{
		pGrid->PrintErrorMessage("You do not have enough coins to perform the action. Click to continue...");

		// Execute a normal Roll Dice action automatically
		srand((int)time(NULL));
		diceNumber = 1 + rand() % 6;
		pOut->PrintMessage("Executing normal Roll Dice instead: you rolled " + to_string(diceNumber));

		pPlayer->Move(pGrid, diceNumber);

		if (pPlayer->GetExtraTurnImmediate())
			pPlayer->SetExtraTurnImmediate(false);
		else
			pGrid->AdvanceCurrentPlayer();

		return;
	}
	else {
		// Deduct the cost from the player's wallet
		pPlayer->SetWallet(pPlayer->GetWallet() - cost);
		// Move the player by the dice number
		pPlayer->Move(pGrid, diceNumber, true);
		//card 4 == true 
		if (pPlayer->GetExtraTurnImmediate()) 
		{
			pPlayer->SetExtraTurnImmediate(false);
		}
		else
		{
			pGrid->AdvanceCurrentPlayer();
		}
	}
}
InputDiceAction::~InputDiceAction()
{
}