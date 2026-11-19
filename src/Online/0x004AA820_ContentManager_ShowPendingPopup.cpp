class Stub {
public:
    char GetByte_0xC();
};

class SaveLoadProxy {
public:
    char pad0[0x5c];
    Stub savingEnabled;
};

class CClientExoApp {
public:
    char pad0[0x150];
    SaveLoadProxy* saveLoadProxy;
    int GetGameMode();
};

extern CClientExoApp* g_clientExoApp;

class ContentManager;

class OnlineFeatures {
public:
    char pad0[0x6d24];
    ContentManager* contentManager;
};

class EclipseGame {
public:
    static EclipseGame* Get();
    OnlineFeatures* GetOnlineFeatures();
};

class ContentManager {
public:
    char pad0[0x1ec];
    char field_0x1EC;
    char ShowInstallContentPopup();
    void ShowPendingPopup();
};

// FUNCTION: 0x004AA820
void ContentManager::ShowPendingPopup()
{
    if (field_0x1EC != 0 && g_clientExoApp != 0) {
        OnlineFeatures* f = EclipseGame::Get()->GetOnlineFeatures();
        ContentManager* cm = f->contentManager;
        int mode = g_clientExoApp->GetGameMode();
        if (cm != 0 && (mode == 0 || mode == 3)) {
            SaveLoadProxy* p = g_clientExoApp->saveLoadProxy;
            if (p == 0 || p->savingEnabled.GetByte_0xC() != 0) {
                char r = cm->ShowInstallContentPopup();
                field_0x1EC = (r != 1);
            }
        }
    }
}
