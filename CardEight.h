#pragma once

#include "Card.h"

/*
freezing another chosen GridRunner for 2 turns
*/
class CardEight : public Card
{
public:
    CardEight(const CellPosition& pos);
    virtual ~CardEight();

    virtual bool HasParameters() const override;
    virtual void ReadCardParameters(Grid* pGrid) override;
    virtual void Apply(Grid* pGrid, Player* pPlayer) override;
    virtual void Save(ofstream& OutFile) override;
    virtual void Load(ifstream& InFile) override;
};
