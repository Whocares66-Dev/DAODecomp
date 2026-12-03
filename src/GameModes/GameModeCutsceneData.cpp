#include "GameModeCutsceneData.h"

namespace ECMemory
{
}

// From src/GameModes/0x00691F10_GameModeCutsceneData_FreeContents.cpp
// FUNCTION: 0x00691F10
void GameModeCutsceneData::FreeContents()
{
    CutscenePlayer *p = player4;
    if (p)
    {
        p->~CutscenePlayer();
        ::operator delete(p);
        player4 = 0;
    }
}

// From src/GameModes/0x00692150_GameModeCutsceneData_Create.cpp
// FUNCTION: 0x00692150
void *GameModeCutsceneData::Create(const ECBase::ECString *name)
{
    CutscenePlayer *p = new CutscenePlayer(*name);
    if (p->state == 6)
    {
        p->~CutscenePlayer();
        ::operator delete(p);
        return 0;
    }
    return new GameModeCutsceneData(p);
}

// Stub virtuals the exe shares with identical code (folded by the linker); this unit owns the vftable.
int GameModeData::vf08()
{
    return 0;
}

// the exe folds this trivial body with Stub::ReturnThis (0x0079AF30)
int GameModeCutsceneData::vf08()
{
    return reinterpret_cast<int>(this);
}
