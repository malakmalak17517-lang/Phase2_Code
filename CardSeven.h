#pragma once

#include "Card.h"

/*
Swaps the grid positions of the landing GridRunner with the next
GridRunner in the turn
*/
class CardSeven : public Card
{
public:
    CardSeven(const CellPosition& pos);
    virtual ~CardSeven();

	virtual bool HasParameters() const override;
    virtual void ReadCardParameters(Grid* pGrid) override;
    virtual void Apply(Grid* pGrid, Player* pPlayer) override;
    virtual void Save(ofstream& OutFile) override;
    virtual void Load(ifstream& InFile) override;
};
