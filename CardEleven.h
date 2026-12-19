#pragma once

#include "Card.h"
/*Allows ownership purchase, When a GridRunner  lands on a cell owned by another GridRunner  he must pay fees to the
cell's owner.  */

class CardEleven : public Card
{
	int price; // Amount of coins to buy the cell
	int fees; // Amount of coins to pay to the owner of the cell
	Player* owner; // Pointer to the owner of the cell
public:
	CardEleven(const CellPosition& pos); // A Constructor takes card position
	virtual void ReadCardParameters(Grid* pGrid); // Reads the parameters of CardEleven which are: price and fees
	virtual void Apply(Grid* pGrid, Player* pPlayer); // Applies the effect of CardEleven on the passed Player
	virtual void Save(ofstream& OutFile); // Saves the GameObject parameters to the file
	virtual void Load(ifstream& InFile); // Loads the GameObject parameters from the file
	~CardEleven(); // A Destructor
};