namespace ECBase {
template <class T>
class ECDynArray {};
}

class PRCOffer;

struct Stub {
    void* GetAddress_0xC();
};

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
    int pad0[3];
    IndexedPointerMemberLookup<T> lookup;
    void* GetMemberName(unsigned int key);
};
}

// FUNCTION: 0x004ABCC0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<PRCOffer*>, SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<PRCOffer*>>, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    return lookup.GetMemberName(((Stub*)this)->GetAddress_0xC(), key);
}
