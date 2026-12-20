#pragma once

#include "Card.h"

/*
Move the landing GridRunner forward by a specified step count.
Input Data: The value of the step count
*/
class CardFive : public Card
{
    int steps; 

public:
    CardFive(const CellPosition& pos);
    virtual ~CardFive();

	virtual bool HasParameters() const override;
    virtual void ReadCardParameters(Grid* pGrid) override;
    virtual void Apply(Grid* pGrid, Player* pPlayer) override;
    virtual void Save(ofstream& OutFile) override;
    virtual void Load(ifstream& InFile) override;
};
