#include "../../include/GameModeCutsceneData.h"

namespace ECMemory {
void operator_delete(void* p);
}

// From src/GameModes/0x00691F10_GameModeCutsceneData_FreeContents.cpp
// FUNCTION: 0x00691F10
void GameModeCutsceneData::FreeContents()
{
    CutscenePlayer* p = player4;
    if (p) {
        p->~CutscenePlayer();
        ECMemory::operator_delete(p);
        player4 = 0;
    }
}

// From src/GameModes/0x00692150_GameModeCutsceneData_Create.cpp
// FUNCTION: 0x00692150
void* GameModeCutsceneData::Create(void* name)
{
    CutscenePlayer* p = new CutscenePlayer(name);
    if (p->unk94 == 6) {
        p->~CutscenePlayer();
        ECMemory::operator_delete(p);
        return 0;
    }
    return new GameModeCutsceneData(p);
}
