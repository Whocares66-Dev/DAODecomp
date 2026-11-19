struct Stub {
    void* GetAddress_0xC();
};

class CCWayPoint {};

namespace ECBase {
template <class T>
class ECDynArray {};
}

namespace SmartData {
template <class T>
class IndexedPointerMemberLookup {
public:
    void* GetMemberName(void* array, unsigned int key);
};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    int pad0[3];
    L lookup;
    void* GetMemberName(unsigned int key);
};
}

// FUNCTION: 0x007C3E60
template <>
void* SmartData::Attribute<ECBase::ECDynArray<CCWayPoint*>, SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<CCWayPoint*>>, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    return lookup.GetMemberName(((Stub*)this)->GetAddress_0xC(), key);
}
