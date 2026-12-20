#pragma once

#include "Card.h"

/*
immediate turn 
*/
class CardFour : public Card
{
public:
    CardFour(const CellPosition& pos);
    virtual ~CardFour();

	virtual bool HasParameters() const override;
    virtual void ReadCardParameters(Grid* pGrid) override;
    virtual void Apply(Grid* pGrid, Player* pPlayer) override;
    virtual void Save(ofstream& OutFile) override;
    virtual void Load(ifstream& InFile) override;
};
#pragma once
