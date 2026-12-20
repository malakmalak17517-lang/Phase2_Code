#include "CardFour.h"

CardFour::CardFour(const CellPosition& pos) :Card(pos)
{
	cardNumber = 4;
}

CardFour::~CardFour()
{
}

bool CardFour::HasParameters() const
{
	return false;
}

void CardFour::ReadCardParameters(Grid* pGrid)
{
}

void CardFour::Apply(Grid* pGrid, Player* pPlayer)
{
	if (pGrid == nullptr || pPlayer == nullptr)
		return;

	pGrid->PrintErrorMessage("You have reached Card 4.You will take an immediate additional execution turn!");
	pPlayer->SetExtraTurnImmediate(true);
}

void CardFour::Save(ofstream& OutFile)
{
	OutFile << cardNumber << " " << position.GetCellNum() << endl;
}

void CardFour::Load(ifstream& InFile)
{
}