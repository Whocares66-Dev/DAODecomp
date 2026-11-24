#include <new>
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include "SmartData/PointerArrayMemberIteratorImpl.h"  // verified class header (tools/adopt.py)



// FUNCTION: 0x006AF1C0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<EffectGUIInfo*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    void* p = ::operator new(0xc);
    if (p != 0) {
        SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<EffectGUIInfo*> >* iterator = (SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<EffectGUIInfo*> >*)p;
        iterator->view = (ECBase::ECDynArray<EffectGUIInfo*>*)((char*)this + 0xc);
        new (p) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<EffectGUIInfo*> >;
        iterator->index = 0;
        return p;
    }
    return 0;
}
