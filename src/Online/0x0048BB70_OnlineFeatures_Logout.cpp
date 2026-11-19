// Candidate for 0x0048BB70 OnlineFeatures::Logout.

#include <windows.h>

namespace std {
template<class T> class vector {
public:
    void _Tidy(unsigned char built);
};
class wstring {
public:
    char pad[0x1c];
    wstring(const char* text);
    ~wstring();
};
}

namespace GUI {
class GUILogin {
public:
    void ResetAccountCreationChoices();
};
}

class LogSink {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5C();
    virtual void vf60(int level, const char* msg);
};

class GuiSystem {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50(); virtual void vf54(); virtual void vf58(); virtual void vf5C();
    virtual GUI::GUILogin* vf60(int id);
};

class OptionsSub {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50(); virtual void vf54(int v);
};

class ClientExoApp {
public:
    char pad0[0x158];
    GuiSystem* guiSystem;
};
extern ClientExoApp* g_clientExoApp;

class ClientOptions {
public:
    char pad0[0x230];
    OptionsSub sub230;
};
extern ClientOptions* g_ClientOptions;

extern std::wstring g_emptyString;

class LockerManager {
public:
    char pad0[0x20];
    int field20;
    void Disconnect();
    ~LockerManager();
};

class HttpManager {
public:
    char pad0[0x54];
    std::vector<int> vec54;
    void Abort();
};

class ScriptBackend {
public:
    void ForScript_SendOnlineTelemetry(int a, int b, std::wstring* text, int c);
};

class OnlineFeatures {
public:
    void Logout();
    void LoadOrCreateProfile();
    void SetCurrentAccountName(const std::wstring& name);
    void SaveLogin();
    void SendOnlineTelemetry(int a, int b, std::wstring* text, int c);
private:
    char pad0[0xDD];
    unsigned char flagDD;
    char pad1[0xE3 - 0xDE];
    unsigned char unkE3;
    char pad2[0x6D18 - 0xE4];
    LockerManager* lockerManager;
    char pad3[0x6D28 - 0x6D1C];
    HttpManager* httpManager;
};

void* FUN_0041E260();
void FUN_0042EBD0();
void FUN_00A1DEE0(int v);
void __cdecl operator_delete(void* p);

// FUNCTION: 0x0048BB70
void OnlineFeatures::Logout()
{
    if (flagDD != 0) {
        LoadOrCreateProfile();
        std::wstring name("");
        SendOnlineTelemetry(0x47414d45, 0x4c4f474f, &name, 0);
        FUN_0042EBD0();
        if (httpManager != 0) {
            httpManager->vec54._Tidy(0);
            httpManager->Abort();
        }
        if (lockerManager != 0) {
            int v = lockerManager->field20;
            if (v != 0) {
                FUN_00A1DEE0(v);
            }
            lockerManager->Disconnect();
        }
        GUI::GUILogin* login = g_clientExoApp->guiSystem->vf60(0x27);
        if (login != 0) {
            login->ResetAccountCreationChoices();
        }
        LogSink* p = (LogSink*)FUN_0041E260();
        if (p != 0) {
            p->vf60(5, "Logout");
        }
        SetCurrentAccountName(g_emptyString);
        if (g_ClientOptions != 0) {
            g_ClientOptions->sub230.vf54(0);
        }
        SaveLogin();
        LockerManager* lm = lockerManager;
        if (lm != 0) {
            lm->~LockerManager();
            operator_delete(lm);
            lockerManager = 0;
        }
        unkE3 = 0;
    } else {
        LogSink* p = (LogSink*)FUN_0041E260();
        p->vf2C();
    }
}
