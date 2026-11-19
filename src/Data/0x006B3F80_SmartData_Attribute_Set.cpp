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

namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
class IndexedMemberLookup {};

template <class T, class L, class S, class N>
class Attribute;
}

namespace ECBase {
template <class T>
class ECDynArray {
public:
    bool operator!=(void* other);
    void* operator=(void* other);
};
}

namespace SmartData {
template <class T, class L, class S, class N>
class Attribute {
public:
    int unk00;
    int unk04;
    int unk08;
    ECBase::ECDynArray<Attribute<short, NoMemberLookup, InternalStorage, ObserverNotification> > arr;
    void* Set(void* value);
};
}

// FUNCTION: 0x006B3F80
template <>
void* SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Set(void* value)
{
    if (((ECBase::ECDynArray<Attribute<short, NoMemberLookup, InternalStorage, ObserverNotification> >*)((char*)this + 0xc))->operator!=(value))
    {
        ((ECBase::ECDynArray<Attribute<short, NoMemberLookup, InternalStorage, ObserverNotification> >*)((char*)this + 0xc))->operator=(value);
        ((Stub*)((char*)this + 4))->TailCallVirtual_0xC(this);
    }
    return this;
}
