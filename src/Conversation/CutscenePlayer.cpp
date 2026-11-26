#include "CutscenePlayer.h"
#include <vector>
#include "ECBase/ECDynArray.h"
#include "EC/Cutscene/Actor.h"
#include "Conversation.h"

extern "C" void __cdecl _invalid_parameter_noinfo();

class SmartData {
public:
    class Attribute {
    public:
        unsigned int Get();
    };
};


// From src/Conversation/CutscenePlayer.cpp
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

// From src/Conversation/0x007CF390_CutscenePlayer_BindObject.cpp
// FUNCTION: 0x007CF390
void CutscenePlayer::BindObject(CCObject* object)
{
    Conversation* c = conversation;
    if (c != 0) {
        unsigned int objectId = reinterpret_cast<SmartData::Attribute*>((char*)object + 4)->Get();
        c->BindParticipant(objectId);
        return;
    }
    Conversation::BindObjectForScene(object);
}
