#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
namespace ECBase {
template <class T>
class ECDynArray {
public:
    ECDynArray(const ECDynArray& other);
    static void __cdecl Reset(int first, void* vec);
    ~ECDynArray();
    int pad[4];
};

}

namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0A();
    virtual void vf0B();
    virtual void vf0C();
    virtual void vf0D();
    virtual void vf0E();
    virtual void vf0F();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void* Set(void* value);
    void SetFromText(void* text);
};
}

struct Stub {
    void* GetAddress_0xC();
};

// FUNCTION: 0x004B0F80
template <>
void SmartData::Attribute<ECBase::ECDynArray<ECBase::ECString>, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::SetFromText(void* text)
{
    ECBase::ECDynArray<ECBase::ECString> local(*(ECBase::ECDynArray<ECBase::ECString>*)((Stub*)this)->GetAddress_0xC());
    ECBase::ECDynArray<ECBase::ECString>::Reset((int)text, &local);
    this->Set(&local);
}
