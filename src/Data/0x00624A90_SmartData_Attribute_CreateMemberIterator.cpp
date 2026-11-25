#include <new>
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include "SmartData/PointerArrayMemberIteratorImpl.h"  // verified class header (tools/adopt.py)


// FUNCTION: 0x00624A90
template <>
void* SmartData::Attribute<ECBase::ECDynArray<GUI::GUIScreenshotInfo*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::GUIScreenshotInfo*> >* p =
        (SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::GUIScreenshotInfo*> >*)::operator new(12);
    if (p != 0) {
        new (p) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::GUIScreenshotInfo*> >;
        p->view = (ECBase::ECDynArray<GUI::GUIScreenshotInfo*>*)((char*)this + 0xc);
        p->index = 0;
        return p;
    }
    return 0;
}
