struct Stub {
    void* GetAddress_0xC();
};

namespace ECBase {
class ECDynArray {};
class PRCInstalledContent {};
}

namespace SmartData {
class IndexedPointerMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    bool HasMember(unsigned int key);
};
}

// FUNCTION: 0x006AF070
template <>
bool SmartData::Attribute<ECBase::ECDynArray, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::HasMember(unsigned int key)
{
    int* p = (int*)((Stub*)this)->GetAddress_0xC();
    int first = p[1];
    int count = first == 0 ? 0 : (p[2] - first) >> 2;
    return key < (unsigned int)count;
}
