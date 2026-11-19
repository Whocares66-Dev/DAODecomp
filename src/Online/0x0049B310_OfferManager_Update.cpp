// Candidate for 0x0049B310 OfferManager::Update.

namespace std {
class wstring {
public:
    int pad[7];
    wstring(const char* text);
    ~wstring();
};
}

class ScriptBackend {
public:
    void ForScript_SendOnlineTelemetry(unsigned int a, unsigned int b, std::wstring* s, int c);
};

class EclipseGame {
public:
    static EclipseGame* Get();
    ScriptBackend* GetOnlineFeatures();
};

class Notifications {
public:
    void AddOfferAlert();
};

class CCParty {
public:
    char pad0[0x330];
    Notifications notifications;
};

class CClientExoApp {
public:
    int GetGameMode();
    CCParty* GetParty();
};

extern CClientExoApp* g_clientExoApp;

class OfferManager {
public:
    void SendAddInTelemetry();
    void Update();

    char pad0[0x90];
    unsigned char unk90;
    unsigned char unk91;
    int pad92;
    unsigned char unk98;
};

// FUNCTION: 0x0049B310
void OfferManager::Update()
{
    if (unk98 != 0) {
        return;
    }
    if (unk90 != 0) {
        unk90 = 0;
        SendAddInTelemetry();
    }
    if (unk91 != 0 && g_clientExoApp != 0) {
        if (g_clientExoApp->GetGameMode() == 0) {
            if (g_clientExoApp->GetParty() != 0) {
                CCParty* p = g_clientExoApp->GetParty();
                (&p->notifications)->AddOfferAlert();
                unk91 = 0;
                if (EclipseGame::Get() != 0) {
                    std::wstring s("offer");
                    EclipseGame::Get()->GetOnlineFeatures()->ForScript_SendOnlineTelemetry(0x47414d45, 0x504e4f54, &s, 0);
                }
            }
        }
    }
}
