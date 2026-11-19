// Candidate for 0x007CF3D0 CutscenePlayer::UnbindObject.

namespace SmartData {
class Attribute {
public:
    unsigned int Get();
};
}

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
        unsigned int objectId = ((SmartData::Attribute*)((char*)obj + 4))->Get();
        conv->MarkParticipantForRemoval(objectId);
        return;
    }
    Conversation::ReleaseObjectFromScene(obj);
}
