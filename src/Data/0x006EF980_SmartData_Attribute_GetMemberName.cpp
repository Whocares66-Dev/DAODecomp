class CodexEntry {};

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
class IndexedPointerMemberLookupTag {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    int pad0[3];
    void* GetMemberName(unsigned int key);
};
}

// FUNCTION: 0x006EF980
template <>
void* SmartData::Attribute<ECBase::ECDynArray<CodexEntry*>, SmartData::IndexedPointerMemberLookupTag, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<CodexEntry*> >* lk =
        (SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<CodexEntry*> >*)((char*)this + 0xc);
    return lk->GetMemberName(((Stub*)this)->GetAddress_0xC(), key);
}
