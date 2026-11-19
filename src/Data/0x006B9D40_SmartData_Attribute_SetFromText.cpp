namespace SmartData {
class NoMemberLookup {};
class IndexedMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute;
}

namespace std {
template <class T>
class vector {
public:
    void _Tidy();
    ~vector() { _Tidy(); }
    int pad[3];
};
}

struct Stub {
    void* GetAddress_0xC();
};

namespace ECBase {
template <class T>
class ECDynArray {
public:
    ECDynArray(void* other);
    static void Clear(void* release, void* dest);
    std::vector<SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> > items;
    int padExtra;
};
}

namespace SmartData {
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
    virtual void vf54(void* p);
    void SetFromText(void* text);
};
}

// FUNCTION: 0x006B9D40
void SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::SetFromText(void* text)
{
    ECBase::ECDynArray<SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> > tmp(((Stub*)this)->GetAddress_0xC());
    ECBase::ECDynArray<SmartData::Attribute<short, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >::Clear(text, &tmp);
    this->vf54(&tmp);
}
