#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
struct StringAssignment {
    std::wstring& FUN_004C2AB0(const std::wstring& other);
};

struct Stub {
    void TailCallVirtual_0xC(void* self);
};

namespace SmartData {
class NoMemberLookup {};
class ExternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    int unk00[3];
    void* value0C;
    void* Set(void* value);
};
}

// FUNCTION: 0x00696730
template <>
void* SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::ExternalStorage, SmartData::ObserverNotification>::Set(void* value)
{
    if (((ECBase::ECString*)value0C)->operator!=((ECBase::ECString*)value))
    {
        static_cast<StringAssignment*>(value0C)->FUN_004C2AB0(*static_cast<const std::wstring*>(value));
        ((Stub*)((char*)this + 4))->TailCallVirtual_0xC(this);
    }
    return this;
}
