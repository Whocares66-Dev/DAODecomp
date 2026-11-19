struct Stub {
    void* GetAddress_0xC();
};

class EffectGUIInfo {};

namespace ECBase {
template <class T>
class ECDynArray {};
}

namespace SmartData {
class IndexedPointerMemberLookup {
public:
    void* GetMemberName(void* array, unsigned int index);
};
class InternalStorage {};
class ObserverNotification {};
class IndexedPointerMemberLookupTag {};

template <class T, class L, class S, class N>
class Attribute {
public:
    void* GetMemberName(unsigned int key);
};
}

// FUNCTION: 0x006AF1A0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<EffectGUIInfo*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    return ((SmartData::IndexedPointerMemberLookup*)((char*)this + 0xc))->GetMemberName(((Stub*)this)->GetAddress_0xC(), key);
}
