#include "CardEleven.h"
#include "Grid.h"
#include "UI_Info.h"
#include "Player.h"

Player* CardEleven::owner = NULL;
int CardEleven::price = 0;
int CardEleven::fees = 0;
bool CardEleven::priceEntered = false;
bool CardEleven::savedInFile = false;

CardEleven::CardEleven(const CellPosition& pos) : Card(pos)
{
    cardNumber = 11;
}

CardEleven::~CardEleven()
{
}

void CardEleven::PrepareForEdit()
{
	ResetPriceEntered(); // allow editing price and fees again
}

bool CardEleven::HasParameters() const
{
    return true;
}

void CardEleven::Draw(Output* pOut) const
{
    if (owner == nullptr)
        pOut->DrawCell(position, cardNumber);
    else
        pOut->DrawCell(position, cardNumber, UI.PlayerColors[owner->GetPlayerNumber()]);
}

void CardEleven::ReadCardParameters(Grid* pGrid)
{
    if (priceEntered)  // price and fees were entered before
        return;

    Input* pIn = pGrid->GetInput();
    Output* pOut = pGrid->GetOutput();

    pOut->PrintMessage("New CardEleven: Enter the price of the card...");
    price = pIn->GetInteger(pOut);
    while (price <= 0)
    {
        pOut->PrintMessage("Invalid price! Enter a positive integer value...");
        price = pIn->GetInteger(pOut);
    }

    pOut->PrintMessage("Enter the fees paid by a player landing on a bought card...");
    fees = pIn->GetInteger(pOut);
    while (fees <= 0)
    {
        pOut->PrintMessage("Invalid fees! Enter a positive integer value...");
        fees = pIn->GetInteger(pOut);
    }

    priceEntered = true;
    pOut->ClearStatusBar();
}

void CardEleven::Apply(Grid* pGrid, Player* pPlayer)
{
    Output* pOut = pGrid->GetOutput();
    Input* pIn = pGrid->GetInput();

    if (owner == nullptr)                                   // nobody bought it yet
    {
        if (pPlayer->GetWallet() < price)
        {
            pGrid->PrintErrorMessage("You have reached a card but you don't have enough coins to buy it. Click to continue ...");
            return;
        }

        pOut->PrintMessage("You have reached a card. Do you want to buy it? y/n");
        string answer = pIn->GetString(pOut);

        if  (answer == "y" || answer == "Y")
        {
            pPlayer->SetWallet(pPlayer->GetWallet() - price);
            owner = pPlayer;             // the whole group is his now as he is a static member
            pGrid->RedrawAll();
        }
        pOut->ClearStatusBar();
    }
    else if (owner != pPlayer)  // bought by another player
    {
        int payment = fees;
        if (pPlayer->GetWallet() < payment)     // he pays only what he has
            payment = pPlayer->GetWallet();

        pPlayer->SetWallet(pPlayer->GetWallet() - payment);
        owner->SetWallet(owner->GetWallet() + payment);
        pGrid->PrintErrorMessage("you have reached a bought station.Click any key to continue....");
    }
    // if the owner lands on his own card nothing happens
}

void CardEleven::Save(ofstream& OutFile)
{
    OutFile << cardNumber << " " << position.GetCellNum();

    if (!savedInFile)                              // first card 11: write price and fees too
    {
        OutFile << " " << price << " " << fees;
        savedInFile = true;
    }

    OutFile << endl;
}

void CardEleven::Load(ifstream& InFile)
{
    if (!priceEntered)                             // first card 11 in the file: read price and fees
    {
        InFile >> price >> fees;
        priceEntered = true;
    }
}

void CardEleven::ResetOwnership()
{
    owner = nullptr;
}

void CardEleven::ResetPriceEntered()
{
    priceEntered = false; // allow editing price and fees again
}
void CardEleven::ResetSaveFlag()
{
    savedInFile = false;
}