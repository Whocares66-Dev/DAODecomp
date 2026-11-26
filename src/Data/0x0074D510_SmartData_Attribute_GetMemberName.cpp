#include "SmartData/ObserverNotification.h"
class ItemRepository;

namespace SmartData {
class InternalStorage {};


template <class T>
class IndexedPointerMemberLookup {
public:
    void* GetMemberName(void* item, unsigned int index);
};

template <class T, class L, class S, class N>
class Attribute {
public:
    virtual ~Attribute();
    int pad0[2];
    IndexedPointerMemberLookup<ItemRepository> lookup;
    void* Get();
    void* GetMemberName(unsigned int index);
};
}

// FUNCTION: 0x0074D510
template <>
void* SmartData::Attribute<ItemRepository*, SmartData::IndexedPointerMemberLookup<ItemRepository>, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int index)
{
    return lookup.GetMemberName(Get(), index);
}
