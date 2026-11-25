// Candidate for 0x00738FC0 SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSlider<float>*>,SmartData::IndexedPointerMemberLookup,SmartData::InternalStorage,SmartData::ObserverNotification>::CreateMemberIterator. Check: python tools/daocheck.py <this file>

#include <new>
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include "SmartData/PointerArrayMemberIteratorImpl.h"  // verified class header (tools/adopt.py)


// FUNCTION: 0x00738FC0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<GUI::AppearanceSlider<float>*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::AppearanceSlider<float>*> > Impl;
    Impl* p = (Impl*)::operator new(12);
    if (p != 0) {
        new (p) Impl;
        p->view = (ECBase::ECDynArray<GUI::AppearanceSlider<float>*>*)((char*)this + 0xc);
        p->index = 0;
        return p;
    }
    return 0;
}
