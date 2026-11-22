#pragma strict_gs_check(on)
#pragma inline_depth(1)
#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
// Preserve the original out-of-line operator= and potentially throwing destructor ABI.
// The verified string supplies all storage and copy construction; this adapter adds no fields.
struct TextTemporary_FUN_004C0DB0 : std::wstring {
    TextTemporary_FUN_004C0DB0(const std::wstring& value) : std::wstring(value) {}
    ~TextTemporary_FUN_004C0DB0();
    std::wstring& FUN_004C2AB0(const std::wstring& value);
};

namespace SmartData {
class NoMemberLookup {};
class ExternalStorage {};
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
    void* Get();
    void SetFromText(void* text);
};
}

// FUNCTION: 0x00696760
template <>
void SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::ExternalStorage, SmartData::ObserverNotification>::SetFromText(void* text)
{
    TextTemporary_FUN_004C0DB0 local(*(std::wstring*)this->Get());
    local.FUN_004C2AB0(*(std::wstring*)text);
    this->vf54(&local);
}
