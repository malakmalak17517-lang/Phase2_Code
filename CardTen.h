#pragma once

#include "Card.h"

/*
Equalizes the Coins wallet balances of all other 3 GridRunners by
averaging the total of their coins.If the average is greater than the
average of the GridRunner that has the turn, then the two values
should be switched
*/
class CardTen : public Card
{
public:
    CardTen(const CellPosition& pos);
    virtual ~CardTen();

	virtual bool HasParameters() const override;
    virtual void ReadCardParameters(Grid* pGrid) override;
    virtual void Apply(Grid* pGrid, Player* pPlayer) override;
    virtual void Save(ofstream& OutFile) override;
    virtual void Load(ifstream& InFile) override;
};
