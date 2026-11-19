namespace std {
class wstring {
public:
    wstring& operator=(const wstring& other);
    int pad[7];
};
}

struct Stub {
    void TailCallVirtual_0xC(void* p);
};

namespace ECBase {
template <class T>
class ECDynArray {
public:
    bool operator!=(void* other);
    void* operator=(void* other);
};
}

namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
class IndexedMemberLookup {};

template <class T, class L, class S, class N>
class Attribute {
public:
    int unk00;
    int unk04;
    int unk08;
    void* Set(void* value);
};
}

class AttrInt_ {};

// FUNCTION: 0x005E4020
template <>
void* SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Set(void* value)
{
    if (((ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >*)((char*)this + 0xc))->operator!=(value))
    {
        ((ECBase::ECDynArray<SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >*)((char*)this + 0xc))->operator=(value);
        ((Stub*)((char*)this + 4))->TailCallVirtual_0xC(this);
    }
    return this;
}
