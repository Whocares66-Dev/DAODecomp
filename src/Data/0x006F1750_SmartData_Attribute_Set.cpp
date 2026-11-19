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

namespace SmartData {
class TlkString {};
class NoMemberLookup {};
class IndexedMemberLookup {};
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

// FUNCTION: 0x006F1750
template <>
void* SmartData::Attribute<SmartData::TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Set(void* value)
{
    if (((ECBase::ECDynArray<int>*)((char*)this + 0xc))->operator!=(value))
    {
        ((ECBase::ECDynArray<int>*)((char*)this + 0xc))->operator=(value);
        ((Stub*)((char*)this + 4))->TailCallVirtual_0xC(this);
    }
    return this;
}
