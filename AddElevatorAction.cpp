#include "AddElevatorAction.h"
// done
#include "Input.h"
#include "Output.h"
#include "Elevator.h"
#include "Grid.h"

AddElevatorAction::AddElevatorAction(ApplicationManager *pApp) : Action(pApp)
{
    // Initializes the pManager pointer of Action via base class constructor
    actualNumberOftargetPositions = 0;
    startPos = CellPosition(-1, -1);
}

AddElevatorAction::~AddElevatorAction()
{
}

//done H
// Complete the function, it gets a valid cell for the source or the target elevator 
void AddElevatorAction::getValidCell(CellPosition& pos,bool isTargetCellElevator)
{
    // Get pointers to Input / Output interfaces from Grid
    Grid* pGrid = pManager->GetGrid();
    Output* pOut = pGrid->GetOutput();
    Input* pIn = pGrid->GetInput();

    
    bool valid = false;
    while (!valid)
    {

        int x = -1; int y = -1;
        pIn->GetPointClicked(x,y);
        if (pIn->IsCancel(x,y))
        {
            CancelAction();
            return;
        }
        if (y < UI.ToolBarHeight || y >= UI.height - UI.StatusBarHeight || x < 0 || x >= UI.width)
        {
            pGrid->PrintErrorMessage("Error: Elevator cannot be placed out of the grid! Click on another cell Or Cancel the Action...");
            continue;
        }
        int v = (y - UI.ToolBarHeight) / UI.CellHeight;
        int h = x / UI.CellWidth; 
        CellPosition p(v, h);
        pos = p;
    
        //General Validation
        if (!pos.IsValidCell())
        {
            pGrid->PrintErrorMessage("Error: Elevator cannot be placed out of the grid! Click on another cell Or Cancel the action by pressing the Cancel Icon ...");
            continue;
        }

        //Validation of target the same start cell
        if (isTargetCellElevator && pos.GetCellNum()==startPos.GetCellNum())
        {
            // Target Validation: Cannot target itself
            pGrid->PrintErrorMessage("Error: Target cell cannot be the same as start cell! Click another cell...");
            continue;
        }
        // Validate Row Restriction Rule: Source Cell cannot be on Row 1 (Cells 1-11) or Row 9 (Cells 89-99)
        // Vertical cell index vCell is 0-indexed (Row 0 is top / Row 8 is bottom)
       if( pos.VCell()==0 || pos.VCell() == 8)
       {
           pGrid->PrintErrorMessage("Error: Elevator cannot be placed on first or last row! Click another cell...");
           continue;
       }

        // Validate Cell Restriction Rule: : Cell cannot be Start Cell (1) or End Cell (99)
       if (pos.GetCellNum() == 1 || pos.GetCellNum() == 99)
       {
           pGrid->PrintErrorMessage("Error: Cannot place elevator on Start or End cell! Click another cell...");
           continue;
       }

       //Check if it contains another GameObject
       if (pGrid->HasElevator(pos) != NULL || pGrid->HasCard(pos) != NULL)
       {
           pGrid->PrintErrorMessage("Error: Cell already contains another object! Click another cell...");
           continue;
       }
       // Check if target cell was already chosen before in targetPositions
       if (isTargetCellElevator)
       {
           bool alreadySelected = false;
           for (int i = 0; i < actualNumberOftargetPositions; i++)
           {
               if (targetPositions[i].GetCellNum() == pos.GetCellNum())
               {
                   alreadySelected = true;
                   break;
               }
           }
           if (alreadySelected)
           {
               pGrid->PrintErrorMessage("Error: Target cell already selected! Click another cell...");
               continue;
           }
       }
        valid = true;
    }
}
//done H
void AddElevatorAction::ReadActionParameters()
{    // Get pointers to Input / Output interfaces from Grid
    Grid* pGrid = pManager->GetGrid();
    Output* pOut = pGrid->GetOutput();
    Input* pIn = pGrid->GetInput();
    
    // 1. Read a correct source cell position
    pOut->PrintMessage("New Elevator: Click on its Source Cell...");
    CellPosition pos;
    getValidCell(pos,false);
    if (!pos.IsValidCell()) return;
    startPos = pos;

    // 2. Read a correct number of connected exit target elevators (1 to 4)
    pOut->PrintMessage("Enter number of connected target exit elevators (1 to 4):");
    int numTargets = 0;
    bool valid = false;
    while (!valid)
    {
        numTargets = pIn->GetInteger(pOut);
        
        if (numTargets < 1 || numTargets > 4) 
        {
            pOut->PrintMessage("Error: Number must be between 1 and 4! Enter again:");
            continue;
        }
        valid = true;
    }
  
    // 3. Read a correct target cell position for each elevator
    actualNumberOftargetPositions = 0; // let counter=0 first
    for (int i = 0; i < numTargets; ++i)
    {
        pOut->PrintMessage("Click on Target Exit Elevator #" + to_string(i + 1) + "...");
        CellPosition targetPos;
        getValidCell(targetPos, true);
        if (!targetPos.IsValidCell()) return;
        targetPositions[i] = targetPos;
        actualNumberOftargetPositions++;
    }

    // Clear status bar after reading inputs
    pOut->ClearStatusBar();
}

// Execute the action
void AddElevatorAction::Execute() 
{
    // 1. Read parameters first
    ReadActionParameters();
    // added if user clicked on cancel icon
    if (!startPos.IsValidCell() || actualNumberOftargetPositions == 0)
        return;
    // 2. Create Source Elevator object and Target Elevator objects with parameters read
    Elevator* pSourceElevator = new Elevator(startPos);
    Elevator ** pTargetElevators= new Elevator*[4];
    for (int i = 0; i < actualNumberOftargetPositions; i++)
    {
        pTargetElevators[i] = new Elevator(targetPositions[i]);
    }
    //3. Add them to cells in grid and assign them to the Source Elevator
    Grid* pGrid = pManager->GetGrid();
    pGrid->AddObjectToCell(pSourceElevator);

    for (int i = 0; i < actualNumberOftargetPositions; i++)
    {
        Cell* TargetCell = pGrid->AddObjectToCell(pTargetElevators[i]);
        if (TargetCell != NULL)
            pSourceElevator->AddTargetElevatorCell(TargetCell);
    }
    //4.Form the elevator group
    pSourceElevator->formElevatorsGroup();
  
    // free temp array of pointers
    delete[] pTargetElevators;
}
// added H 
void AddElevatorAction::CancelAction()
{
    startPos = CellPosition(-1, -1);
    actualNumberOftargetPositions = 0;
    pManager->GetGrid()->GetOutput()->ClearStatusBar();
}