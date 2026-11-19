// Candidate for 0x0047A4C0 OnlineFeatures::OnDisconnected.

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
    virtual void vf54(int flag);
private:
    int unk4[3];
};

namespace GUI {
class GUILogin {
public:
    void ShowErrorResult(int code, int a, int b);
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
    virtual GUI::GUILogin* vf60(int arg);
};

class Stub {
public:
    unsigned char GetByte_0xC();
    static bool ReturnFalse();
};

class EngineServices {
public:
    static int Get();
    static void* GetLog();
};

class ECLog {
public:
    static void Log(ECLog* log, const wchar_t* file, int line, unsigned short level, const wchar_t* fmt, ...);
};

struct CClientExoApp {
    char pad0[0x158];
    GUISystem* guiSystem;
};
extern CClientExoApp* g_clientExoApp;

class OnlineFeatures {
public:
    void OnDisconnected(int errorCode);
    void BeginReconnect();
private:
    char pad0[0x64];
    OnlineSub sub64;
    OnlineSub sub74;
    OnlineSub sub84;
    OnlineSub sub94;
    char pad1[0xCC - 0xA4];
    unsigned int unkCC;
    char pad2[0xDC - 0xD0];
    unsigned char unkDC;
    char pad3[0xE4 - 0xDD];
    unsigned char unkE4;
    char pad4[0xE6 - 0xE5];
    unsigned char unkE6;
    char pad5[0xE8 - 0xE7];
    unsigned int unkE8;
};

// FUNCTION: 0x0047A4C0
void OnlineFeatures::OnDisconnected(int errorCode)
{
    unkDC = 0;
    unkE6 = 0;
    sub94.vf54(0);
    sub64.vf54(0);
    sub74.vf54(0);
    sub84.vf54(0);
    if ((int)unkE8 > 0 && (int)unkE8 < 0x14) {
        unkE4 = 1;
        BeginReconnect();
        return;
    }
    if (g_clientExoApp != 0) {
        GUISystem* gui = g_clientExoApp->guiSystem;
        if (gui != 0 && ((Stub*)&unkCC)->GetByte_0xC() == 1) {
            GUI::GUILogin* login = gui->vf60(0x27);
            if (login != 0) {
                login->ShowErrorResult(errorCode, 0, 0);
            }
        }
    }
    unkE8 = 0;
    if (!Stub::ReturnFalse() && EngineServices::Get()) {
        ECLog::Log(static_cast<ECLog*>(EngineServices::GetLog()), L".\\OnlineFeatures.cpp", 0x920, 0x2e, L"Connection failed.");
    }
}
