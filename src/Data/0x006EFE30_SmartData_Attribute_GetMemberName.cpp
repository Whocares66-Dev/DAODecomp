#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
namespace ECBase {

template <class T> class ECDynArray {};
}
class PlotTip;

struct Stub {
    void* GetAddress_0xC();
};

namespace SmartData {
class IndexedPointerMemberLookup {
public:
    void* GetMemberName(void* array, unsigned int index);
};
class InternalStorage {};
class ObserverNotification {};
class NoMemberLookup {};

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
