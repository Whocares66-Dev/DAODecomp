namespace std {
template <class T>
class vector {
public:
    void _Tidy();
    int pad[3];
};
}

struct Stub {
    void* GetAddress_0xC();
};

class AbilityInstance;

namespace SmartData {
class PointerMemberLookup {};
class IndexedMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template <class T, class L, class S, class N>
class Attribute {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54(void* v);
    void SetFromText(void* text);
};
}

namespace ECBase {
template <class T>
class ECDynArray {
public:
    ECDynArray(void* other);
    ~ECDynArray() { ((std::vector<int>*)this)->_Tidy(); }
    static void ClearAndFree(void* self, void* arr);
    int pad[4];
};
}

// FUNCTION: 0x0062E3D0
template <>
void SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<AbilityInstance*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>>, SmartData::IndexedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::SetFromText(void* text)
{
    ECBase::ECDynArray<int> tmp(((Stub*)this)->GetAddress_0xC());
    ECBase::ECDynArray<int>::ClearAndFree(text, &tmp);
    this->vf54(&tmp);
}
