// Candidate for 0x006CB6F0 SaveLoadProxy::PublishSavingEnabled.

struct ModuleX {
    char pad0[0x88];
    int unk88;
};

class CCModule {
public:
    char pad0[0x498];
    ModuleX* unk498;
};

class CClientExoApp {
public:
    CCModule* GetModule();
};

extern CClientExoApp* g_clientExoApp;

class AttrBool {
public:
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void Set(unsigned char value);
};

class SaveLoadProxy {
public:
    char pad0[0x58];
    unsigned char savingAllowed;
    AttrBool savingEnabled;
    void PublishSavingEnabled();
};

// FUNCTION: 0x006CB6F0
void SaveLoadProxy::PublishSavingEnabled()
{
    savingEnabled.Set(savingAllowed);
    CCModule* m = g_clientExoApp->GetModule();
    if (m != 0) {
        m = g_clientExoApp->GetModule();
        if (m->unk498 != 0 && m->unk498->unk88 != 0) {
            savingEnabled.Set(0);
        }
    }
}
