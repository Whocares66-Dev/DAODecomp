// Candidate for 0x00691D20 GameModeCutscene::AcceptData.

class CutscenePlayer;

class AcceptDataSource {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual int Query();
};

class GameModeCutscene {
public:
    char pad0[0xd4];
    CutscenePlayer* pendingPlayer;
    bool AcceptData(void* data);
};

// FUNCTION: 0x00691D20
bool GameModeCutscene::AcceptData(void* data)
{
    AcceptDataSource* src = static_cast<AcceptDataSource*>(data);
    int r = src->Query();
    if (r == 0) {
        src->Slot0();
        return false;
    }
    CutscenePlayer* p = *(CutscenePlayer**)(r + 4);
    pendingPlayer = p;
    if (p == 0) return false;
    return true;
}
