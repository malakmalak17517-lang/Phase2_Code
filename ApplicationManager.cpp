#include "ApplicationManager.h"
#include "Grid.h"

// Actions Includes
#include "AddElevatorAction.h"
#include "AddCardAction.h"

#include "RollDiceAction.h"
#include "CopyCardAction.h"
#include "EditCardAction.h"
#include "DeleteGameObjectAction.h"
#include "SaveGridAction.h"
// #include "OpenGridAction.h"
// #include "InputDiceAction.h"
// #include "NewGameAction.h"

ApplicationManager::ApplicationManager()
{
    pOut = new Output();
    pIn = pOut->CreateInput();
    pGrid = new Grid(pIn, pOut);
}

ApplicationManager::~ApplicationManager()
{
    delete pGrid;
}

Input* ApplicationManager::GetInput() const
{
    return pIn;
}

Output* ApplicationManager::GetOutput() const
{
    return pOut;
}

Grid* ApplicationManager::GetGrid() const
{
    return pGrid;
}

void ApplicationManager::UpdateInterface() const
{
    pGrid->UpdateInterface();
}

ActionType ApplicationManager::GetUserAction() const
{
    return pIn->GetUserAction();
}

void ApplicationManager::ExecuteAction(ActionType ActType)
{
    Action* pAct = NULL;

    switch (ActType)
    {
        // --- Design Mode Actions ---
    case ADD_ELEVATOR:
        pAct = new AddElevatorAction(this);
        break;

    case ADD_CARD:
        pAct = new AddCardAction(this);
        break;

    case COPY_CARD:
        pAct = new CopyCardAction(this);
        break;

    case EDIT_CARD:
        pAct = new EditCardAction(this);
        break;

    case DELETE_GAME_OBJECT:
        pAct = new DeleteGameObjectAction(this);
        break;

    case SAVE_GRID:
        pAct = new SaveGridAction(this);
        break;

    case OPEN_GRID:
        // pAct = new OpenGridAction(this);
        break;

    case TO_PLAY_MODE:
        pOut->CreatePlayModeToolBar();
        pGrid->SetClipboard(NULL);
        break;

        // --- Play Mode Actions ---
    case ROLL_DICE:
        pAct = new RollDiceAction(this);
        break;

    case INPUT_DICE_VALUE:
        // pAct = new InputDiceAction(this);
        break;

    case NEW_GAME:
        // pAct = new NewGameAction(this);
        break;

    case TO_DESIGN_MODE:
        pOut->CreateDesignModeToolBar();
        break;

        // --- No-Action / Click Areas ---
    case CANCEL:
    case EXIT:
        break;

    case EMPTY:
    case GRID_AREA:
    case STATUS:
        return;
    }

    if (pAct != NULL)
    {
        pAct->Execute();
        delete pAct;
        pAct = NULL;
    }
}