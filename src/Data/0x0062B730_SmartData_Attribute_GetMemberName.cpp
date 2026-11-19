class AbilityInstance;

namespace ECBase {
template <class T>
class ECDynArray {};
}

struct Stub {
    void* GetAddress_0xC();
};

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
    char pad0[0xc];
    IndexedPointerMemberLookup<T> lookup;
    void* GetMemberName(unsigned int index);
};
}

// FUNCTION: 0x0062B730
template <>
void* SmartData::Attribute<ECBase::ECDynArray<AbilityInstance*>, SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<AbilityInstance*> >, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int index)
{
    return lookup.GetMemberName(((Stub*)this)->GetAddress_0xC(), index);
}
