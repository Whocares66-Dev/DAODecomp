class CCCreature {};

namespace ECBase {
template <class T> class ECDynArray {};
}

namespace SmartData {
template <class A>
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
    IndexedPointerMemberLookup<ECBase::ECDynArray<CCCreature*> > lookup;
    void* GetMemberName(unsigned int key);
};
}

struct Stub {
    void* GetAddress_0xC();
};

// FUNCTION: 0x00631C30
template <>
void* SmartData::Attribute<ECBase::ECDynArray<CCCreature*>, SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<CCCreature*> >, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    return lookup.GetMemberName(((Stub*)this)->GetAddress_0xC(), key);
}
