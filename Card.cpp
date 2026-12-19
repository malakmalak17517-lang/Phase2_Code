#include "Card.h"

Card::Card(const CellPosition & pos) : GameObject(pos)
{
}

Card::~Card()
{
}
void Card::Draw(Output* pOut) const
{
    pOut->DrawCell(position, cardNumber);
}

int Card::getcardNumber() const
{
    return cardNumber;
}

