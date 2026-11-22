#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
namespace ECBase {

template <class T> class ECDynArray {};
}

namespace SmartData {
class NoMemberLookup {};
class IndexedMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    int HasMember(unsigned int index);
};
}

struct Stub {
    void* GetAddress_0xC();
};

struct DynArrayHeader {
    int unk00;
    int first;
    int last;
};

// FUNCTION: 0x005DFFB0
template <>
int SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>>, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::HasMember(unsigned int index)
{
    DynArrayHeader* p = (DynArrayHeader*)((Stub*)this)->GetAddress_0xC();
    unsigned int count;
    if (p->first == 0)
    {
        count = 0;
    }
    else
    {
        count = (unsigned int)((p->last - p->first) / 0x28);
    }
    return index < count;
}
