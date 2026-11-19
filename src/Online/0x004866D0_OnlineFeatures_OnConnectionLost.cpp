// Candidate for 0x004866D0 OnlineFeatures::OnConnectionLost.

struct OnlineRec40A;

namespace std {
template<class T> class vector {
public:
    void _Tidy(unsigned char built);
};
}

class OnlineSub {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50();
    virtual void vf54(int arg);
    int unk04, unk08, unk0C;
};

namespace GUI {
class GUILogin {
public:
    void ShowErrorResult(int code, int a, int b);
};
}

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

class CClientExoApp {
public:
    char pad0[0x158];
    GuiSystem* guiSystem;
};
extern CClientExoApp* g_clientExoApp;

class ContentManager {
public:
    void SetWalletBalance(int value);
};

class LockerManager {
public:
    char pad0[0x20];
    void* unk20;
    void Disconnect();
};

class HttpManager {
public:
    char pad0[0x54];
    std::vector<OnlineRec40A> recs;
    void Abort();
};

class ECLog {
public:
    static void Log(ECLog* log, const wchar_t* file, int line, unsigned short level, const wchar_t* fmt, ...);
};

class EngineServices {
public:
    static void* Get();
    static void* GetLog();
};

namespace Stub {
bool ReturnFalse();
}

void FUN_00A1DEE0(void* p);

class OnlineFeatures {
public:
    void BeginConnect();
    void OnConnectionLost(int code);
private:
    char pad0[0x64];
    OnlineSub sub64;
    OnlineSub sub74;
    OnlineSub sub84;
    OnlineSub sub94;
    char pad1[0xDC - 0xA4];
    unsigned char unkDC;
    unsigned char unkDD;
    unsigned char unkDE;
    char pad2[0xE4 - 0xDF];
    unsigned char unkE4;
    unsigned char unkE5;
    unsigned char unkE6;
    char pad3[0xE8 - 0xE7];
    unsigned int unkE8;
    char pad4[0x6D18 - 0xEC];
    LockerManager* lockerManager;
    char pad5[0x6D20 - 0x6D1C];
    ContentManager* contentManager;
    char pad6[0x6D28 - 0x6D24];
    HttpManager* httpManager;
};

// FUNCTION: 0x004866D0
void OnlineFeatures::OnConnectionLost(int code)
{
    bool reconnecting = false;
    if (unkDD == 1) {
        reconnecting = true;
    }
    unkDC = 0;
    unkE6 = 0;
    sub94.vf54(0);
    unkDD = 0;
    unkDE = 0;
    sub64.vf54(0);
    sub74.vf54(0);
    sub84.vf54(0);
    if (g_clientExoApp != 0 && g_clientExoApp->guiSystem != 0 && contentManager != 0) {
        contentManager->SetWalletBalance(-2);
    }
    if (httpManager != 0) {
        httpManager->recs._Tidy(0);
        httpManager->Abort();
    }
    if (lockerManager != 0) {
        if (lockerManager->unk20 != 0) {
            FUN_00A1DEE0(lockerManager->unk20);
        }
        lockerManager->Disconnect();
    }
    unkE8 = 1;
    unkE4 = 1;
    BeginConnect();
    if (reconnecting) {
        if (g_clientExoApp != 0) {
            GuiSystem* gs = g_clientExoApp->guiSystem;
            if (gs != 0) {
                GUI::GUILogin* login = gs->vf60(0x27);
                if (login != 0) {
                    login->ShowErrorResult(code, 0, 0);
                }
            }
        }
    }
    if (!Stub::ReturnFalse() && EngineServices::Get() != 0) {
        ECLog::Log((ECLog*)EngineServices::GetLog(), L".\\OnlineFeatures.cpp", 0x96c, 0x2e, L"Online connection lost.");
    }
}
