#pragma once

#include "Card.h"

/*
Add bonus Coins into the landing GridRunner 's wallet.
Input Data: The value to be added to passing GridRunner s’ wallets.
*/
class CardTwo : public Card
{
    int walletAmount; // Amount of coins to increase

public:
    CardTwo(const CellPosition& pos);
    virtual ~CardTwo();

    virtual void ReadCardParameters(Grid* pGrid) override;
    virtual void Apply(Grid* pGrid, Player* pPlayer) override;
    virtual void Save(ofstream& OutFile) override;
    virtual void Load(ifstream& InFile) override;
};
