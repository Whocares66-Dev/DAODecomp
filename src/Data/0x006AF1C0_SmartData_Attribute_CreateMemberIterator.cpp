#include "SmartData/PointerArrayMemberIteratorImpl.h"  // verified class header (tools/adopt.py)
void* __cdecl operator_new(unsigned int size);

__forceinline void* operator new(unsigned int, void* p) { return p; }

namespace SmartData {
class IndexedPointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    char pad0[0xc];
    void* CreateMemberIterator();
};
}

// FUNCTION: 0x006AF1C0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<EffectGUIInfo*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    void* p = operator_new(0xc);
    if (p != 0) {
        SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<EffectGUIInfo*> >* iterator = (SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<EffectGUIInfo*> >*)p;
        iterator->view = (ECBase::ECDynArray<EffectGUIInfo*>*)((char*)this + 0xc);
        new (p) SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<EffectGUIInfo*> >;
        iterator->index = 0;
        return p;
    }
    return 0;
}
