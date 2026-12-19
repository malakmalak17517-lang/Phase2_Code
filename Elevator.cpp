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
} 

Elevator::~Elevator()
{
    if (targetElevatorsCells != NULL)
    {
        delete[] targetElevatorsCells;
        targetElevatorsCells = NULL;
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
    pOut->DrawElevator(gameObjectCell->GetCellPosition());
}

//TODO for Each elevator in the target elevators add the other Connected Elevators to the target elevator cells
void Elevator::formElevatorsGroup()
{
    int j = 0;
    
        
    

}

void Elevator::Apply(Grid* pGrid, Player* pPlayer)
{
    ///TODO: Implement this function as mentioned in the guideline steps (numbered below) below
    // Check Elevator Rules in phase 1 Document 
    // 
    // == Here are some guideline steps (numbered below) to implement this function ==

    // 1- Print a message "You have reached a Elevator. Click to continue ..." and wait mouse click

    // 2- Apply the Elevator's effect by moving the player to the exit elevator Cell Position
    //  --> Randomly pick one connected exit elevator
    //  --> Apply Downward Bypass Fee Rule (20 coins) if the player has coins >= 20, if he refuses
    //      to apply the rule or he does not have enough coins, move him to the downward exit elevator.
    //  --> Apply the actual Mmvement to the chosen exit elevator cell grid.
    //
    // Review the "pGrid" functions and decide which function can be used for that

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
}
int Elevator::getActualNumofConnectedElevators() const
{
    return actualNumofConnectedElevators;
}

const Cell** Elevator::getTargetElevatorsCells() const
{
    return (const Cell**)targetElevatorsCells;
}

//TODO: Complete all other class functions
