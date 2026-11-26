#include "ECBase/ECDynArray.h"
#include "SmartData/ObserverNotification.h"
#include "SmartData/NoMemberLookup.h"
namespace ECBase {
class SaveFileInfo;

}

#include "Stub.h"

namespace SmartData {

class InternalStorage {};


template <class T>
class IndexedPointerMemberLookup {
public:
    void* GetMemberName(void* array, unsigned int index);
};

template <class T, class L, class S, class N>
class Attribute {
public:
    void* GetMemberName(unsigned int key);
};
}

// FUNCTION: 0x006CD8F0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<ECBase::SaveFileInfo*>, SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<ECBase::SaveFileInfo*>>, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    return ((IndexedPointerMemberLookup<ECBase::ECDynArray<ECBase::SaveFileInfo*>>*)((char*)this + 0xc))->GetMemberName(((Stub*)this)->GetAddress_0xC(), key);
}
