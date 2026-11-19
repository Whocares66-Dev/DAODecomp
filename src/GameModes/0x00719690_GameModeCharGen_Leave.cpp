namespace std {
struct wstring {
    int pad[7];
    wstring(const wchar_t* s);
    ~wstring();
};
}

class InputModes {
public:
    static InputModes* Get();
    void Deactivate(int* slot, void* name);
};

namespace GUI {
class GUIPaperdoll {
public:
    static void Shutdown();
};
}

class Stub {
public:
    unsigned char GetByte_0xC();
};

class GuiSystem {
public:
    virtual void vs0();
    virtual void vs1();
    virtual void vs2();
    virtual void vs3();
    virtual void vs4();
    virtual void vs5();
    virtual void vs6();
    virtual void vs7();
    virtual void vs8();
    virtual void vs9();
    virtual void vsA();
    virtual void vsB();
    virtual void vsC();
    virtual void vsD();
    virtual void SetSomething(int v);
};

class CClientExoApp {
public:
    char pad0[0xd8];
    Stub pausedFlag;
    char pad1[0x158 - 0xd9];
    GuiSystem* guiSystem;
    void SetPaused(int a, bool b);
};

extern CClientExoApp* g_clientExoApp;

class GameMode {
public:
    virtual void Leave(int arg);
    char pad0[0x84 - 4];
};

class GameModeCharGen : public GameMode {
public:
    virtual void Leave(int arg);

    bool levelUp;
    bool wasPaused;
    bool finished;
};

// FUNCTION: 0x00719690
void GameModeCharGen::Leave(int arg)
{
    {
        std::wstring name(L"GameModeCharGen");
        int slot = 0;
        InputModes::Get()->Deactivate(&slot, &name);
    }
    g_clientExoApp->guiSystem->SetSomething(1);
    GameMode::Leave(arg);
    CClientExoApp* app = g_clientExoApp;
    if (app->pausedFlag.GetByte_0xC() != 0 && !wasPaused)
    {
        app->SetPaused(0, false);
    }
    GUI::GUIPaperdoll::Shutdown();
}
