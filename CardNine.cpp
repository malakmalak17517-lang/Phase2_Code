#include "CardNine.h"

CardNine::CardNine(const CellPosition& pos) :Card(pos)
{
	cardNumber = 9;
}

CardNine::~CardNine()
{
}

bool CardNine::HasParameters() const
{
	return false;
}

void CardNine::ReadCardParameters(Grid* pGrid)
{
}

void CardNine::Apply(Grid* pGrid, Player* pPlayer)
{
	if (pGrid == nullptr || pPlayer == nullptr)
		return;

	pGrid->PrintErrorMessage("You have reached Card 9. Click to continue...");
	int sum = 0;
	for (int i = 0; i < 4; i++) {
		if (pPlayer->GetPlayerNum() != i) {
			Player* other = pGrid->GetPlayerUsingNum(i + 1);
			if (other == nullptr)
				continue;
			int stolen = 0.1 * other->GetWallet();
			other->SetWallet(other->GetWallet() - stolen);
			sum += stolen;
		}
	}
	pPlayer->SetWallet(pPlayer->GetWallet() + sum);
	pGrid->PrintErrorMessage("Card 9 executed: You Stole " + to_string(sum) + " from all Competing GridRunners.");
}

void CardNine::Save(ofstream& OutFile)
{
	OutFile << cardNumber << " " << position.GetCellNum() << endl;
}

void CardNine::Load(ifstream& InFile)
{
}