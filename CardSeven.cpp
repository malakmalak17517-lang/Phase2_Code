#include "CardSeven.h"

CardSeven::CardSeven(const CellPosition& pos) :Card(pos)
{
    cardNumber = 7;
}

CardSeven::~CardSeven()
{
}

bool CardSeven::HasParameters() const
{
	return false;
}

void CardSeven::ReadCardParameters(Grid* pGrid)
{
}

void CardSeven::Apply(Grid* pGrid, Player* pPlayer)
{
    if (pGrid == nullptr || pPlayer == nullptr || pPlayer->GetCell() == nullptr)
        return;

    pGrid->PrintErrorMessage("You have reached Card 7. Click to continue ...");
    Player* NextOne = pGrid->GetNextPlayer();
    if (NextOne == nullptr || NextOne == pPlayer || NextOne->GetCell() == nullptr) // avoid crash if no next player found
    {
        pGrid->PrintErrorMessage("Card 7: No other player to swap with.");
        return;
    }
    CellPosition Temp = pPlayer->GetCell()->GetCellPosition();
    pGrid->UpdatePlayerCell(pPlayer, NextOne->GetCell()->GetCellPosition());
    pGrid->UpdatePlayerCell(NextOne, Temp);

    pGrid->PrintErrorMessage("Card 7 executed: Swap between you and player#" + to_string(NextOne->GetPlayerNum()));
}

void CardSeven::Save(ofstream& OutFile)
{
    OutFile << cardNumber << " " << position.GetCellNum() << endl;
}

void CardSeven::Load(ifstream& InFile)
{
}