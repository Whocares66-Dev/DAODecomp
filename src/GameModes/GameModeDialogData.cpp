#include "GameModeDialogData.h"

// From src/GameModes/0x0068CC00_GameModeDialogData_FreeContents.cpp
// FUNCTION: 0x0068CC00
void GameModeDialogData::FreeContents()
{
    Conversation *c = this->conversation;
    if (c != 0)
    {
        c->~Conversation();
        ::operator delete(c);
        this->conversation = 0;
    }
}

// Stub virtuals the exe shares with identical code (folded by the linker); this unit owns the vftable.
int GameModeData::vf0C()
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnThis (0x0079AF30)
int GameModeDialogData::vf0C()
{
    return reinterpret_cast<int>(this);
}
