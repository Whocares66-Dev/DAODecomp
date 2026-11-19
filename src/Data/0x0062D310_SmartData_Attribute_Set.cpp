namespace ECBase {
template <class T>
class ECDynArray {
public:
    bool operator!=(void* other);
    void* operator=(void* other);
};
}

struct Stub {
    void TailCallVirtual_0xC(void* p);
};

class AbilityInstance;

namespace SmartData {
class PointerMemberLookup {};
class IndexedMemberLookup {};
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    int unk00;
    int unk04;
    int unk08;
    void* Set(void* value);
};
}

// FUNCTION: 0x0062D310
template <>
void* SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<AbilityInstance*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>>, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Set(void* newArray)
{
    if (((ECBase::ECDynArray<int>*)((char*)this + 0xc))->operator!=(newArray))
    {
        ((ECBase::ECDynArray<AbilityInstance*>*)((char*)this + 0xc))->operator=(newArray);
        ((Stub*)((char*)this + 4))->TailCallVirtual_0xC(this);
    }
    return this;
}
