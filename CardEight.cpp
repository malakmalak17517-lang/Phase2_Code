#include "CardEight.h"

CardEight::CardEight(const CellPosition& pos) : Card(pos)
{
	cardNumber = 8;
}

CardEight::~CardEight()
{
}

bool CardEight::HasParameters() const
{
	return false;
}

void CardEight::ReadCardParameters(Grid* pGrid)
{
}

void CardEight::Apply(Grid* pGrid, Player* pPlayer)
{
	if (pGrid == nullptr || pPlayer == nullptr)
		return;

	Output* pOut = pGrid->GetOutput();
	Input* pIn = pGrid->GetInput();

	if (pOut == nullptr || pIn == nullptr)
		return;

	pOut->PrintMessage("You have reached Card 8. Enter no. of another Player to be frozen (1 to 4 except you)...");
	int num = pIn->GetInteger(pOut);

	while (num < 1 || num > 4 || num == pPlayer->GetPlayerNum() + 1)
	{
		if (num == pPlayer->GetPlayerNum() + 1)
			pOut->PrintMessage("Error: You cannot freeze yourself! Enter another player (1 to 4)...");
		else
			pOut->PrintMessage("Error: Invalid player number! Enter a number from 1 to 4...");

		num = pIn->GetInteger(pOut);
	}

	Player* other = pGrid->GetPlayerUsingNum(num);
	if (other == nullptr)
		return;

	other->SetSkipTurns(other->GetSkipTurns() + 2);

	pOut->ClearStatusBar();
	pGrid->PrintErrorMessage("Card 8 executed: Player #" + to_string(num) + " is frozen for 2 turns!");
}

void CardEight::Save(ofstream& OutFile)
{
	OutFile << cardNumber << " " << position.GetCellNum() << endl;
}

void CardEight::Load(ifstream& InFile)
{
}