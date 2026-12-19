#ifndef DEFS_H
#define DEFS_H

#include "CMUgraphicsLib\CMUgraphics.h"

// Global constants and action definitions for GridRunners Phase 1
//DONE //1 //M.M
enum ActionType // Supported user actions
{
	// [1] Actions of Design Mode
	ADD_ELEVATOR,	// Add Elevator Action (replaces Ladder) // done
	ADD_CARD,		// Add Program Card Action (Cards 1 - 13) // added
	COPY_CARD,		// Copy Program Card Action // done
	//CUT_CARD,		// Cut Program Card Action // done
	//PASTE_CARD,		// Paste Program Card Action //Done
	EDIT_CARD,		// Edit Program Card Action // done
	DELETE_GAME_OBJECT,	// Delete Game Object Action // done
	SAVE_GRID,		// Save Grid Action // done
	OPEN_GRID,		// Open Grid Action // done
	CANCEL,			// Cancel the current action // done
	EXIT,			// Exit Application // added
	TO_PLAY_MODE,	// Switch to Mainframe Play Mode // added

	// [2] Actions of Play Mode
	ROLL_DICE,		// Roll Execution Dice // added
	INPUT_DICE_VALUE,		// Input Execution Dice Value //done
	NEW_GAME,		// Start New Game //done
	TO_DESIGN_MODE,	// Switch back to Design Mode // added

	// [3] Navigation / Click Areas
	EMPTY,			// Toolbar empty space
	GRID_AREA,		// Mainframe Grid Click Area
	STATUS 			// Status Bar Click Area
};

enum ObjectType
{
	ELEVATOR,
	CARD
};
#endif
