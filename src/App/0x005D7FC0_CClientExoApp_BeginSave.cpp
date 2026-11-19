class GameModeLoadingData {
public:
    char pad0[0x110];
    GameModeLoadingData(int kind, int a, int b, void* name, void* desc);
};

class CClientExoApp {
public:
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~CClientExoApp();

    char pad0[0x148];
    unsigned __int64* saveStamp;

    void NewSaveGame();
    void RaiseModulePresave();
    void SetGameMode(int mode, int force, void* data);
    bool BeginSave(int slot, int kind, void* name, unsigned int flag);
};

namespace Clock {
unsigned __int64 Microseconds();
}

// FUNCTION: 0x005D7FC0
bool CClientExoApp::BeginSave(int slot, int kind, void* name, unsigned int flag)
{
    if (saveStamp == 0) {
        NewSaveGame();
    }
    *saveStamp = Clock::Microseconds();
    RaiseModulePresave();
    void* data = new GameModeLoadingData(3, slot, kind, name, (void*)flag);
    SetGameMode(9, 1, data);
    return true;
}
