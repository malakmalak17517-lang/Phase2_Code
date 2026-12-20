#pragma once

#include "Card.h"

/*
Forces the landing GridRunner to lose their next 2 execution turns.
Note: This canceled execution turns counts normally towards the “wallet
recharging” turn.
*/
class CardThree : public Card
{

public:
    CardThree(const CellPosition& pos);
    virtual ~CardThree();

	virtual bool HasParameters() const override;
    virtual void ReadCardParameters(Grid* pGrid) override;
    virtual void Apply(Grid* pGrid, Player* pPlayer) override;
    virtual void Save(ofstream& OutFile) override;
    virtual void Load(ifstream& InFile) override;
};
