#include "SmartData/Attribute.h"
namespace ECBase {
template<class T> class ECDynArray {
public:
    bool operator==(void* other);
    int operator!=(void* other);
};
}



// FUNCTION: 0x00633750
int ECBase::ECDynArray<SmartData::Attribute<bool,SmartData::NoMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>>::operator!=(void* other)
{
    return !operator==(other);
}
