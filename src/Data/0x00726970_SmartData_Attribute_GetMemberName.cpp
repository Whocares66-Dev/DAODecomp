namespace ECBase {
template <class T> class ECDynArray {};
}

namespace GUI {
class Recipe {};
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
    void* GetMemberName(unsigned int key);
    char pad0[0xc];
    IndexedPointerMemberLookup<T> lookup;
};
}

// FUNCTION: 0x00726970
template <>
void* SmartData::Attribute<ECBase::ECDynArray<GUI::Recipe*>, SmartData::IndexedPointerMemberLookup<ECBase::ECDynArray<GUI::Recipe*> >, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int key)
{
    return lookup.GetMemberName(((Stub*)this)->GetAddress_0xC(), key);
}
