struct Stub {
    void* GetAddress_0xC();
};

namespace ECBase {
class GUIISOEntry {};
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
    void* GetMemberName(unsigned int key);
};
}

// FUNCTION: 0x0061C210
template <>
void* SmartData::Attribute<ECBase::ECDynArray<ECBase::GUIISOEntry*>, SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<ECBase::GUIISOEntry*> >, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<ECBase::GUIISOEntry*> >* lookup =
        (SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<ECBase::GUIISOEntry*> >*)((char*)this + 0xc);
    return lookup->GetMemberName(((Stub*)this)->GetAddress_0xC(), key);
}
