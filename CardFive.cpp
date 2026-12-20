#include "CardFive.h"

CardFive::CardFive(const CellPosition& pos) :Card(pos), steps(0)
{
    cardNumber = 5;
}

CardFive::~CardFive()
{
}

bool CardFive::HasParameters() const
{
	return true;
}

void CardFive::ReadCardParameters(Grid* pGrid)
{
    if (pGrid == nullptr)
        return;

    Input* pIn = pGrid->GetInput();
    Output* pOut = pGrid->GetOutput();

    if (pIn == nullptr || pOut == nullptr)
        return;

    pOut->PrintMessage("New CardFive: Enter no. of steps to move Forward...");
    steps = pIn->GetInteger(pOut);

    while (steps <= 0)
    {
        pOut->PrintMessage("Invalid steps! Enter a positive integer value...");
        steps = pIn->GetInteger(pOut);
    }
    pOut->ClearStatusBar();
}

void CardFive::Apply(Grid* pGrid, Player* pPlayer)
{
    if (pGrid == nullptr || pPlayer == nullptr || pPlayer->GetCell() == nullptr)
        return;

    pGrid->PrintErrorMessage("You have reached Card 5. Click to continue ...");
    CellPosition newPos = pPlayer->GetCell()->GetCellPosition();
    newPos.AddCellNum(steps);
    if (newPos.GetCellNum() > 99) {
        newPos = CellPosition::GetCellPositionFromNum(99);
    }
    pGrid->UpdatePlayerCell(pPlayer, newPos);
    pPlayer->SetStepCount(pPlayer->GetStepCount() + steps);
    pGrid->PrintErrorMessage("Card 5 executed: moved " + to_string(steps) + " steps forward...");
    // case (elevator)
    if (pPlayer->GetCell() != nullptr && pPlayer->GetCell()->GetGameObject() != NULL)
    {
        pPlayer->GetCell()->GetGameObject()->Apply(pGrid, pPlayer);
    }
}

void CardFive::Save(ofstream& OutFile)
{
    OutFile << cardNumber << " " << position.GetCellNum() << " " << steps << endl;
}

void CardFive::Load(ifstream& InFile)
{
    InFile >> steps;
}