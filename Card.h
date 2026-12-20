#pragma once

#include "GameObject.h"
#include "Player.h"

// Base Abstract Class for all Program Cards (Card 1 to Card 13)
class Card : public GameObject
{
protected :
    int cardNumber;
public:
    Card(const CellPosition & pos);
    virtual ~Card();
    
    virtual bool HasParameters() const = 0;
    virtual void Draw(Output* pOut) const override; 
    virtual void ReadCardParameters(Grid * pGrid);
    virtual int getcardNumber() const;
    virtual void PrepareForEdit() {}

};
