class CutscenePlayer {
public:
    CutscenePlayer(void* resourceName);
    ~CutscenePlayer();
    char pad0[0x94];
    int unk94;
    char pad1[0x250 - 0x98];
};

namespace ECMemory {
    void operator_delete(void* p);
}

class GameModeData {
public:
    virtual void FreeContents();
    virtual ~GameModeData();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
};

class GameModeCutsceneData : public GameModeData {
public:
    CutscenePlayer* player4;
    GameModeCutsceneData(CutscenePlayer* p) : player4(p) {}
    virtual void FreeContents();
    virtual void vf08();
    static void* Create(void* name);
};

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
