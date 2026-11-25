#include "SmartData/Attribute.h"
namespace ECBase {
template<class T> class ECDynArray {
public:
    bool operator==(void* other);
    int operator!=(void* other);
};
}

// FUNCTION: 0x006B02F0
int ECBase::ECDynArray<SmartData::Attribute<short,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>::operator!=(void* other)
{
    bool bVar1;
    bVar1 = operator==(other);
    return bVar1 ? 0 : 1;
}
