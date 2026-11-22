#include "SmartData/PointerArrayMemberIteratorImpl.h"  // verified class header (tools/adopt.py)
void* __cdecl operator_new(unsigned int size);
__forceinline void* operator new(unsigned int, void* p) { return p; }

namespace GUI {
class TournamentScoreboardEntry {};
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

// FUNCTION: 0x0072BA50
template <>
void* SmartData::Attribute<ECBase::ECDynArray<GUI::TournamentScoreboardEntry*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::TournamentScoreboardEntry*> > Impl;
    Impl* it = (Impl*)operator_new(12);
    if (it != 0) {
        it->view = (ECBase::ECDynArray<GUI::TournamentScoreboardEntry*>*)((char*)this + 0xc);
        new (it) Impl;
        it->index = 0;
        return it;
    }
    return 0;
}
