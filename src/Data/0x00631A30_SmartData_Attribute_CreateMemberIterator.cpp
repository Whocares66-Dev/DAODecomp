#include <new>
#include "ObjectIDArrayIteratorImpl.h"
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"
#include "SmartData/ObjectIDArrayMemberLookup.h"

// FUNCTION: 0x00631A30
template <>
void* SmartData::Attribute<ECBase::ECDynArray<unsigned int>, ObjectIDArrayMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    void* mem = ::operator new(12);
    if (mem != 0) {
        return new (mem) ObjectIDArrayIteratorImpl((ECBase::ECDynArray<unsigned int>*)((char*)this + 0xc));
    }
    return 0;
}
