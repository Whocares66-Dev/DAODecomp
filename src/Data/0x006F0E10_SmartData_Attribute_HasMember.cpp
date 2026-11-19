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
    bool HasMember(unsigned int key);
};
}

// FUNCTION: 0x006F0E10
template <>
bool SmartData::Attribute<ECBase::ECDynArray<int>, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::HasMember(unsigned int key)
{
    int* p = (int*)((Stub*)this)->GetAddress_0xC();
    unsigned int count = p[1] == 0 ? 0 : (unsigned int)((p[2] - p[1]) / 0x34);
    return key < count;
}
