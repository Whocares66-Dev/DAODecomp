// Candidate for 0x007E3390 CutscenePlayer::BindObjectIdToActorByTag.

struct CutsceneActor {
    char pad0[0x1c];
    int unk1C;
};

class CutscenePlayer {
public:
    char pad0[0x1c];
    void* scene;

    CutsceneActor* FindActorByTag(const void* tag);
    bool BindObjectIdToActor(int actorId, int objectId, bool putBack);
    bool BindObjectIdToActorByTag(void* tag, int objectId, bool putBack);
};

// FUNCTION: 0x007E3390
bool CutscenePlayer::BindObjectIdToActorByTag(void* tag, int objectId, bool putBack)
{
    CutsceneActor* actor = FindActorByTag(tag);
    if (actor != 0) {
        return BindObjectIdToActor(actor->unk1C, objectId, putBack);
    }
    return false;
}
