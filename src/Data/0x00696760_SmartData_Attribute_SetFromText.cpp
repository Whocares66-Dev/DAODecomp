namespace std {
class wstring {
public:
    wstring(const wstring& other);
    ~wstring();
    wstring& operator=(const wstring& other);
    wchar_t buf[8];
    int p0, p1, p2;
};
}

namespace ECBase {
class ECString {};
}

namespace SmartData {
class NoMemberLookup {};
class ExternalStorage {};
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
    virtual void vf54(void* v);
    void* Get();
    void SetFromText(void* text);
};
}

// FUNCTION: 0x00696760
template <>
void SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::ExternalStorage, SmartData::ObserverNotification>::SetFromText(void* text)
{
    std::wstring local(*(std::wstring*)this->Get());
    local = *(std::wstring*)text;
    this->vf54(&local);
}
