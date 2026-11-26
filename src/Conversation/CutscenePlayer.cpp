#include "CutscenePlayer.h"
#include <vector>
#include "ECBase/ECDynArray.h"
#include "EC/Cutscene/Actor.h"

extern "C" void __cdecl _invalid_parameter_noinfo();


// From src/Conversation/0x007CD0F0_CutscenePlayer_Skip.cpp
// FUNCTION: 0x007CD0F0
void CutscenePlayer::Skip()
{
    float c = clock;
    flags &= 0xfd;
    state = 7;
    if (c >= runTime) {
        playedThrough = true;
    }
}

// From src/Conversation/0x007D05B0_CutscenePlayer_IsObjectBound.cpp
// FUNCTION: 0x007D05B0
bool CutscenePlayer::IsObjectBound(unsigned int objectId)
{
    unsigned int count = bindRecords.size();
    for (unsigned int i = 0; i < count; ++i) {
        const BindRecord* record = (const BindRecord*)bindRecords.GetOrDefault(i);
        if (record->objectId == objectId)
            return true;
    }
    return false;
}

// From src/Conversation/0x007D80A0_CutscenePlayer_MoveCrustActorsToEnd.cpp
// FUNCTION: 0x007D80A0
void CutscenePlayer::MoveCrustActorsToEnd()
{
    unsigned int count = actors.size();
    for (unsigned int i = 0; i < count; ++i) {
        EC::Cutscene::Actor* a = actors[i];
        if (a != 0 && a->crustTarget != -1) {
            actors.push_back(actors[i]);
            actors.RemoveAt(i);
            --count;
            --i;
        }
    }
}
