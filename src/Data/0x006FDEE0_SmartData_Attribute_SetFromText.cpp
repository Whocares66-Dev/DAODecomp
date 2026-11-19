namespace std {
template <class T>
class vector {
public:
    vector(void* other);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int pad[4];
};
}

struct Stub {
    void* GetAddress_0xC();
};

namespace ECBase {
template <class T>
class ECDynArray {};
}

namespace GUI {
class HighlightInfo {};
void __cdecl ResetDynArray(int unused, void* array);
}

namespace SmartData {
class IndexedPointerMemberLookup {};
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
    virtual void* Set(void* value);
    void SetFromText(void* text);
};
}

// FUNCTION: 0x006FDEE0
template <>
void SmartData::Attribute<ECBase::ECDynArray<GUI::HighlightInfo*>, SmartData::IndexedPointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::SetFromText(void* text)
{
    std::vector<unsigned int> local((void*)((Stub*)this)->GetAddress_0xC());
    GUI::ResetDynArray((int)text, &local);
    this->Set(&local);
}
