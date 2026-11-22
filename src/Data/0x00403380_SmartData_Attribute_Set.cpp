#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
class StringAssignment {
public:
    std::wstring& FUN_004C2AB0(const std::wstring& other);
};

struct Stub {
    void TailCallVirtual_0xC(void* p);
};

namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    int unk00;
    int unk04;
    int unk08;
    void* Set(void* value);
};
}


// FUNCTION: 0x00403380
template <>
void* SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Set(void* value)
{
    if (((ECBase::ECString*)((char*)this + 0xc))->operator!=((ECBase::ECString*)value))
    {
        ((StringAssignment*)((char*)this + 0xc))->FUN_004C2AB0(*(const std::wstring*)value);
        ((Stub*)((char*)this + 4))->TailCallVirtual_0xC(this);
    }
    return this;
}
