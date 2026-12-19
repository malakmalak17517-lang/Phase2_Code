#pragma once


#include "GameObject.h"

// Concrete GameObject representing dynamic multi-node Elevators
class Elevator : public GameObject
{
    Cell** targetElevatorsCells; // Connected target elevator cells (1 to 4)
	int targetCellNum[4]; // Cell numbers of the connected target elevators
	int numConnected; // Number of connected target elevators
    int actualNumofConnectedElevators;
    int groupNo;

public:
    Elevator(const CellPosition& elevatorPos);
    virtual ~Elevator();

    void AddTargetElevatorCell(Cell* c);

    const Cell** getTargetElevatorsCells() const;
    int getActualNumofConnectedElevators() const;
    virtual void RemoveTargetElevatorCell(Cell* c) override;

    virtual void Draw(Output* pOut) const override;
    virtual void Apply(Grid* pGrid, Player* pPlayer) override;

    virtual void Save(ofstream & OutFile) override;
    virtual void Load(ifstream & InFile) override;
	virtual void LinkTarget(Grid* pGrid);

    void formElevatorsGroup();  //Update all other elevators in the targetElevatorsCells to have the other elevators cells 
};
