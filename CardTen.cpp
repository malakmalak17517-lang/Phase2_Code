#include "CardTen.h"

CardTen::CardTen(const CellPosition& pos) : Card(pos)
{
	cardNumber = 10;
}

CardTen::~CardTen()
{
}

bool CardTen::HasParameters() const
{
	return false;
}

void CardTen::ReadCardParameters(Grid* pGrid)
{
}

void CardTen::Apply(Grid* pGrid, Player* pPlayer)
{
	if (pGrid == nullptr || pPlayer == nullptr)
		return;

	pGrid->PrintErrorMessage("You have reached Card 10! Click to continue...");
	int recentPlayerNum = pPlayer->GetPlayerNum();
	int sum = 0, ave = 0;
	for (int i = 0; i < 4; i++) {
		Player* other = pGrid->GetPlayerUsingNum(i + 1);
		if (other != nullptr && recentPlayerNum != other->GetPlayerNum())
		{
			sum += other->GetWallet();
		}
	}
	ave = sum / 3;
	if (ave > pPlayer->GetWallet()) {
		int temp = pPlayer->GetWallet();
		pPlayer->SetWallet(ave);
		ave = temp;
		for (int i = 0; i < 4; i++) {
			Player* other = pGrid->GetPlayerUsingNum(i + 1);
			if (other != nullptr && recentPlayerNum != other->GetPlayerNum())
			{
				other->SetWallet(ave);
			}
		}
		pGrid->PrintErrorMessage("Card 10 executed: Your wallet now has " + to_string(pPlayer->GetWallet()) + " coins, and the other players' wallets have " + to_string(ave));
	}
	else {
		for (int i = 0; i < 4; i++) {
			Player* other = pGrid->GetPlayerUsingNum(i + 1);
			if (other != nullptr && recentPlayerNum != other->GetPlayerNum())
			{
				other->SetWallet(ave);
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