#include "SmartData/Attribute.h"
// Candidate for 0x007CF3D0 CutscenePlayer::UnbindObject.



class Conversation {
public:
    void MarkParticipantForRemoval(unsigned int objectId);
    static void ReleaseObjectFromScene(void* obj);
};

class CutscenePlayer {
public:
    char pad0[0x23c];
    Conversation* conversation;

    void UnbindObject(void* obj);
};

// FUNCTION: 0x007CF3D0
void CutscenePlayer::UnbindObject(void* obj)
{
    Conversation* conv = conversation;
    if (conv != 0) {
        unsigned int objectId = ((SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)((char*)obj + 4))->Get();
        conv->MarkParticipantForRemoval(objectId);
        return;
    }
    Conversation::ReleaseObjectFromScene(obj);
}
