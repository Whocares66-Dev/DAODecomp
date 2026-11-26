#include "ECBase/ECDynArray.h"
#include "SmartData/ObserverNotification.h"
namespace GUI {
namespace GUIPaperdoll {
class CharData;
}
}

#include "Stub.h"

namespace SmartData {
class InternalStorage {};


template <class T>
class IndexedPointerMemberLookup {
public:
    void* GetMemberName(void* array, unsigned int key);
};

template <class T, class L, class S, class N>
class Attribute {
public:
    void* GetMemberName(unsigned int key);
};
}

// FUNCTION: 0x007B5280
template <>
void* SmartData::Attribute<ECBase::ECDynArray<GUI::GUIPaperdoll::CharData*>, SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::GUIPaperdoll::CharData*> >, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    return ((SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::GUIPaperdoll::CharData*> >*)((char*)this + 0xc))->GetMemberName(((Stub*)this)->GetAddress_0xC(), key);
}
