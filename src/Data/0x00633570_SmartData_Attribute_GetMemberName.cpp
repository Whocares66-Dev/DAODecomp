namespace ECBase {
template <class T>
class ECDynArray {};
}

namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T>
class IndexedMemberLookup {
public:
    void* GetMemberName(void* array, unsigned int index);
};

template <class T, class L, class S, class N>
class Attribute {
public:
    void* GetMemberName(unsigned int key);
};
}

struct Stub {
    void* GetAddress_0xC();
};

// FUNCTION: 0x00633570
template <>
void* SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>>, SmartData::IndexedMemberLookup<int>, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    return ((SmartData::IndexedMemberLookup<ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>>>*)((char*)this + 0xc))->GetMemberName(((Stub*)this)->GetAddress_0xC(), key);
}
