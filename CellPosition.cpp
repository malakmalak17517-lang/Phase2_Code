#include "CellPosition.h"
#include "UI_Info.h"

CellPosition::CellPosition()
{
	vCell = -1;
	hCell = -1;
}

CellPosition::CellPosition(int v, int h)
{
	vCell = -1;
	hCell = -1;

	SetVCell(v);
	SetHCell(h);
}

//new (copy constructor)
CellPosition::CellPosition(const CellPosition& other)
{
	vCell = -1;
	hCell = -1;

	SetVCell(other.vCell);
	SetHCell(other.hCell);
}

CellPosition::CellPosition(int cellNum)
{
	(*this) = GetCellPositionFromNum(cellNum);
}

// done H
bool CellPosition::SetVCell(int v)
{
	if (v >= 0 && v <= 8) {
		vCell = v;
		return true;
	} return false;
}

// done H
bool CellPosition::SetHCell(int h)
{
	if (h >= 0 && h <= 10) {
		hCell = h;
		return true;
	}
	return false;
}

int CellPosition::VCell() const
{
	return vCell;
}

int CellPosition::HCell() const
{
	return hCell;
}

//done h
bool CellPosition::IsValidCell() const
{
	return (vCell >= 0 && vCell <= 8) && (hCell >= 0 && hCell <= 10);
}

int CellPosition::GetCellNum() const
{
	return GetCellNumFromPosition(*this);
}

//done malak
int CellPosition::GetCellNumFromPosition(const CellPosition& cellPosition)
{
	int num = NumHorizontalCells * NumVerticalCells - (NumHorizontalCells - 1);
	num -= NumHorizontalCells * cellPosition.VCell();
	num += cellPosition.HCell();

	return num;
}

//done h
CellPosition CellPosition::GetCellPositionFromNum(int cellNum)
{
	CellPosition cellPos(-1, -1);
	if (!(cellNum >= 1 && cellNum <= 99))
	{
		return cellPos;
	}
	// to calculate vCell
	if (cellNum % 11 == 0) {
		cellPos.SetVCell(8 - (cellNum / 11 - 1));
	}
	else {
		cellPos.SetVCell(8 - (cellNum / 11));
	}
	// to calculate hCell 
	if (cellNum % 11 == 0) {
		cellPos.SetHCell(10);
	}
	else {
		cellPos.SetHCell(cellNum % 11 - 1);
	}
	return cellPos;
}

//done malak
void CellPosition::AddCellNum(int addedNum)
{
	int newCellNum = GetCellNum() + addedNum;
	*this = GetCellPositionFromNum(newCellNum);
}