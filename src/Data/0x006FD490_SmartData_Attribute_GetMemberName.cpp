struct Stub {
    void* GetAddress_0xC();
};

class ArmyInfo;

namespace ECBase {
template <class T>
class ECDynArray {};
}

namespace SmartData {
class InternalStorage {};
class ObserverNotification {};
class IndexedPointerMemberLookupBase {};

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

// FUNCTION: 0x006FD490
template <>
void* SmartData::Attribute<ECBase::ECDynArray<ArmyInfo*>, SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<ArmyInfo*>>, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    unsigned int k = key;
    return ((SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<ArmyInfo*>>*)((char*)this + 0xc))->GetMemberName(((Stub*)this)->GetAddress_0xC(), k);
}
