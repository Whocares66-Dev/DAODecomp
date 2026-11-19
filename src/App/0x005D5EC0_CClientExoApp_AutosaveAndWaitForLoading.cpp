// Candidate for 0x005D5EC0 CClientExoApp::AutosaveAndWaitForLoading. Check: python tools/daocheck.py <this file>

namespace ECBase {
class ECString {
public:
    wchar_t buf[14];
    void Assign(const wchar_t* s);
};
}

class SaveGameMessage {
public:
    int unk0;
    int unk4;
    int unk8;
    SaveGameMessage();
    ~SaveGameMessage();
};

namespace Messages {
bool Send(void* param_1, void* param_2);
}

class GameMode {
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
    virtual bool vf2C();
};

class ModeTable {
public:
    GameMode* modes[10];
};

class GameModeController {
public:
    char pad0[0x58];
    ModeTable* table;
    void Update(float dt);
};

class SaveLoadProxy;

class CClientExoApp {
public:
    char pad0[0x114];
    GameModeController* gameModeController;
    char pad1[0x150 - 0x118];
    SaveLoadProxy* saveLoadProxy;

    void AutosaveAndWaitForLoading();
};

extern CClientExoApp* g_clientExoApp;

// FUNCTION: 0x005D5EC0
void CClientExoApp::AutosaveAndWaitForLoading()
{
    static float s_updateSeconds = 999.0f;
    SaveGameMessage msg;
    ECBase::ECString str;
    msg.unk4 = -1;
    msg.unk8 = 1;
    str.Assign(L"");
    SaveLoadProxy* proxy = g_clientExoApp->saveLoadProxy;
    Messages::Send(&msg, proxy);
    GameModeController* gmc = g_clientExoApp->gameModeController;
    GameMode* mode = gmc->table->modes[9];
    gmc->Update(s_updateSeconds);
    while (!mode->vf2C()) {
        GameModeController* c = g_clientExoApp->gameModeController;
        c->Update(s_updateSeconds);
    }
}
