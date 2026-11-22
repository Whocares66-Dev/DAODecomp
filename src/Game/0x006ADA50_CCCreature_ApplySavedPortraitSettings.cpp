// Candidate for 0x006ADA50 CCCreature::ApplySavedPortraitSettings.

namespace Gff4 {
class BlockRef {
public:
    void* a;
    int unk4;
    int unk8;
    bool HasField(unsigned int id);
    bool IsFieldUnset(unsigned int id);
    float GetFloat(unsigned int id, float* out);
};
}

class SaveGame {
public:
    Gff4::BlockRef GetPlayerCharCharStruct();
};

class CClientExoApp {
public:
    char pad0[0x14C];
    SaveGame* saveGame;
};

extern CClientExoApp* g_clientExoApp;

class PortraitObj {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void SetValue(float v);
    int pad0[3];
};

class PortraitProperties {
public:
    int pad0[0x58 / 4];
    float f58;
    float f5c;
    float f60;
    float f64;
    float f68;
    PortraitObj obj;   // 0x6C
    float f7c;
};

class Stub {
public:
    PortraitProperties** GetAddress_0xC();
    char pad0[0x10];
};

class CCCreature {
public:
    char pad0[0x598];
    Stub portraitProperties;   // 0x598
    char pad1[0x7D4 - 0x598 - 0x10];
    unsigned char charType;    // 0x7D4

    void ApplySavedPortraitSettings();
};

// FUNCTION: 0x006ADA50
void CCCreature::ApplySavedPortraitSettings()
{
    volatile int pad0;
    volatile int pad1;

    float v;
    if (g_clientExoApp != 0 && g_clientExoApp->saveGame != 0 && charType == 1)
    {
        Gff4::BlockRef local = g_clientExoApp->saveGame->GetPlayerCharCharStruct();
        if (local.a != 0)
        {
            if (local.HasField(0x3FCC))
            {
                if (!local.IsFieldUnset(0x3FCC))
                {
                    *(int*)&v = 0;
                    v = local.GetFloat(0x3FCC, &v);
                    (*portraitProperties.GetAddress_0xC())->f58 = v;
                }
            }
            if (local.HasField(0x3FCD))
            {
                if (!local.IsFieldUnset(0x3FCD))
                {
                    *(int*)&v = 0;
                    v = local.GetFloat(0x3FCD, &v);
                    (*portraitProperties.GetAddress_0xC())->f5c = v;
                }
            }
            if (local.HasField(0x3FD0))
            {
                if (!local.IsFieldUnset(0x3FD0))
                {
                    *(int*)&v = 0;
                    v = local.GetFloat(0x3FD0, &v);
                    (*portraitProperties.GetAddress_0xC())->f60 = v;
                }
            }
            if (local.HasField(0x3FD1))
            {
                if (!local.IsFieldUnset(0x3FD1))
                {
                    *(int*)&v = 0;
                    v = local.GetFloat(0x3FD1, &v);
                    (*portraitProperties.GetAddress_0xC())->f64 = v;
                }
            }
            if (local.HasField(0x3FD2))
            {
                if (!local.IsFieldUnset(0x3FD2))
                {
                    *(int*)&v = 0;
                    v = local.GetFloat(0x3FD2, &v);
                    (*portraitProperties.GetAddress_0xC())->f68 = v;
                }
            }
            if (local.HasField(0x3FCE))
            {
                if (!local.IsFieldUnset(0x3FCE))
                {
                    *(int*)&v = 0;
                    v = local.GetFloat(0x3FCE, &v);
                    (*portraitProperties.GetAddress_0xC())->obj.SetValue(v);
                }
            }
            if (local.HasField(0x3FCF))
            {
                if (!local.IsFieldUnset(0x3FCF))
                {
                    *(int*)&v = 0;
                    v = local.GetFloat(0x3FCF, &v);
                    (*portraitProperties.GetAddress_0xC())->f7c = v;
                }
            }
        }
    }
}



