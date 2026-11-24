#include "ECBase/ECString.h"
namespace ECBase { template<class T> class ECDynArray; }
#define wstring ObserverSDKWString
#include <vector>
#undef wstring
#include <windows.h>
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)


class CCCreature;
namespace SmartData {
class SmartObject {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
};
class TokenObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void Store(ECBase::ECString*, unsigned int);
};
template<class T> class Attribute {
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
    virtual void* vf48();
};
class TokenManager {
public:
    int unk0;
    TokenObject inner4;
    void SetObject(unsigned id, SmartObject* obj);
    static TokenManager* Get();
};
}

unsigned int Crc32Wide(void* data, int length);

class CCParty {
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
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf64();
    int pad0[5];
    SmartData::SmartObject unk18;
    int pad1[1];
    // Storage for the abstract Observer subobject at +0x20.
    int observer20[sizeof(Messages::Observer) / sizeof(int)];
    int pad2[(0x194 - 0x34) / 4];
    SmartData::Attribute<ECBase::ECDynArray<CCCreature*> > selectedCreatures;
    void RegisterWithTokenManager();
};

// The token name is the caller's temporary, converted from the literal at the call (no /GS buffer cookie).
static __forceinline void RegisterTokenObject(SmartData::TokenManager*& tm, const ECBase::ECString& name,
                                              SmartData::SmartObject* obj)
{
    tm = SmartData::TokenManager::Get();
    unsigned int id = Crc32Wide((void*)name.c_str(), name.size());
    tm->SetObject(id, obj);
    tm->inner4.Store((ECBase::ECString*)&name, id);
}

// FUNCTION: 0x006310C0
void CCParty::RegisterWithTokenManager()
{
    SmartData::SmartObject* obj = &unk18;
    obj->RegisterClass();
    SmartData::TokenManager* tm;
    RegisterTokenObject(tm, L"Party", obj);
    void* observable = selectedCreatures.vf48();
    reinterpret_cast<Messages::Observer*>(observer20)->Observe(observable);
    vf64();
}
