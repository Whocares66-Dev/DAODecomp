struct Stub {
    void* GetAddress_0xC();
};

namespace ECBase {
class PartyMemberApproval;
template <class T>
class ECDynArray {};
}

namespace SmartData {
class InternalStorage {};
class ObserverNotification {};

template <class T>
class IndexedPointerMemberLookup {
public:
    void* GetMemberName(void* array, unsigned int index);
};

template <class T, class L, class S, class N>
class Attribute {
public:
    void* GetMemberName(unsigned int key);
};
}

// FUNCTION: 0x00632570
template <>
void* SmartData::Attribute<ECBase::ECDynArray<ECBase::PartyMemberApproval*>, SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<ECBase::PartyMemberApproval*>>, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    return ((SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<ECBase::PartyMemberApproval*>>*)((char*)this + 0xc))->GetMemberName(((Stub*)this)->GetAddress_0xC(), key);
}
