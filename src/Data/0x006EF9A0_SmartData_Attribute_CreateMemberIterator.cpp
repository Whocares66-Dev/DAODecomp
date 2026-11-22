#include "SmartData/PointerArrayMemberIteratorImpl.h"

namespace ECBase {
class CodexEntry;
}

namespace SmartData {
class IndexedPointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    int unk00[3];
    int value0C;
    void* CreateMemberIterator();
};
}

void* __cdecl operator_new(unsigned int size);
void* __cdecl operator new(unsigned int size);
inline void* __cdecl operator new(unsigned int, void* p) { return p; }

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
