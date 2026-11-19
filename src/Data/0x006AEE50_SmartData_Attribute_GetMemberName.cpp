struct Stub {
    void* GetAddress_0xC();
};

namespace ECBase {
template <class T>
class ECDynArray {};
class CCreatureAttribute {};
}

namespace SmartData {
template <class T>
class IndexedPointerMemberLookup {
public:
    void* GetMemberName(void* array, unsigned int index);
};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    int pad[3];
    IndexedPointerMemberLookup<T> lookup;
    void* GetMemberName(unsigned int key);
};
}

// FUNCTION: 0x006AEE50
template <>
void* SmartData::Attribute<ECBase::ECDynArray<ECBase::CCreatureAttribute*>, SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<ECBase::CCreatureAttribute*> >, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    return lookup.GetMemberName(((Stub*)this)->GetAddress_0xC(), key);
}
