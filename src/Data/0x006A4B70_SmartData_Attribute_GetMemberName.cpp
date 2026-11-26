#include "SmartData/ObserverNotification.h"
class Inventory {};

namespace SmartData {
class InternalStorage {};


template <class T>
class IndexedPointerMemberLookup {
public:
    void* GetMemberName(void* container, unsigned int index);
};

template <class T, class L, class S, class N>
class Attribute {
public:
    void* Get();
    void* GetMemberName(unsigned int key);
};
}

// FUNCTION: 0x006A4B70
template <>
void* SmartData::Attribute<Inventory*, SmartData::IndexedPointerMemberLookup<Inventory>, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    return ((SmartData::IndexedPointerMemberLookup<Inventory>*)((char*)this + 0xc))->GetMemberName(Get(), key);
}
