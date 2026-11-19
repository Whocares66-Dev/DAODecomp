// Candidate for 0x007BAE00 SmartData::Attribute<ECBase::ECDynArray<...>>::SetFromText

namespace std {
template <class T>
class vector {
public:
    vector(const vector& other);
    void _Tidy();
    ~vector() { _Tidy(); }
    int pad[4];
};
}

struct Stub {
    void* GetAddress_0xC();
};

namespace ECBase {
template <class T>
class ECDynArray {
public:
    static void ClearByAssign(void* vector, void* unused);
};
}

namespace SmartData {
class NoMemberLookup {};
class IndexedMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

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
    virtual void Set(void* value);
    void SetFromText(void* text);
};

typedef ECBase::ECDynArray<Attribute<float, NoMemberLookup, InternalStorage, ObserverNotification> > FloatArr;
}

// FUNCTION: 0x007BAE00
template <>
void SmartData::Attribute<SmartData::FloatArr, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::SetFromText(void* text)
{
    void* other = ((Stub*)this)->GetAddress_0xC();
    std::vector<SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> > tmp(*(std::vector<SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >*)other);
    ECBase::ECDynArray<SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> >::ClearByAssign(text, &tmp);
    this->Set(&tmp);
}
