#pragma once
#include "Card.h"

// CardEleven: the first player landing on it can buy the whole group
// Any other player landing on a bought card 11 pays fees to the owner
class CardEleven : public Card
{
    static Player* owner;        // owner of all card 11
    static int price;          // price of the card
    static int fees;    // fees paid to the owner 
    static bool priceEntered;    // were price and fees entered before?
	static bool savedInFile; //was the card saved in file before?

public:
    CardEleven(const CellPosition& pos);
    virtual ~CardEleven();
	virtual bool HasParameters() const override;
    virtual void PrepareForEdit() override;
    static void ResetPriceEntered();
    virtual void Draw(Output* pOut) const override;
    virtual void ReadCardParameters(Grid* pGrid) override;
    virtual void Apply(Grid* pGrid, Player* pPlayer) override;
    virtual void Save(ofstream& OutFile) override;
    virtual void Load(ifstream& InFile) override;
   static void ResetOwnership();//it is static as we need to use it without creating an object of the class
   static void ResetSaveFlag();
};