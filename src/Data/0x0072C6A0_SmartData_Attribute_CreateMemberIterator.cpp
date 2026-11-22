#include "SmartData/PointerArrayMemberIteratorImpl.h"  // verified class header (tools/adopt.py)
void* operator_new(unsigned int size);

namespace SmartData {
class IndexedPointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    void* CreateMemberIterator();
    int pad0[3];
};
}

// FUNCTION: 0x0072C6A0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry*> > Impl;
    Impl* p = (Impl*)operator_new(12);
    if (p != 0) {
        p->Impl::PointerArrayMemberIteratorImpl();
        p->view = (ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry*>*)((char*)this + 0xc);
        p->index = 0;
        return p;
    }
    return 0;
}
