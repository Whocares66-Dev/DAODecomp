struct Stub {
    void* GetAddress_0xC();
};

namespace ECBase {
class ECDynArray {};
class ConversationLine {};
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
    int pad0[3];
    IndexedPointerMemberLookup lookup;
    void* GetMemberName(unsigned int key);
};
}

// FUNCTION: 0x006EFB10
template <>
void* SmartData::Attribute<ECBase::ECDynArray, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    return lookup.GetMemberName(((Stub*)this)->GetAddress_0xC(), key);
}
