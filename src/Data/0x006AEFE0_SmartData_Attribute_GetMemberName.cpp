struct Stub {
    void* GetAddress_0xC();
};

namespace ECBase {
template <class T>
class ECDynArray {};
}

class ClassRank {};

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
    int pad0[3];
    IndexedPointerMemberLookup<T> lookup;
};
}

// FUNCTION: 0x006AEFE0
template <>
void* SmartData::Attribute<ECBase::ECDynArray<ClassRank*>, SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<ClassRank*> >, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    return lookup.GetMemberName(((Stub*)this)->GetAddress_0xC(), key);
}
