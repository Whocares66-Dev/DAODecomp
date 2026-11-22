#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
namespace ECBase {

template <class T>
class ECDynArray {
public:
    bool operator!=(void* other);
    void* operator=(void* other);
};
}

struct Stub {
    void TailCallVirtual_0xC(void* self);
};

namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    void* Set(void* value);
};
}

// FUNCTION: 0x004AC7B0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<ECBase::ECString>, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Set(void* value)
{
    if (((ECBase::ECDynArray<ECBase::ECString>*)((char*)this + 0xc))->operator!=(value)) {
        ((ECBase::ECDynArray<ECBase::ECString>*)((char*)this + 0xc))->operator=(value);
        ((Stub*)((char*)this + 4))->TailCallVirtual_0xC(this);
    }
    return this;
}
