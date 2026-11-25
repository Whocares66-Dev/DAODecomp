#include <new>
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include "SmartData/PointerArrayMemberIteratorImpl.h"  // verified class header (tools/adopt.py)


// FUNCTION: 0x00624C40
template <>
void* SmartData::Attribute<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    void* p = ::operator new(0xc);
    if (p != 0) {
        ((SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData*> >*)p)->view = (ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData*>*)((char*)this + 0xc);
        SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData*> >* iterator = new (p) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::GUICommunityFeatures::tagFilterData*> >;
        iterator->index = 0;
        return iterator;
    }
    return 0;
}
