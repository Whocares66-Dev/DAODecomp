class AbilityGUIInfo;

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
    void* GetMemberName(unsigned int index);
};
}

// FUNCTION: 0x0062B8C0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<AbilityGUIInfo*>, SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<AbilityGUIInfo*>>, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int index)
{
    SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<AbilityGUIInfo*>>* lookup =
        (SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<AbilityGUIInfo*>>*)((char*)this + 0xc);
    return lookup->GetMemberName(((Stub*)this)->GetAddress_0xC(), index);
}
