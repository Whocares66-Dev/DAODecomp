namespace ECBase {
class SaveFileInfo;
template <class T>
class ECDynArray {};
}

struct Stub {
    void* GetAddress_0xC();
};

namespace SmartData {
class NoMemberLookup {};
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

// FUNCTION: 0x006CD8F0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<ECBase::SaveFileInfo*>, SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<ECBase::SaveFileInfo*>>, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    return ((IndexedPointerMemberLookup<ECBase::ECDynArray<ECBase::SaveFileInfo*>>*)((char*)this + 0xc))->GetMemberName(((Stub*)this)->GetAddress_0xC(), key);
}
