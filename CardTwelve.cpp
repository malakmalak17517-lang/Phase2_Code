#include "CardTwelve.h"
#include "UI_Info.h"
#include "Player.h"

Player* CardTwelve::owner = nullptr;
int CardTwelve::price = 0;
bool CardTwelve::priceEntered = false;
bool CardTwelve::savedInFile = false;

CardTwelve::CardTwelve(const CellPosition& pos) :Card(pos)  //constructor of CardTwelve class
{
	cardNumber = 12;
}
CardTwelve::~CardTwelve()
{
}

void CardTwelve::PrepareForEdit()
{
	ResetPriceEntered(); // allow editing price again
}

void CardTwelve::Draw(Output* pOut) const
{
	if (owner == nullptr)
		pOut->DrawCell(position, cardNumber);
	else
		pOut->DrawCell(position, cardNumber, UI.PlayerColors[owner->GetPlayerNumber()]);

}

bool CardTwelve::HasParameters() const
{
	return true;
}

void CardTwelve::ReadCardParameters(Grid* pGrid) {
	if (priceEntered || pGrid == nullptr)
		return;

	Input* pIn = pGrid->GetInput();
	Output* pOut = pGrid->GetOutput();
	pOut->PrintMessage("Enter the price of the card...");
	price = pIn->GetInteger(pOut);
	while (price < 0) {
		pOut->PrintMessage("Invalid price! Enter a positive integer value...");
		price = pIn->GetInteger(pOut);

	}
	priceEntered = true;
	pOut->ClearStatusBar();

}
void CardTwelve::ResetPriceEntered()
{
	priceEntered = false;
}

void CardTwelve::Apply(Grid* pGrid, Player* pPlayer) {

	Output* pOut = pGrid->GetOutput();
	Input* pIn = pGrid->GetInput();

	if (owner == nullptr) {
		if (pPlayer->GetWallet() < price) {
			pGrid->PrintErrorMessage("You have reached a station but you don't have enough coins to buy it. Click to continue ...");
			return;
		}
		pOut->PrintMessage("you have reached a station. Do you want to buy it? y/n");
		string answer = pIn->GetString(pOut);
		if (answer == "y" || answer == "Y")
		{
			pPlayer->SetWallet(pPlayer->GetWallet() - price);
			owner = pPlayer; // the whole group is his now as he is a static member
			pGrid->RedrawAll();
		}
		pOut->ClearStatusBar();
		return;
	}
	if (owner == pPlayer) {
		return;
	}
	pGrid->PrintErrorMessage("you have reached a bought station. Click any key to continue...");
	Card* fcard = pGrid->GetFirstCardWithNumber(cardNumber);
	if (fcard != nullptr) {
		pGrid->UpdatePlayerCell(pPlayer, fcard->GetPosition());
	}
}
void CardTwelve::Save(ofstream& OutFile)
{
	OutFile << cardNumber << " " << position.GetCellNum();

	if (!savedInFile)                  // first card 12: write the price too
	{
		OutFile << " " << price;
		savedInFile = true;
	}

	OutFile << endl;
}
void CardTwelve::Load(ifstream& InFile)
{
	if (!priceEntered)                 // first card 12 in the file: read the price
	{
		InFile >> price;
		priceEntered = true;
	}
}
void CardTwelve::ResetOwnership()
{
	owner = nullptr;
}
void CardTwelve::ResetSaveFlag()
{
	savedInFile = false;
}


