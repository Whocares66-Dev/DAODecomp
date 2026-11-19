class PartyTacticEntry;

namespace ECBase {
template <class T>
class ECDynArray {};
}

namespace SmartData {
template <class T>
class IndexedPointerMemberLookup {
public:
    void* GetMemberName(void* storage, unsigned int index);
};

class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    int pad0[3];
    L lookup;
    void* GetMemberName(unsigned int index);
};
}

struct Stub {
    void* GetAddress_0xC();
};

// FUNCTION: 0x007AEA50
template <>
void* SmartData::Attribute<ECBase::ECDynArray<PartyTacticEntry*>, SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<PartyTacticEntry*> >, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int index)
{
    return lookup.GetMemberName(((Stub*)this)->GetAddress_0xC(), index);
}
