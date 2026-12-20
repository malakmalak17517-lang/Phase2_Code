#include "CardSix.h"

CardSix::CardSix(const CellPosition& pos) :Card(pos), steps(0)
{
    cardNumber = 6;
}

CardSix::~CardSix()
{
}

bool CardSix::HasParameters() const
{
	return true;
}

void CardSix::ReadCardParameters(Grid* pGrid)
{
    if (pGrid == nullptr)
        return;

    Input* pIn = pGrid->GetInput();
    Output* pOut = pGrid->GetOutput();

    if (pIn == nullptr || pOut == nullptr)
        return;

    pOut->PrintMessage("New CardSix: Enter no. of steps to move Backward ...");
    steps = pIn->GetInteger(pOut);

    while (steps <= 0)
    {
        pOut->PrintMessage("Invalid steps! Enter a positive integer value...");
        steps = pIn->GetInteger(pOut);
    }
    pOut->ClearStatusBar();
}

void CardSix::Apply(Grid* pGrid, Player* pPlayer)
{
    if (pGrid == nullptr || pPlayer == nullptr || pPlayer->GetCell() == nullptr)
        return;

    pGrid->PrintErrorMessage("You have reached Card 6. Click to continue ...");
    CellPosition newPos = pPlayer->GetCell()->GetCellPosition();
    newPos.AddCellNum(-1 * steps);
    if (newPos.GetCellNum() < 1) {
        newPos = CellPosition::GetCellPositionFromNum(1);
    }
    pGrid->UpdatePlayerCell(pPlayer, newPos);
    pPlayer->SetStepCount(pPlayer->GetStepCount() + steps);
    pGrid->PrintErrorMessage("Card 6 executed: moved " + to_string(steps) + " steps backward...");
    // case (elevator)
    if (pPlayer->GetCell() != nullptr && pPlayer->GetCell()->GetGameObject() != NULL)
    {
        pPlayer->GetCell()->GetGameObject()->Apply(pGrid, pPlayer);
    }
}

void CardSix::Save(ofstream& OutFile)
{
    OutFile << cardNumber << " " << position.GetCellNum() << " " << steps << endl;
}

void CardSix::Load(ifstream& InFile)
{
    InFile >> steps;
}