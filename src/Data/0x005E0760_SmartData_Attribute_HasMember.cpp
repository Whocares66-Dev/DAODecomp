struct Stub {
    void* GetAddress_0xC();
};

namespace ECBase {
template <class T>
class ECDynArray {};
}

namespace SmartData {
class NoMemberLookup {};
class IndexedMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    int HasMember(unsigned int index);
};
}

// FUNCTION: 0x005E0760
template <>
int SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::HasMember(unsigned int index)
{
    int* p = (int*)((Stub*)this)->GetAddress_0xC();
    return index < (p[1] == 0 ? 0u : (unsigned int)((p[2] - p[1]) >> 4));
}
