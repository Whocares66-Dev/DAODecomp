#include "SmartData/ObserverNotification.h"
class Backpack;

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
    int unk00[3];
    IndexedPointerMemberLookup<T> lookup;
    T Get();
    void* GetMemberName(unsigned int index);
};
}

// FUNCTION: 0x0073FAB0
template <>
void* SmartData::Attribute<Backpack*, SmartData::IndexedPointerMemberLookup<Backpack>, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int index)
{
    return lookup.GetMemberName(Get(), index);
}
