#include "Stub.h"
#include "ECBase/ECDynArray.h"
#include "SmartData/ObserverNotification.h"

namespace GUI {
class TournamentScoreboardEntry {};
}

namespace SmartData {
class InternalStorage {};


template <class T>
class IndexedPointerMemberLookup {
public:
    void* GetMemberName(void* array, unsigned int index);
};

template <class T, template <class> class L, class S, class N>
class Attribute {
public:
    char pad0[0xc];
    void* GetMemberName(unsigned int key);
};
}

// FUNCTION: 0x0072BA30
template <>
void* SmartData::Attribute<ECBase::ECDynArray<GUI::TournamentScoreboardEntry*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    return ((SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::TournamentScoreboardEntry*>>*)((char*)this + 0xc))->GetMemberName(((Stub*)this)->GetAddress_0xC(), key);
}
