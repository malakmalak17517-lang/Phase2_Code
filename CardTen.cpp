#include "CardTen.h"

CardTen::CardTen(const CellPosition& pos) : Card(pos)
{
	cardNumber = 10;
}

CardTen::~CardTen()
{
}

void CardTen::ReadCardParameters(Grid* pGrid)
{
}

void CardTen::Apply(Grid* pGrid, Player* pPlayer)
{
	pGrid->PrintErrorMessage("You have reached Card 10! Click to continue...");
	int recentPlayerNum = pPlayer->GetPlayerNum();
	int sum = 0, ave = 0;
	for (int i = 0; i < 4; i++) {
		if (recentPlayerNum != pGrid->GetPlayerUsingNum(i + 1)->GetPlayerNum())
		{
			sum += pGrid->GetPlayerUsingNum(i + 1)->GetWallet();
		}
	}
	ave = sum / 3;
	if (ave > pPlayer->GetWallet()) {
		int temp = pPlayer->GetWallet();
		pPlayer->SetWallet(ave);
		ave = temp;
		for (int i = 0; i < 4; i++) {
			if (recentPlayerNum != pGrid->GetPlayerUsingNum(i + 1)->GetPlayerNum())
			{
				pGrid->GetPlayerUsingNum(i + 1)->SetWallet(ave);
			}
		}
		pGrid->PrintErrorMessage("Card 10 executed: Your wallet now has " + to_string(pPlayer->GetWallet()) + " coins, and the other players' wallets have " + to_string(ave));
	}
	else {
		for (int i = 0; i < 4; i++) {
			if (recentPlayerNum != pGrid->GetPlayerUsingNum(i + 1)->GetPlayerNum())
			{
				pGrid->GetPlayerUsingNum(i + 1)->SetWallet(ave);
			}
		}
		pGrid->PrintErrorMessage("Card 10 executed: Your wallet isn't changed, and the other players' wallets have " + to_string(ave));
	}
}
void CardTen::Save(ofstream& OutFile)
{
	OutFile << cardNumber << " " << position.GetCellNum() << endl;
}

void CardTen::Load(ifstream& InFile)
{
}
