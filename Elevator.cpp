#include "Elevator.h"
#include "Player.h"
#include <cstdlib>

Elevator::Elevator(const CellPosition& elevatorPos): GameObject(elevatorPos)
{
    targetElevatorsCells = new Cell * [4];
    for (int i = 0; i < 4; i++)
    {
        targetElevatorsCells[i] = NULL;
    }
    actualNumofConnectedElevators = 0;
    groupNo = -1;
    gameObjectCell = NULL;
    numConnected = 0;
} 

Elevator::~Elevator()
{
    // Tell every connected game object to forget cell
    for (int i = 0; i < actualNumofConnectedElevators; i++)
    {
        if (targetElevatorsCells[i] == NULL)
            continue;

        GameObject* pOther = targetElevatorsCells[i]->GetGameObject();
        if (pOther != NULL && pOther != this)
            pOther->RemoveTargetElevatorCell(gameObjectCell);
    }

    if (targetElevatorsCells != NULL)
    {
        delete[] targetElevatorsCells;
        targetElevatorsCells = NULL;
    }
}

void Elevator::RemoveTargetElevatorCell(Cell* c)
{
	if (c == NULL)
		return;
	for (int i = 0; i < actualNumofConnectedElevators; i++)
	{
		if (targetElevatorsCells[i] == c)
		{
			targetElevatorsCells[i] = NULL;
			// Shift remaining cells to fill the gap
			for (int j = i; j < actualNumofConnectedElevators - 1; j++)
			{
				targetElevatorsCells[j] = targetElevatorsCells[j + 1];
			}
			targetElevatorsCells[actualNumofConnectedElevators - 1] = NULL;
			actualNumofConnectedElevators--;
			break;
		}
	}
}

void Elevator::AddTargetElevatorCell(Cell* c)
{
    if (c == NULL || actualNumofConnectedElevators >= 4)
        return;
    //to check (already exist before)
    for (int i = 0; i < actualNumofConnectedElevators; i++)
    {
        if (targetElevatorsCells[i] == c)
            return;
    }
    targetElevatorsCells[actualNumofConnectedElevators++] = c;
}

void Elevator::Draw(Output* pOut) const
{
    if (gameObjectCell != NULL)
        pOut->DrawElevator(gameObjectCell->GetCellPosition());
    else
        pOut->DrawElevator(position);
}


void Elevator::formElevatorsGroup()
{
    for (int i = 0; i < actualNumofConnectedElevators; i++)
    {
        if (targetElevatorsCells[i] == NULL)
            continue;

        Elevator* pTarget = dynamic_cast<Elevator*>(targetElevatorsCells[i]->GetGameObject());
        if (pTarget == NULL)
            continue;

        if (this->gameObjectCell != NULL)
            pTarget->AddTargetElevatorCell(this->gameObjectCell);

        for (int j = 0; j < actualNumofConnectedElevators; j++)
        {
            if (i != j && targetElevatorsCells[j] != NULL)
            {
                pTarget->AddTargetElevatorCell(targetElevatorsCells[j]);
            }
        }
    }

}

void Elevator::Apply(Grid* pGrid, Player* pPlayer)
{
    if (pPlayer == NULL || pPlayer->GetCell() == NULL) return;
    // 1- Print a message "You have reached an Elevator. Click to continue..." and wait mouse click
    pGrid->PrintErrorMessage("You have reached an Elevator. Click to continue...");

    if (actualNumofConnectedElevators == 0)
        return;

    // 2- Randomly pick one connected exit elevator
    int randomIndex = rand() % actualNumofConnectedElevators;
    Cell* pTargetCell = targetElevatorsCells[randomIndex];
    if (pTargetCell == NULL)
        return;
    CellPosition currentPos = pPlayer->GetCell()->GetCellPosition();
    CellPosition targetPos = pTargetCell->GetCellPosition();

    // 3- Apply Downward Bypass Fee Rule (20 coins) if moving downward and wallet >= 20
    if (targetPos.GetCellNum() < currentPos.GetCellNum())
    {
        if (pPlayer->GetWallet() >= 20)
        {
            Output* pOut = pGrid->GetOutput();
            Input* pIn = pGrid->GetInput();
            pOut->PrintMessage("This elevator moves you downward. Pay 20 coins to bypass? (y/n)");
            string choice = pIn->GetString(pOut);
            pOut->ClearStatusBar();

            if (!choice.empty() && (choice[0] == 'y' || choice[0] == 'Y'))
            {
                pPlayer->SetWallet(pPlayer->GetWallet() - 20);
                pPlayer->SetTotalCancelledTurns(pPlayer->GetTotalCancelledTurns() + 1);
                if (pPlayer->GetTotalCancelledTurns() >= 4 && pPlayer->GetTotalCancelledTurns() % 4 == 0)
                {
                    pPlayer->SetWallet(pPlayer->GetWallet() + 30);
                }
                return;
            }
        }
    }

    // 4- Apply the actual movement to the chosen exit elevator cell
    pGrid->UpdatePlayerCell(pPlayer, targetPos);
}
void Elevator::Save(ofstream& OutFile)
{
    // Format: Elevator_cell Num_Connected
    int mycellnum;
    if (gameObjectCell != NULL) {
        mycellnum = gameObjectCell->GetCellPosition().GetCellNum();
    }
    else {
        mycellnum = position.GetCellNum();
    }
    OutFile << mycellnum << " " << actualNumofConnectedElevators;
    // Target_1_cell Target_2_cell ...

    for (int i = 0; i < actualNumofConnectedElevators; i++)
    {
        if (targetElevatorsCells[i] != NULL)
        {
            OutFile << " " << targetElevatorsCells[i]->GetCellPosition().GetCellNum();
        }
    }
    OutFile << "\n";
}
void Elevator::Load(ifstream& InFile)
{
	int mycellnum;
	InFile >> mycellnum >> numConnected;
    // Initialize the elevator with the loaded data
	position = CellPosition::GetCellPositionFromNum(mycellnum);
	for (int i = 0; i < numConnected; i++)
	{
		InFile >> targetCellNum[i];
	}
}

void Elevator::LinkTarget(Grid* pGrid)
{
	for (int i = 0; i < numConnected; i++)
	{
		CellPosition targetPos = CellPosition::GetCellPositionFromNum(targetCellNum[i]);
        if (targetPos.IsValidCell())
        {
            Cell* pTargetCell = pGrid->GetCell(targetPos);
            if (pTargetCell != NULL)
                AddTargetElevatorCell(pTargetCell);
        }
	}
}

int Elevator::getActualNumofConnectedElevators() const
{
    return actualNumofConnectedElevators;
}

const Cell** Elevator::getTargetElevatorsCells() const
{
    return (const Cell**)targetElevatorsCells;
}
