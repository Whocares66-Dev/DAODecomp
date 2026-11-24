#include <new>
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include "SmartData/PointerArrayMemberIteratorImpl.h"

namespace ECBase {
class CodexEntry;
}


void* __cdecl operator new(unsigned int size);

// FUNCTION: 0x006EF9A0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<ECBase::CodexEntry*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<ECBase::CodexEntry*> > Iterator;
    Iterator* result = (Iterator*)::operator new(sizeof(Iterator));
    if (result) {
        result->view = (ECBase::ECDynArray<ECBase::CodexEntry*>*)((char*)this + 0xc);
        Iterator* constructed = new (result) Iterator;
        constructed->index = 0;
        return constructed;
    }
    return 0;
}
