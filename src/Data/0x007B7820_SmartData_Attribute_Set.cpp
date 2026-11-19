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
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
class IndexedMemberLookup {};

template <class T, class L, class S, class N>
class Attribute {
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf0A();
    virtual void vf0B();
    virtual void vf0C();
    virtual void vf0D();
    virtual void vf0E();
    virtual void vf0F();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void* Set(void* value);
    char pad4[4];
    ECBase::ECDynArray<Attribute<float, NoMemberLookup, InternalStorage, ObserverNotification> > arr;
};
}

// FUNCTION: 0x007B7820
template <>
void* SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Set(void* value)
{
    if (((ECBase::ECDynArray<Attribute<float, NoMemberLookup, InternalStorage, ObserverNotification> >*)((char*)this + 0xc))->operator!=(value))
    {
        ((ECBase::ECDynArray<Attribute<float, NoMemberLookup, InternalStorage, ObserverNotification> >*)((char*)this + 0xc))->operator=(value);
        ((Stub*)((char*)this + 4))->TailCallVirtual_0xC(this);
    }
    return this;
}
