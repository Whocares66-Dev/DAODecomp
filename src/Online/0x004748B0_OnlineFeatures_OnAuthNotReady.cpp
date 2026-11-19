// Candidate for 0x004748B0 OnlineFeatures::OnAuthNotReady.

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

class Stub {
public:
    static bool ReturnFalse();
};

class EngineServices {
public:
    static int Get();
    static void* GetLog();
};

class ECLog {
public:
    static void Log(void* log, const wchar_t* file, int line, int level, const wchar_t* msg);
};

class OnlineFeatures {
public:
    void OnAuthNotReady();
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
    unsigned char unkDC;
    char pad5[0xE6 - 0xDD];
    unsigned char unkE6;
    char pad6[0xE8 - 0xE7];
    unsigned int unkE8;
};

// FUNCTION: 0x004748B0
void OnlineFeatures::OnAuthNotReady()
{
    unkDC = 0;
    unkE6 = 0;
    sub94.vf54(0);
    unkE8 = 0;
    sub64.vf54(0);
    sub74.vf54(0);
    sub84.vf54(0);
    if (!Stub::ReturnFalse()) {
        if (EngineServices::Get() != 0) {
            ECLog::Log(EngineServices::GetLog(), L".\\OnlineFeatures.cpp", 0x8fc, 0x2e, L"No auth ready.");
        }
    }
}
