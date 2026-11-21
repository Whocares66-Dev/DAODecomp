#include "ResRef.h"  // verified class header (tools/adopt.py)
namespace std {
class wstring {
public:
    int pad[7];
    wstring();
    ~wstring();
};
}

namespace ECBase {
class ECString {
public:
    static void Format(void* dest, unsigned short* format, ...);
};
}



namespace SmartData {
class Attribute {
public:
    unsigned int Get();
    int unk0, unk4, unk8, unkC;
};
}

class CCModule {
public:
    void SetNamedSlot(int a, int b);
};

class CClientExoApp {
public:
    CCModule* GetModule();
};

extern CClientExoApp* g_clientExoApp;

class CCSoundObject {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(); virtual void vf38(); virtual void vf3C();
    virtual void vf40(); virtual void vf44(); virtual void vf48(); virtual void vf4C();
    virtual void vf50(); virtual void vf54(); virtual void vf58();
    virtual int ReadFields(void* reader, void* structRef, int mode);  // slot 23 (+0x5C)
    SmartData::Attribute attr;  // +0x4
    int pad0[(0xB8 - 0x14) / 4];
    int field_B8[7];  // +0xB8 (std::wstring-sized)
    int LoadFromAreaStruct(void* gff, void* gffStruct);
};

// FUNCTION: 0x007C2880
int CCSoundObject::LoadFromAreaStruct(void* gff, void* gffStruct)
{
    void* g1 = gff;
    void* g2 = gffStruct;
    ResRef res;
    int r = ReadFields(g1, g2, 2);
    int b = attr.Get();
    int* slot = field_B8;
    g_clientExoApp->GetModule()->SetNamedSlot((int)slot, b);
    std::wstring text;
    void* p;
    if ((unsigned int)slot[6] >= 8) {
        p = (void*)slot[1];
    } else {
        p = (void*)&slot[1];
    }
    ECBase::ECString::Format(&text, (unsigned short*)L"(%u)%ls", attr.Get(), p);
    return r;
}
