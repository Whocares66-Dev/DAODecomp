// Candidate for 0x004794B0 OnlineFeatures::BeginReconnect.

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
    virtual void vfunc54(int arg);
    unsigned char GetByte_0xC();
};

class CClientOptions {
public:
    char pad0[0x250];
    ClientOptionsSub sub250;
};

extern CClientOptions* g_ClientOptions;

class DADM {
public:
    void RequestOfferReset();
    char pad0[0x20];
};

class OnlineFeatures {
public:
    void BeginReconnect();
    void BeginConnect();
    void SaveLogin();
private:
    char pad0[0xDC];
    unsigned char unkDC;
    unsigned char unkDD;
    unsigned char unkDE;
    unsigned char unkDF;
    unsigned char unkE0;
    unsigned char unkE1;
    unsigned char unkE2;
    unsigned char unkE3;
    unsigned char unkE4;
    unsigned char unkE5;
    unsigned char unkE6;
    unsigned char unkE7;
    unsigned int unkE8;
    unsigned char unkEC;
    char pad1[0x6D2C - 0xED];
    DADM dadm;
    unsigned char unk6D4C;
};

// FUNCTION: 0x004794B0
void OnlineFeatures::BeginReconnect()
{
    if (g_ClientOptions != 0) {
        ClientOptionsSub* sub = &g_ClientOptions->sub250;
        if (sub->GetByte_0xC() != 1) {
            sub->vfunc54(1);
            SaveLogin();
        }
    }
    if (unkDC == 0 && unkE8 == 0) {
        unkE8 = 1;
        unkE4 = 1;
        BeginConnect();
        if (unk6D4C == 0) {
            dadm.RequestOfferReset();
            unk6D4C = 1;
        }
    }
}
