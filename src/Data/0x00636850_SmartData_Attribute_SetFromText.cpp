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
    virtual void Set(void* value);
    void SetFromText(void* text);
};
}

namespace std {
template <class T>
class vector {
public:
    void _Tidy();
};
}

struct Stub {
    void* GetAddress_0xC();
};

namespace ECBase {
template <class T>
class ECDynArray {
public:
    ECDynArray(void* p);
    static void ClearAndFree(void* text, void* arr);
    ~ECDynArray() {
        ((std::vector<SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>>*)this)->_Tidy();
    }
    int pad[4];
};
}

// FUNCTION: 0x00636850
template <>
void SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>>, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::SetFromText(void* text)
{
    ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>> tmp(((Stub*)this)->GetAddress_0xC());
    ECBase::ECDynArray<SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>>::ClearAndFree(text, &tmp);
    this->Set(&tmp);
}
