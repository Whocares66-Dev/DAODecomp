namespace Stub_ns {}

struct Stub {
    void* GetAddress_0xC();
};

namespace std {
template<class T> class vector {
public:
    int pad0[4];
    void _Tidy();
    ~vector() { _Tidy(); }
};
}

namespace SmartData {
class NoMemberLookup {};
class IndexedMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
class TlkString {};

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
    void SetFromText(void* text);
};
}

namespace ECBase {
template<class T> class ECDynArray : public std::vector<T> {
public:
    ECDynArray(void* other);
    static void Clear(void* unused, void* array);
};
}

// FUNCTION: 0x006F39D0
template <>
void SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<SmartData::TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>>, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::SetFromText(void* text)
{
    ECBase::ECDynArray<SmartData::Attribute<SmartData::TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>> arr(((Stub*)this)->GetAddress_0xC());
    ECBase::ECDynArray<SmartData::Attribute<SmartData::TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>>::Clear(text, &arr);
    this->Set(&arr);
}
