namespace ECBase {
template <class T>
class ECDynArray {};
}

class Tutorial;

namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class K>
class IndexedPointerMemberLookup {
public:
    void* GetMemberName(void* array, unsigned int index);
};

template <class T, class L, class S, class N>
class Attribute {
public:
    void* GetMemberName(unsigned int index);
    int pad0[3];
    IndexedPointerMemberLookup<ECBase::ECDynArray<Tutorial*> > lookup;
};
}

struct Stub {
    void* GetAddress_0xC();
};

// FUNCTION: 0x00693820
template <>
void* SmartData::Attribute<ECBase::ECDynArray<Tutorial*>, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetMemberName(unsigned int index)
{
    return lookup.GetMemberName(((Stub*)this)->GetAddress_0xC(), index);
}
