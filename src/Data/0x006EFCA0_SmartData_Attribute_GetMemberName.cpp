namespace ECBase {
template <class T>
class ECDynArray {};
}

class CCObject {};

struct Stub {
    void* GetAddress_0xC();
};

namespace SmartData {
class InternalStorage {};
class ObserverNotification {};

template <class K>
class IndexedPointerMemberLookup {
public:
    void* GetMemberName(void* array, unsigned int index);
};

template <class T, class L, class S, class N>
class Attribute {
public:
    int unk00[3];
    IndexedPointerMemberLookup<ECBase::ECDynArray<CCObject*> > lookup;
    void* GetMemberName(unsigned int key);
};
}

// FUNCTION: 0x006EFCA0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<CCObject*>, SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<CCObject*> >, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    return lookup.GetMemberName(((Stub*)this)->GetAddress_0xC(), key);
}
