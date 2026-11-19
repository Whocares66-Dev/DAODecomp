struct Stub {
    void* GetAddress_0xC();
};

namespace ECBase {
class ModuleInfo;
template <class T>
class ECDynArray {};
}

class ModuleInfo;

namespace SmartData {
class IndexedPointerMemberLookup {
public:
    void* GetMemberName(void* container, unsigned int index);
};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    void* GetMemberName(unsigned int index);
};
}

// FUNCTION: 0x005D84A0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<ModuleInfo*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int index)
{
    SmartData::IndexedPointerMemberLookup* lookup = (SmartData::IndexedPointerMemberLookup*)((char*)this + 0xc);
    return lookup->GetMemberName(((Stub*)this)->GetAddress_0xC(), index);
}
