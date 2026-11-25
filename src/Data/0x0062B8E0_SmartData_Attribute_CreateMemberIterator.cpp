#include <new>
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include "SmartData/PointerArrayMemberIteratorImpl.h"  // verified class header (tools/adopt.py)
#include <new>



// FUNCTION: 0x0062B8E0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<AbilityGUIInfo*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<AbilityGUIInfo*> > Impl;
    Impl* p = (Impl*)::operator new(12);
    if (p != 0) {
        new (p) Impl;
        p->view = (ECBase::ECDynArray<AbilityGUIInfo*>*)((char*)this + 0x0c);
        p->index = 0;
        return p;
    }
    return 0;
}
