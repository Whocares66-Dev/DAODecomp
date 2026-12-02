#include "GameModePregameData.h"
#include "PopupData.h"

// From src/GameModes/0x0064D180_GameModePregameData_FreeContents.cpp
// FUNCTION: 0x0064D180
void GameModePregameData::FreeContents()
{
    PopupData *p = popup;
    if (p != 0)
    {
        p->~PopupData();
        ::operator delete(p);
        popup = 0;
    }
}

GameModePregameData *CreateGameModePregameDataForVtable()
{
    return new GameModePregameData;
}

// Stub virtuals the exe shares with identical code (folded by the linker); this unit owns the vftable.
int GameModeData::vf10()
{
    return 0;
}

int GameModeData::vf14()
{
    return 0;
}

int GameModePregameData::vf18()
{
    return (int)this;
}
