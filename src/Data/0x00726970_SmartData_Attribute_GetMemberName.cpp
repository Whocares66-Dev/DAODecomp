#include "ECBase/ECDynArray.h"
#include "SmartData/ObserverNotification.h"
namespace GUI {
class Recipe {};
}

#include "Stub.h"

namespace SmartData {
template <class T>
class IndexedPointerMemberLookup {
public:
    void* GetMemberName(void* array, unsigned int index);
};

class InternalStorage {};


template <class T, class L, class S, class N>
class Attribute {
public:
    void* GetMemberName(unsigned int key);
    char pad0[0xc];
    IndexedPointerMemberLookup<T> lookup;
};
}

// FUNCTION: 0x00726970
template <>
void* SmartData::Attribute<ECBase::ECDynArray<GUI::Recipe*>, SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::Recipe*> >, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    return lookup.GetMemberName(((Stub*)this)->GetAddress_0xC(), key);
}
