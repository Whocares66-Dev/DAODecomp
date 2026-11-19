// Candidate for 0x00691EE0 GameModeCutscene::HasActor.

class CutscenePlayer {
public:
    bool IsObjectBound(unsigned int objectId);
};

class GameModeCutscene {
public:
    int HasActor(unsigned int objectId);
    int pad0[0x34];
    CutscenePlayer* player;
};

// FUNCTION: 0x00691EE0
int GameModeCutscene::HasActor(unsigned int objectId)
{
    CutscenePlayer* p = player;
    if (p != 0) {
        if (p->IsObjectBound(objectId)) {
            return 1;
        }
    }
    return 0;
}
