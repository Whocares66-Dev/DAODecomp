namespace ECBase {
class ECDynArray {};
class MapTravelPoint {};
}

namespace SmartData {
class IndexedPointerMemberLookup {
public:
    void* GetMemberName(void* array, unsigned int index);
};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    void* GetMemberName(unsigned int index);
};
}

struct Stub {
    void* GetAddress_0xC();
};

// FUNCTION: 0x007C6A40
template <>
void* SmartData::Attribute<ECBase::ECDynArray, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int index)
{
    return ((IndexedPointerMemberLookup*)((char*)this + 0xc))->GetMemberName(((Stub*)this)->GetAddress_0xC(), index);
}
