#include "Output.h"
#include "Input.h"

Output::Output()
{
	UI.InterfaceMode = MODE_DESIGN;

	UI.StatusBarHeight = 60;
	UI.ToolBarHeight = 55;
	UI.MenuItemWidth = 55;

	UI.width = 1045;
	UI.height = 610;
	UI.wx = 20;
	UI.wy = 20;

	UI.CellWidth = UI.width / NumHorizontalCells;
	UI.CellHeight = (UI.height - UI.ToolBarHeight - UI.StatusBarHeight) / NumVerticalCells;

	// Dark Cyberpunk Theme Palette
	UI.MsgColor = GOLD;
	UI.PlayerInfoColor = LIGHTBLUE;

	UI.ToolBarColor = BLACK;
	UI.StatusBarColor = DARKGRAY; 

	UI.GridLineColor = DARKCYAN;

	UI.CellColor_NoCard = BLACK;
	UI.CellNumFont = 12;
	UI.CellNumColor = LIGHTCYAN;

	UI.CellColor_HasCard = DARKBLUE;
	UI.CardNumFont = 24;
	UI.CardNumColor = YELLOW;

	

	UI.ElevatorXOffset = UI.CellWidth - 10;
	UI.ElevatorYOffset = UI.CellHeight-5;

	// 4 Netrunner Avatar Colors
	UI.PlayerColors[0] = GREEN;
	UI.PlayerColors[1] = RED;
	UI.PlayerColors[2] = YELLOW;
	UI.PlayerColors[3] = MAGENTA;

	pWind = CreateWind(UI.width, UI.height, UI.wx, UI.wy); 
	pWind->ChangeTitle("GridRunner Mainframe");

	CreateDesignModeToolBar();
	ClearGridArea();
	ClearStatusBar();
}

window* Output::CreateWind(int w, int h, int x, int y) const
{ 
	return new window(w+16, h+38, x, y);
}

Input* Output::CreateInput() const
{
	return new Input(pWind);
}

//done malak 
int Output::GetCellStartX(const CellPosition& cellPos) const
{
	int x = 0;
	x += cellPos.HCell() * UI.CellWidth;
	return x;
}


//Done malak
int Output::GetCellStartY(const CellPosition& cellPos) const
{
	int y = 0;
	y += UI.ToolBarHeight + cellPos.VCell() * UI.CellHeight;
	return y;
}

//Done malak
void Output::DrawCardNumber(const CellPosition& cellPos, int cardNum) const
{
	int x = GetCellStartX(cellPos) + 15;
	int y = GetCellStartY(cellPos) + 5;
	pWind->SetPen(UI.CardNumColor, 3);
	pWind->SetFont(UI.CardNumFont, BOLD, BY_NAME, "Consolas");
	pWind->DrawInteger(x, y, cardNum);
}

void Output::ClearToolBar() const
{
	pWind->SetPen(UI.ToolBarColor, 1);
	pWind->SetBrush(UI.ToolBarColor);
	pWind->DrawRectangle(0, 0, UI.width, UI.ToolBarHeight);
}

void Output::ClearStatusBar() const
{
	pWind->SetPen(UI.StatusBarColor, 1);
	pWind->SetBrush(UI.StatusBarColor);
	pWind->DrawRectangle(0, UI.height - UI.StatusBarHeight, UI.width, UI.height);
}

void Output::ClearGridArea() const
{
	for (int i = 0; i < NumVerticalCells; i++)
	{
		for (int j = 0; j < NumHorizontalCells; j++) 
		{
			CellPosition cellPos(i, j);
			DrawCell(cellPos);
		}
	}
}

//Done //4 //M.M
void Output::CreateDesignModeToolBar() const
{
	UI.InterfaceMode = MODE_DESIGN;
	ClearToolBar();

	string MenuItemImages[DESIGN_ITM_COUNT];

	MenuItemImages[ITM_EXIT] = "images\\Menu_Exit.jpg";
	MenuItemImages[ITM_SWITCH_TO_PLAY_MODE] = "images\\Menu_SwitchToGame.jpg";
	MenuItemImages[ITM_ELEVATOR] = "images\\Menu_Elevator.jpg";
	MenuItemImages[ITM_CARD] = "images\\Menu_Card.jpg";
	MenuItemImages[ITM_COPY_CARD] = "images\\Menu_CopyCard.jpg";
	MenuItemImages[ITM_CUT_CARD] = "images\\Menu_CutCard.jpg";
	MenuItemImages[ITM_PASTE_CARD] = "images\\Menu_PasteCard.jpg";
	MenuItemImages[ITM_EDIT_CARD] = "images\\Menu_EditCard.jpg";
	MenuItemImages[ITM_DELETE_GAME_OBJECT] = "images\\Menu_DeleteGameObject.jpg";
	MenuItemImages[ITM_SAVE_GRID] = "images\\Menu_SaveGrid.jpg";
	MenuItemImages[ITM_OPEN_GRID] = "images\\Menu_OpenGrid.jpg";
	MenuItemImages[ITM_CANCEL] = "images\\Menu_Cancel.jpg";

	for (int i = 0; i < DESIGN_ITM_COUNT; i++)
		pWind->DrawImage(MenuItemImages[i], i * UI.MenuItemWidth, 0, UI.MenuItemWidth, UI.ToolBarHeight);
}

//Done //5 //M.M
void Output::CreatePlayModeToolBar() const
{
	UI.InterfaceMode = MODE_PLAY;
	ClearToolBar();

	string MenuItemImages[PLAY_ITM_COUNT];

	MenuItemImages[ITM_SWITCH_TO_DESIGN_MODE] = "images\\Menu_SwitchToGrid.jpg";
	MenuItemImages[ITM_ROLL_DICE] = "images\\Menu_Dice.jpg";
	MenuItemImages[ITM_INPUT_DICE] = "images\\Menu_InputDice.jpg";
	MenuItemImages[ITM_NEW_GAME] = "images\\Menu_NewGame.jpg";
	MenuItemImages[ITM_EXIT_PLAY] = "images\\Menu_Exit.jpg";

	for (int i = 0; i < PLAY_ITM_COUNT; i++)
		pWind->DrawImage(MenuItemImages[i], i * UI.MenuItemWidth, 0, UI.MenuItemWidth, UI.ToolBarHeight);
}

void Output::PrintMessage(string msg) const	
{
	ClearStatusBar();
	pWind->SetPen(UI.MsgColor);
	pWind->SetFont(16, BOLD, BY_NAME, "Consolas");   
	pWind->DrawString(10, UI.height - (int)(UI.StatusBarHeight / 1.4), msg);
}

//Done //6 //M.M
void Output::PrintPlayersInfo(string info)
{
	// clear old info area before drawing the new string
	pWind->SetPen(UI.ToolBarColor, 1);
	pWind->SetBrush(UI.ToolBarColor);
	pWind->DrawRectangle(UI.width / 2, 0, UI.width, UI.ToolBarHeight - 1);

	pWind->SetPen(UI.PlayerInfoColor);
	pWind->SetFont(16, BOLD, BY_NAME, "Consolas");
	pWind->DrawString((UI.width / 2 + 10), 0 + 15, info);
}

//void Output::DrawCell(const CellPosition & cellPos, int cardNum) const
//{
//	int cellNum = cellPos.GetCellNum();
//	int cellStartX = GetCellStartX(cellPos);
//	int cellStartY = GetCellStartY(cellPos);
//
//	pWind->SetPen(UI.GridLineColor, 1);
//	if (cardNum == -1)
//		pWind->SetBrush(UI.CellColor_NoCard);
//	else
//		pWind->SetBrush(UI.CellColor_HasCard);
//
//	pWind->DrawRectangle(cellStartX, cellStartY, cellStartX + UI.CellWidth, cellStartY + UI.CellHeight);
//
//	pWind->SetPen(UI.CellNumColor);
//	pWind->SetFont(UI.CellNumFont, BOLD, BY_NAME, "Consolas");
//
//	int w = 0, h = 0;
//	pWind->GetIntegerSize(w, h, cellNum);
//
//	int x = cellStartX + (UI.CellWidth - w - 3);
//	int y = cellStartY + (UI.CellHeight - h - 3);
//
//	pWind->DrawInteger(x, y, cellNum);
//
//	if (cardNum != -1)
//		DrawCardNumber(cellPos, cardNum);
//}



void Output::DrawCell(const CellPosition& cellPos, int cardNum, color cellColor) const
{
	int cellNum = cellPos.GetCellNum();
	int cellStartX = GetCellStartX(cellPos);
	int cellStartY = GetCellStartY(cellPos);

	pWind->SetPen(UI.GridLineColor, 1);
	pWind->SetBrush(cellColor);

	pWind->DrawRectangle(cellStartX, cellStartY, cellStartX + UI.CellWidth, cellStartY + UI.CellHeight);

	pWind->SetPen(UI.CellNumColor);
	pWind->SetFont(UI.CellNumFont, BOLD, BY_NAME, "Consolas");

	int w = 0, h = 0;
	pWind->GetIntegerSize(w, h, cellNum);

	int x = cellStartX + (UI.CellWidth - w - 3);
	int y = cellStartY + (UI.CellHeight - h - 3);

	pWind->DrawInteger(x, y, cellNum);

	if (cardNum != -1)
		DrawCardNumber(cellPos, cardNum);
}

void Output::DrawCell(const CellPosition& cellPos, int cardNum) const
{
	color cellColor = (cardNum == -1) ? UI.CellColor_NoCard : UI.CellColor_HasCard;
	DrawCell(cellPos, cardNum, cellColor);
}



//Done //8 //M.M
void Output::DrawPlayer(const CellPosition& cellPos, int playerNum, color playerColor) const
{
	pWind->SetPen(playerColor, 3);
	pWind->SetBrush(playerColor);
	pWind->DrawCircle(GetCellStartX(cellPos) + (UI.CellWidth / 4) + (((playerNum + 1 + 1) % 2) * (UI.CellWidth / 2)),
		GetCellStartY(cellPos) + (UI.CellHeight / 4) + (((playerNum + 1) / 3) * (UI.CellHeight / 2)), 8, FILLED);
}
//Done //9 //M.M
void Output::DrawElevator(const CellPosition& elevCell) const
{
	pWind->DrawImage("images\\Menu_Elevator.jpg", GetCellStartX(elevCell) + 5, GetCellStartY(elevCell) + 2.5,
		UI.ElevatorXOffset, UI.ElevatorYOffset);
}

Output::~Output()
{
	delete pWind;
}
