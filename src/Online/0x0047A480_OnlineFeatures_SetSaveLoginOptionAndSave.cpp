class ClientOptionsSub {
public:
    virtual void vfunc00();
    virtual void vfunc04();
    virtual void vfunc08();
    virtual void vfunc0C();
    virtual void vfunc10();
    virtual void vfunc14();
    virtual void vfunc18();
    virtual void vfunc1C();
    virtual void vfunc20();
    virtual void vfunc24();
    virtual void vfunc28();
    virtual void vfunc2C();
    virtual void vfunc30();
    virtual void vfunc34();
    virtual void vfunc38();
    virtual void vfunc3C();
    virtual void vfunc40();
    virtual void vfunc44();
    virtual void vfunc48();
    virtual void vfunc4C();
    virtual void vfunc50();
    virtual void SetSaveLogin(int value);
};

class CClientOptions {
public:
    char pad0[0x240];
    ClientOptionsSub sub;
};

extern CClientOptions* g_ClientOptions;

class OnlineFeatures;

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

class OnlineFeatures {
public:
    void SaveLogin();
    void SetSaveLoginOptionAndSave();
};

// FUNCTION: 0x0047A480
void OnlineFeatures::SetSaveLoginOptionAndSave()
{
    if (g_ClientOptions != 0) {
        g_ClientOptions->sub.SetSaveLogin(1);
        if (EclipseGame::Get() != 0) {
            EclipseGame* game = EclipseGame::Get();
            OnlineFeatures* of = game->GetOnlineFeatures();
            of->SaveLogin();
        }
    }
}
