// Candidate for 0x0068FE40 GameModeDialog::Enter. Check: python tools/daocheck.py <this file>

class Conversation {
public:
    bool PlayStartLine();
};

class CutscenePlayer {
public:
    ~CutscenePlayer();
};

class CCParty {
public:
    void RemoveMembersAreaEntries();
};

class Stub {
public:
    bool GetByte_0xC();
};

class CClientExoApp {
public:
    char pad0[0xd8];
    Stub pausedFlag;
    CCParty* GetParty();
    void SetPaused(int paused, bool flag);
};

class CameraRig {
public:
    void SetCollisionMode(int mode, bool clearPullIn);
};

namespace ECMemory {
    void operator_delete(void* p);
}

namespace GameModes {
    void ClearType2EffectVisualsInArea();
}

class GameMode {
public:
    void Enter();
    char pad0[0x58];
    CameraRig* cameraRig;
};

class GameModeDialog {
public:
    GameMode GameMode_data;
    char pad0[0x1c8 - sizeof(GameMode)];
    Conversation* conversation;
    Conversation* pendingConversation;
    int pad1[(0x208 - 0x1d0) / 4];
    CutscenePlayer* lineCutscene;
    char pad2[0x235 - 0x20c];
    bool wasPaused;
    char pad3[0x2bc - 0x236];
    bool finished;
    char pad4[0x2c0 - 0x2bd];
    int npcLine;
    char pad5[0x2c9 - 0x2c4];
    bool skipped;

    void ResetConversationState();
    void Enter();
};

extern void* g_graphics;
extern CClientExoApp* g_clientExoApp;

// FUNCTION: 0x0068FE40
void GameModeDialog::Enter()
{
    typedef void (__thiscall *GfxFn)(void*);
    void** vt = *(void***)g_graphics;
    ((GfxFn)vt[0xfc / 4])(g_graphics);

    npcLine = 0;
    conversation = pendingConversation;
    pendingConversation = 0;
    skipped = false;
    GameMode_data.Enter();

    bool ok = conversation->PlayStartLine();
    if (!ok) {
        ResetConversationState();
        CutscenePlayer* p = lineCutscene;
        if (p != 0) {
            p->~CutscenePlayer();
            ECMemory::operator_delete(p);
            lineCutscene = 0;
        }
        finished = true;
    }

    CCParty* party = g_clientExoApp->GetParty();
    if (party != 0) {
        party->RemoveMembersAreaEntries();
    }
    GameModes::ClearType2EffectVisualsInArea();
    GameMode_data.cameraRig->SetCollisionMode(0, true);
    wasPaused = g_clientExoApp->pausedFlag.GetByte_0xC();
    g_clientExoApp->SetPaused(0, false);
}
