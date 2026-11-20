// Candidate for 0x00486830 OnlineFeatures::OnConnectionClosed.

class OnlineSub {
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
    virtual void vf54(int arg);
};

namespace std {
template<class T> class vector {
public:
    void _Tidy(unsigned char built);
};
}

class OnlineRec40A;

class ContentManager {
public:
    void SetWalletBalance(int value);
};

class HttpManager {
public:
    char pad0[0x54];
    std::vector<OnlineRec40A> recs;
    void Abort();
};

class LockerManager {
public:
    char pad0[0x20];
    int unk20;
    void Disconnect();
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

struct Stub {
    static bool ReturnFalse();
};

struct CClientExoApp {
    char pad0[0x158];
    int guiSystem;
};
extern CClientExoApp* g_clientExoApp;

void FUN_00A1DEE0(int value);

class OnlineFeatures {
public:
    void OnConnectionClosed();
private:
    char pad0[0x64];
    OnlineSub sub64;
    char pad1[0x74 - 0x68];
    OnlineSub sub74;
    char pad2[0x84 - 0x78];
    OnlineSub sub84;
    char pad3[0x94 - 0x88];
    OnlineSub sub94;
    char pad4[0xDC - 0x98];
    bool unkDC;
    bool unkDD;
    bool unkDE;
    char pad5[0xE6 - 0xDF];
    bool unkE6;
    unsigned char unkE7;
    unsigned int unkE8;
    char pad6[0x6D18 - 0xEC];
    LockerManager* lockerManager;
    char pad7[0x6D20 - 0x6D1C];
    ContentManager* contentManager;
    char pad8[0x6D28 - 0x6D24];
    HttpManager* httpManager;
};

// FUNCTION: 0x00486830
void OnlineFeatures::OnConnectionClosed()
{
    unkDC = 0;
    unkE6 = 0;
    sub94.vf54(0);
    unkE8 = 0;
    unkDD = 0;
    sub64.vf54(0);
    sub74.vf54(0);
    sub84.vf54(0);
    unkDE = 0;
    if (g_clientExoApp != 0 && g_clientExoApp->guiSystem != 0 && contentManager != 0) {
        contentManager->SetWalletBalance(-2);
    }
    if (httpManager != 0) {
        httpManager->recs._Tidy(0);
        httpManager->Abort();
    }
    if (lockerManager != 0) {
        int v = lockerManager->unk20;
        if (v != 0) {
            FUN_00A1DEE0(v);
        }
        lockerManager->Disconnect();
    }
    if (!Stub::ReturnFalse()) {
        if (EngineServices::Get() != 0) {
            ECLog::Log((ECLog*)EngineServices::GetLog(), L".\\OnlineFeatures.cpp", 0x99e, 0x2e, L"Online connection closed.");
        }
    }
}
