#include "ECBase/ECString.h"  // verified class header (tools/adopt.py)
namespace ECBase {

template <class T>
class ECDynArray {};
}

namespace SmartData {
class NoMemberLookup {};
class IndexedMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    char pad0[0x10];
    int memberFirst;
    int memberLast;
    unsigned int GetMemberCount();
};
}

// FUNCTION: 0x005DFFF0
template <>
unsigned int SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberCount()
{
    if (memberFirst == 0) {
        return 0;
    }
    int n = memberLast - memberFirst;
    return n / 0x28;
}
