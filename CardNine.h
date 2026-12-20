#pragma once

#include "Card.h"

/*
Steals a 10% percentage of Coins from all competing GridRunner s on
the grid.
*/
class CardNine : public Card
{
public:
    CardNine(const CellPosition& pos);
    virtual ~CardNine();

	virtual bool HasParameters() const override;
    virtual void ReadCardParameters(Grid* pGrid) override;
    virtual void Apply(Grid* pGrid, Player* pPlayer) override;
    virtual void Save(ofstream& OutFile) override;
    virtual void Load(ifstream& InFile) override;
};
