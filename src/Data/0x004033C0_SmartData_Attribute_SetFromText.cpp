#include <string.h>
#include <wchar.h>
#include <windows.h>
#include <stdarg.h>
#include <xstring>
#pragma push_macro("throw")
// Preserve the original out-of-line string destructor and its exception behavior.
#define throw(...) ; void LegacyDestructorBody() __pragma(pop_macro("throw"))
#include "ECBase/ECString.h"
#undef throw

class StringAssignment {
public:
    std::wstring& FUN_004C2AB0(const std::wstring& other);
};
struct Stub {
    void* GetAddress_0xC();
};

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
    virtual void vf54(void* v);
    void SetFromText(void* text);
};
}

#pragma strict_gs_check(on)
#pragma inline_depth(0)
// FUNCTION: 0x004033C0
template <>
void SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::SetFromText(void* text)
{
    std::wstring local(*(std::wstring*)((Stub*)this)->GetAddress_0xC());
    ((StringAssignment&)local).FUN_004C2AB0(*(std::wstring*)text);
    this->vf54(&local);
}
