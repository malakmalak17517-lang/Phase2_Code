#include "CardTwo.h"

CardTwo::CardTwo(const CellPosition& pos) : Card(pos), walletAmount(0)
{
    cardNumber = 2;
}
CardTwo::~CardTwo() {

}

bool CardTwo::HasParameters() const
{
	return true;
}

void CardTwo::ReadCardParameters(Grid* pGrid)
{
    if (pGrid == nullptr)
        return;

    Input* pIn = pGrid->GetInput();
    Output* pOut = pGrid->GetOutput();

    if (pIn == nullptr || pOut == nullptr)
        return;

    pOut->PrintMessage("New CardTwo: Enter amount of coins to be added to landing player wallet...");
    walletAmount = pIn->GetInteger(pOut);

    while (walletAmount <= 0)
    {
        pOut->PrintMessage("Invalid amount! Enter a positive integer value...");
        walletAmount = pIn->GetInteger(pOut);
    }
    pOut->ClearStatusBar();
}

void CardTwo::Apply(Grid* pGrid, Player* pPlayer)
{
    if (pGrid == nullptr || pPlayer == nullptr)
        return;

    pGrid->PrintErrorMessage("You have reached Card 2. Click to continue ...");
    int currentWallet = pPlayer->GetWallet();
    pPlayer->SetWallet(currentWallet + walletAmount);
    pGrid->PrintErrorMessage("Card 2 executed: Added " + to_string(walletAmount) + " coins to your wallet.");
}

void CardTwo::Save(ofstream& OutFile)
{
    OutFile << "2" << " " << position.GetCellNum() << " " << walletAmount << endl;

}
void CardTwo::Load(ifstream& InFile)
{
    InFile >> walletAmount;
}