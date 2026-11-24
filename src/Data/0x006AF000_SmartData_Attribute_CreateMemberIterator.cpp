#include <new>
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include "SmartData/PointerArrayMemberIteratorImpl.h"

__forceinline void* operator new(unsigned int size, ECBase::ECDynArray<ClassRank*>* owner) {
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<ClassRank*> > Iterator;
    Iterator* result = (Iterator*)::operator new(size);
    if (result) result->view = owner;
    return result;
}


// FUNCTION: 0x006AF000
template <>
void* SmartData::Attribute<ECBase::ECDynArray<ClassRank*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<ClassRank*> > Iterator;
    Iterator* result = new ((ECBase::ECDynArray<ClassRank*>*)((char*)this + 0xc)) Iterator;
    if (result) result->index = 0;
    return result;
}
