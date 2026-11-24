#include <new>
#include "ECBase/ECDynArray.h"
#include "SmartData/Attribute.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include "SmartData/PointerArrayMemberIteratorImpl.h"  // verified class header (tools/adopt.py)

namespace GUI {
class TournamentScoreboardEntry {};
}



// FUNCTION: 0x0072BA50
template <>
void* SmartData::Attribute<ECBase::ECDynArray<GUI::TournamentScoreboardEntry*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::CreateMemberIterator()
{
    typedef SmartData::PointerArrayMemberIteratorImpl<ECBase::ECDynArray<GUI::TournamentScoreboardEntry*> > Impl;
    Impl* it = (Impl*)::operator new(12);
    if (it != 0) {
        it->view = (ECBase::ECDynArray<GUI::TournamentScoreboardEntry*>*)((char*)this + 0xc);
        new (it) Impl;
        it->index = 0;
        return it;
    }
    return 0;
}
