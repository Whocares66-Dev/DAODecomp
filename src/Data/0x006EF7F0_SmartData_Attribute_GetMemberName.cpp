struct Stub {
    void* GetAddress_0xC();
};

class ChanterEntry;

namespace ECBase {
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

// FUNCTION: 0x006EF7F0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<ChanterEntry*>, SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<ChanterEntry*> >, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    return ((SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<ChanterEntry*> >*)((char*)this + 0xc))->GetMemberName(((Stub*)this)->GetAddress_0xC(), key);
}
