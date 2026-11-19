struct Stub {
    void* GetAddress_0xC();
};

class PlotGroup;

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

template <class T, class L, class S, class N>
class Attribute {
public:
    void* GetMemberName(unsigned int key);
};
}

// FUNCTION: 0x006EEE10
template <>
void* SmartData::Attribute<ECBase::ECDynArray<PlotGroup*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    SmartData::IndexedPointerMemberLookup* lookup = (SmartData::IndexedPointerMemberLookup*)((char*)this + 0xc);
    return lookup->GetMemberName(((Stub*)this)->GetAddress_0xC(), key);
}
