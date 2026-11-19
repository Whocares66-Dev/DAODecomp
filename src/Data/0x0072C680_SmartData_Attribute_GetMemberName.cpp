namespace ECBase {
template <class T> class ECDynArray {};
}

namespace GUI {
class ChampionshipScoreboardEntry {};
}

struct Stub {
    void* GetAddress_0xC();
};

namespace SmartData {
class IndexedPointerMemberLookup {
public:
    void* GetMemberName(void* array, unsigned int index);
};
class InternalStorage {};
class ObserverNotification {};
class IndexedPointerMemberLookup2 {};

template <class T, class L, class S, class N>
class Attribute {
public:
    void* GetMemberName(unsigned int key);
};
}

// FUNCTION: 0x0072C680
template <>
void* SmartData::Attribute<ECBase::ECDynArray<GUI::ChampionshipScoreboardEntry*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    return ((SmartData::IndexedPointerMemberLookup*)((char*)this + 0xc))->GetMemberName(((Stub*)this)->GetAddress_0xC(), key);
}
