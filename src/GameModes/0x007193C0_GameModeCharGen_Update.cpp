// Candidate for 0x007193C0 GameModeCharGen::Update.

class AIMaster {
public:
    void Update(unsigned char param_1);
};

namespace GUI {
class GUICharGen {
public:
    void UpdatePaperdoll(float dt);
    char pad0[0xbc];
    bool shown;
};
}

class GUISystem {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual GUI::GUICharGen* GetGUICharGen(int id);
};

class CCParty {
public:
    void UpdateMemberGuiStats();
};

class CClientExoApp {
public:
    char pad0[0x158];
    GUISystem* guiSystem;
    char pad1[0x1ac - 0x15c];
    AIMaster* aiMaster;
    CCParty* GetParty();
};

extern CClientExoApp* g_clientExoApp;

class GameMode {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~GameMode();
    virtual bool AcceptData(void* data);
    virtual void Enter();
    virtual void Leave(int arg);
    virtual void Update(float dt);
    virtual void vf24();
    virtual void vf28();
    virtual unsigned char IsFinished();
    virtual unsigned char IsInterruptible();
    virtual void GetLoadKind();
    virtual bool SetLoadKind(unsigned short kind);
    virtual void OnPausedChanged(bool paused);
    virtual bool ShouldShowSelectionRings();
    virtual bool ShouldUpdateLod();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void UpdateCamera(float dt);
    virtual void GetCameraPose(void* outPosition, void* outOrientation);
    virtual void RetargetCamera();
    virtual void* IsInTargetingMode();
    virtual void SetLodBandEdges();
    virtual void vf6C();
    virtual void UpdateCursorShape(float dt);
    virtual void UpdateInputContext();
    void ProcessGUIRequest();
};

class GameModeCharGen : public GameMode {
public:
    virtual void Update(float dt);
};

// FUNCTION: 0x007193C0
void GameModeCharGen::Update(float dt)
{
    AIMaster* ai = g_clientExoApp->aiMaster;
    ai->Update(0);
    UpdateInputContext();
    GUISystem* gs = g_clientExoApp->guiSystem;
    if (gs != 0) {
        GUI::GUICharGen* cg = gs->GetGUICharGen(1);
        if (cg != 0 && cg->shown) {
            cg->UpdatePaperdoll(dt);
        }
    }
    CCParty* party = g_clientExoApp->GetParty();
    if (party != 0) {
        party = g_clientExoApp->GetParty();
        party->UpdateMemberGuiStats();
    }
    ProcessGUIRequest();
    GameMode::Update(dt);
}
