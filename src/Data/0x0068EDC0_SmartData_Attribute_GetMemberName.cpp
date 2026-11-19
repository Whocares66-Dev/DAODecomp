namespace ECBase {
template <class T> class ECDynArray {};
}

struct Response {};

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

template <class T, class L, class S, class N>
class Attribute {
public:
    char pad0[0xc];
    IndexedPointerMemberLookup lookup;
    void* GetMemberName(unsigned int index);
};
}

// FUNCTION: 0x0068EDC0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<Response*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int index)
{
    return lookup.GetMemberName(((Stub*)this)->GetAddress_0xC(), index);
}
