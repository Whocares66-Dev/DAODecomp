// Candidate for 0x00691F10 GameModeCutsceneData::FreeContents.

class CutscenePlayer {
public:
    ~CutscenePlayer();
};

namespace ECMemory {
    void operator_delete(void* p);
}

class GameModeCutsceneData {
public:
    int unk0;
    CutscenePlayer* player4;
    void FreeContents();
};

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
