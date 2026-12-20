#pragma once
#include "Card.h"

// CardTwelve: the first player landing on it can buy the whole group
// Any other player landing on a bought card 12 goes to the first cell of the group
class CardTwelve : public Card
{
    static Player* owner;   // owner of all card 12
    static int price;     // price of the group 
    static bool priceEntered;    // was the price entered before?

public:
    CardTwelve(const CellPosition& pos);
    ~CardTwelve();
	virtual void ResetPriceEntered(); // allow editing price again
	virtual void PrepareForEdit() override;
	virtual bool HasParameters() const override;
    virtual void Draw(Output* pOut) const override;
    virtual void ReadCardParameters(Grid* pGrid) override;
    virtual void Apply(Grid* pGrid, Player* pPlayer) override;
    virtual void Save(ofstream& OutFile) override;
    virtual void Load(ifstream& InFile) override;
    static void ResetOwnership();//it is static as we need to use it without creating an object of the class
    static bool savedInFile;        // was the price written in the file already?};
    static void ResetSaveFlag();    // called before saving a grid
    

};