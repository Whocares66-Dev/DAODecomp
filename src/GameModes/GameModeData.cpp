#include "../../include/GameModeData.h"

// Emit the shared virtual destructor and vftable for verification.
// FUNCTION: 0x005D4AB0 GameModeData::~GameModeData
GameModeData* CreateGameModeDataForVtable() { return new GameModeData; }
