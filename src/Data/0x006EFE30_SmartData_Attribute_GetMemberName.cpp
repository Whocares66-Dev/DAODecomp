#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
#include "ECBase/ECDynArray.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/NoMemberLookup.h"
class PlotTip;

#include "Stub.h"

namespace SmartData {
class IndexedPointerMemberLookup {
public:
    void* GetMemberName(void* array, unsigned int index);
};
class InternalStorage {};



template <class T, class L, class S, class N>
class Attribute {
public:
    char pad0[0xc];
    IndexedPointerMemberLookup lookup;
    void* GetMemberName(unsigned int key);
};
}

// FUNCTION: 0x006EFE30
void* SmartData::Attribute<ECBase::ECDynArray<PlotTip*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    return lookup.GetMemberName(((Stub*)this)->GetAddress_0xC(), key);
}
