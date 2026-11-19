struct Stub {
    void* GetAddress_0xC();
};

class PartyPickerEntry;

namespace ECBase {
template <class T>
class ECDynArray {};
}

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
    void* GetMemberName(unsigned int key);
};
}

// FUNCTION: 0x006323E0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<PartyPickerEntry*>, SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<PartyPickerEntry*> >, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<PartyPickerEntry*> >* lk = (SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<PartyPickerEntry*> >*)((char*)this + 0xc);
    return lk->GetMemberName(((Stub*)this)->GetAddress_0xC(), key);
}
