#include "CardEleven.h"
#include "Grid.h"
#include "UI_Info.h"
#include"Player.h"
CardEleven::CardEleven(const CellPosition& pos) : Card(pos), price(0), fees(0), owner(nullptr)
{
}

void CardEleven::ReadCardParameters(Grid* pGrid)
{
	for (int i = 2; i < NumVerticalCells * NumHorizontalCells; ++i)//looping over all the cells to check if there is another card 11 to copy its parameters
	{
		CellPosition pos(i);
		CardEleven* card = dynamic_cast<CardEleven*>(pGrid->HasCard(pos));
		if (card && card != this)//if there is another card 11 and it is not this card, copy its parameters
		{
			price = card->price;
			fees = card->fees;
			return;//the function ends here and the user does not need to enter the parameters again
		}
	}
	//if there is no other card 11, the user needs to enter the parameters for the first time 
	Input* pIn = pGrid->GetInput();
	Output* pOut = pGrid->GetOutput();

	pOut->PrintMessage("Enter Card 11 price:");//asking the user to enter the price of the card
	price = pIn->GetInteger(pOut);
	while (price <= 0)//if the user enters a negative price, he will be asked to enter a positive price
	{
		pOut->PrintMessage("Enter a positive price:");
		price = pIn->GetInteger(pOut);
	}
	pOut->PrintMessage("Enter Card 11 fees:");//asking the user to enter the fees of the card
	fees = pIn->GetInteger(pOut);

	while (fees <= 0)//if the user enters a negative fees, he will be asked to enter a positive fees
	{
		pOut->PrintMessage("Enter positive fees:");
		fees = pIn->GetInteger(pOut);
	}
	pOut->ClearStatusBar();//clearing the status bar after the user enters the parameters

	
}

void CardEleven::Apply(Grid* pGrid, Player* pPlayer)
{
	if (owner == nullptr) {
		Input* pIn = pGrid->GetInput();
		Output* pOut = pGrid->GetOutput();

		pOut->PrintMessage("Buy Card 11? Yes=1, No=0");
		int choice = pIn->GetInteger(pOut);
		pOut->ClearStatusBar();

		if (choice == 1) {
			if (pPlayer->GetWallet() < price)
			{
				pGrid->PrintErrorMessage("Not enough coins.");
				return;
			}

			for (int i = 2; i < NumVerticalCells * NumHorizontalCells; ++i)
			{
				CellPosition pos(i);

				CardEleven* card = dynamic_cast<CardEleven*>(pGrid->HasCard(pos));

				if (card)
				{
					card->owner = pPlayer;
					///في مشكله هنا انها هترسم دايره اللاعب مش هتلون الخليه كلها
					pOut->DrawPlayer(pos, pPlayer->GetPlayerNumber(), UI.PlayerColors[pPlayer->GetPlayerNumber()]);
				}
			}
			pPlayer->SetWallet(pPlayer->GetWallet() - price);
			pGrid->PrintErrorMessage("Card 11 purchased.");
		}
		return;
	}
	if (owner == pPlayer)
	{
		pGrid->PrintErrorMessage("You are the owner of this card.");
		return;
	}
	//another player landed on the card
	int paidfees = pPlayer->GetWallet() - fees;
	if (paidfees < 0) {

		owner->SetWallet(owner->GetWallet() + pPlayer->GetWallet());
		pPlayer->SetWallet(0);
	}

	else {
		owner->SetWallet(owner->GetWallet() + fees);
		pPlayer->SetWallet(pPlayer->GetWallet() - fees);
		pGrid->PrintErrorMessage("Card 11: Fee paid to owner.");
	}
}

void CardEleven::Save(ofstream& OutFile)
{
	////////
	OutFile << 11 << " " << position.GetCellNum() << " " << price << " " << fees << endl;
}

void CardEleven::Load(ifstream& InFile)
{
	/////////////
	InFile >> price >> fees;

}

CardEleven::~CardEleven()
{
}