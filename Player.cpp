#include "Player.h"

#include "GameObject.h"

Player::Player(Cell * pCell, int playerNum) : stepCount(0), wallet(100), playerNum(playerNum)
{
	this->pCell = pCell;
	this->turnCount = 0;
	skipTurns = 0;
	totalCancelledTurns = 0;
	ExtraTurnImmediate = false;
	// Make all the needed initialization or validations
	
	//Done Malak 
	this->justRolledDiceNum = 0;
}

// ====== Setters and Getters ======

void Player::SetCell(Cell * cell)
{
	pCell = cell;
}

Cell* Player::GetCell() const
{
	return pCell;
}

void Player::SetWallet(int wallet)
{
	if (wallet < 0) {
		wallet = 0;
	}
	
	this->wallet = wallet;
	// Make any needed validations
	//Done Malak
}

int Player::GetWallet() const
{
	return wallet;
}

int Player::GetTurnCount() const
{
	return turnCount;
}

int Player::GetPlayerNumber() const
{  return playerNum; 
}

int Player::GetStepCount() const
{
	return stepCount;
}

void Player::SetStepCount(int n)
{
	stepCount = n;
}

int Player::GetSkipTurns() const
{
	return skipTurns;
}

void Player::SetSkipTurns(int turns)
{
	skipTurns = turns;
}

void Player::IncreamentSkipTurns()
{
	skipTurns++;
}

void Player::DecreamentSkipTurns()
{
	if (skipTurns > 0)
	{
		skipTurns--;
		turnCount++;
		if (turnCount == 4)
		{
			turnCount = 0;
		}
	}
}

bool Player::GetExtraTurnImmediate() const
{
	return ExtraTurnImmediate;
}

void Player::SetExtraTurnImmediate(bool ex)
{
	ExtraTurnImmediate = ex; 
}

int Player::GetTotalCancelledTurns() const
{
	return totalCancelledTurns;
}

void Player::SetTotalCancelledTurns(int val)
{
	totalCancelledTurns = val;
}

int Player::GetPlayerNum() const
{
	return playerNum;
}


// ====== Drawing Functions ======

void Player::Draw(Output* pOut) const
{
	color playerColor = UI.PlayerColors[playerNum];


	///Done Malak : use the appropriate output function to draw the player with "playerColor"

	pOut->DrawPlayer(pCell->GetCellPosition(), playerNum, playerColor);
	
}

void Player::ClearDrawing(Output* pOut) const
{
	color cellColor = pCell->HasCard() ? UI.CellColor_HasCard : UI.CellColor_NoCard;
	
	
	///Done Malak : use the appropriate output function to draw the player with "cellColor" (to clear it)
	
	pOut->DrawPlayer(pCell->GetCellPosition(), playerNum, cellColor);
}

// ====== Game Functions ======

void Player::Move(Grid* pGrid, int diceNumber, bool paidInputDice)
{
	//almost done, just need to add the apply function number 6 (malak)

	
	///TODO: Implement this function as mentioned in the guideline steps (numbered below) below


	// == Here are some guideline steps (numbered below) to implement this function ==


	// 1- Increment the turnCount because calling Move() means that the player has rolled the dice once
	turnCount++;

	// 2- Check the turnCount to know if the wallet recharge turn comes (recharge wallet instead of move)
	//    If yes, recharge wallet and reset the turnCount and return from the function (do NOT move)
	if (turnCount == 4)
	{
		wallet += diceNumber * 10;
		turnCount = 0;
		return;
	}
	if (wallet == 0 && !paidInputDice)
	{
		pGrid->PrintErrorMessage("You have 0 coins! You cannot move until wallet recharge turn. Click to continue...");
		return;
	}
	// 3- Set the justRolledDiceNum with the passed diceNumber
	justRolledDiceNum = diceNumber;
	stepCount += diceNumber;
	// 4- Get the player current cell position, say "pos", and add to it the diceNumber (update the position)
	//    Using the appropriate function of CellPosition class to update "pos"
	CellPosition pos = pCell->GetCellPosition();
	pos.AddCellNum(diceNumber);

	// 5- Use pGrid->UpdatePlayerCell() func to Update player's cell POINTER (pCell) with the cell in the passed position, "pos" (the updated one)
	//    the importance of this function is that it Updates the pCell pointer of the player and Draws it in the new position
	
	if (pos.GetCellNum() > 99)
	{
		pos = CellPosition::GetCellPositionFromNum(99);
	}
	pGrid->UpdatePlayerCell(this, pos);
	// 6- Apply() the game object of the reached cell (if any)
	if (pCell->GetGameObject() != NULL) {
		pCell->GetGameObject()->Apply(pGrid , this);
	}
	// 7- Check if the player reached the end cell of the whole game, and if yes, Set end game with true: pGrid->SetEndGame(true)
	CellPosition endPos = pCell->GetCellPosition();
	if (endPos.GetCellNum() ==99) {
		pGrid->SetEndGame(true);
	}
} 

void Player::AppendPlayerInfo(string & playersInfo) const
{
	playersInfo += "P" + to_string(playerNum) + "(" ;
	playersInfo += to_string(wallet) + ", ";
	playersInfo += to_string(stepCount) + ")";
}
void Player::Reset(Cell* startCell)
{
	pCell = startCell;
	stepCount = 0;
	wallet = 100;
	justRolledDiceNum = 0;
	turnCount = 0;
}