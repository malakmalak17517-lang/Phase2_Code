#include "NewGameAction.h"
#include "Grid.h" 
#include "CardEleven.h"// needed to call ResetOwnership()
#include "CardTwelve.h"// needed to call ResetOwnership()

NewGameAction::NewGameAction(ApplicationManager* pApp):Action(pApp)
{
}

void NewGameAction::Execute()
{
	Grid* pGrid = pManager->GetGrid();// we get a pointer to the Grid from the ApplicationManager

	//reset the ownership of the station cards
	CardEleven::ResetOwnership();
	CardTwelve::ResetOwnership();

	//restart the game: players go back to cell 1 with 100 coins
	//and the turn goes back to player 0 
	pGrid->ResetGame();// function i added in grid class to reset the game
	                    // so each class has its own functionality

    //redraw all the cells
	pGrid->RedrawAll();// a function i added 
}
void NewGameAction::ReadActionParameters()
{//nothing happens 
}

NewGameAction::~NewGameAction()
{
}
