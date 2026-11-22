#include <new>
#include "SmartData/PointerArrayMemberIteratorImpl.h"
void* __cdecl operator_new(unsigned int size);

__forceinline void* operator new(unsigned int size, ECBase::ECDynArray<ClassRank*>* owner) {
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<ClassRank*> > Iterator;
    Iterator* result = (Iterator*)operator_new(size);
    if (result) result->view = owner;
    return result;
}

namespace SmartData {
class IndexedPointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    void* CreateMemberIterator();
};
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
