// Candidate for 0x00479620 OnlineFeatures::ApplyOnlineOptions.

struct CClientOptions;
extern CClientOptions* g_ClientOptions;

class Stub {
public:
    unsigned char GetByte_0xC();
};

class Inner {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08(unsigned char v);
};

class Outer {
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
    virtual Inner* vf40();
};

void* FUN_0041E250();

class OnlineFeatures {
public:
    void ApplyOnlineOptions();
    void SaveLogin();
    void BeginReconnect();
private:
    char pad0[0x6E86];
    unsigned char unk6E86;
    char pad1[1];
    unsigned char unk6E88;
    char pad2[1];
    unsigned char unk6E8A;
    char pad3[1];
    unsigned char unk6E8C;
};

// FUNCTION: 0x00479620
void OnlineFeatures::ApplyOnlineOptions()
{
    CClientOptions* opts = g_ClientOptions;
    if (opts != 0) {
        unk6E86 = ((Stub*)((char*)opts + 0x280))->GetByte_0xC();
        unk6E8C = 1;
        unk6E88 = ((Stub*)((char*)opts + 0x2A0))->GetByte_0xC();
        unk6E8C = 1;
        unk6E8A = ((Stub*)((char*)opts + 0x290))->GetByte_0xC();
        unk6E8C = 1;
    }
    Outer* o = (Outer*)FUN_0041E250();
    Inner* in = o->vf40();
    void** vt = *(void***)in;
    ((void (__thiscall*)(Inner*, unsigned char))vt[2])(in, ((Stub*)((char*)opts + 0x260))->GetByte_0xC());
    SaveLogin();
    BeginReconnect();
}
