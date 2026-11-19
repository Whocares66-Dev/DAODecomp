class Alert;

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
    int unk00[3];
    IndexedPointerMemberLookup<T> lookup;
    void* GetMemberName(unsigned int key);
};
}

struct Stub {
    void* GetAddress_0xC();
};

// FUNCTION: 0x006288C0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<Alert*>, SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<Alert*> >, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    return lookup.GetMemberName(((Stub*)this)->GetAddress_0xC(), key);
}
