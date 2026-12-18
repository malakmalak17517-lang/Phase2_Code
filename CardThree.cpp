#include "CardThree.h"

CardThree::CardThree(const CellPosition& pos) :Card(pos)
{
	cardNumber = 3;
}

CardThree::~CardThree()
{
}

void CardThree::ReadCardParameters(Grid* pGrid)
{
}

void CardThree::Apply(Grid* pGrid, Player* pPlayer)
{
	pGrid->PrintErrorMessage("You have reached Card 3.You will lost 2 turns !");
	pPlayer->SetSkipTurns(pPlayer->GetSkipTurns()+2);
}

void CardThree::Save(ofstream& OutFile)
{
	OutFile << cardNumber << " " << position.GetCellNum() << endl;
}

void CardThree::Load(ifstream& InFile)
{
}
