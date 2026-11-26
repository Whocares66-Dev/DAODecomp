#include "SmartData/ObserverNotification.h"
class PlotItems;

namespace SmartData {
class IndexedPointerMemberLookup {
public:
    void* GetMemberName(void* array, unsigned int index);
};
class InternalStorage {};


template <class T, class L, class S, class N>
class Attribute {
public:
    void* Get();
    int pad0[3];
    IndexedPointerMemberLookup lookup;
    void* GetMemberName(unsigned int index);
};
}

// FUNCTION: 0x0073FB30
template <>
void* SmartData::Attribute<PlotItems*, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int index)
{
    return lookup.GetMemberName(Get(), index);
}
