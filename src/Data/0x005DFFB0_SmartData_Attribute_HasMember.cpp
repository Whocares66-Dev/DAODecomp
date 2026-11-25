#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
namespace ECBase {

template <class T> class ECDynArray {};
}

#include "SmartData/Attribute.h"

#include "Stub.h"

struct DynArrayHeader {
    int unk00;
    int first;
    int last;
};

// FUNCTION: 0x005DFFB0
template <>
int SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>>, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::HasMember(unsigned int index)
{
    DynArrayHeader* p = (DynArrayHeader*)this->GetValueAddress();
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
