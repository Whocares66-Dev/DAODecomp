namespace std {
class wstring {
public:
    wstring();
    wstring(const wstring& other);
    ~wstring();
    wstring& operator=(const wstring& other);
    wchar_t* ptr;
    wchar_t buf[8];
    int size;
    int cap;
};
}

struct Stub {
    void* GetAddress_0xC();
};

class TlkString {};
namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
}

class LocString {
public:
    void SetText(const wchar_t* text);
    unsigned char resolved;
    int stringId;
    std::wstring text;
    unsigned char tlkFlag;
    unsigned char hasText;
    unsigned char isLiteral;
};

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
    virtual void vf54(void* v);
    void SetFromText(void* text);
};
}

// FUNCTION: 0x005DDD70
template <>
void SmartData::Attribute<TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::SetFromText(void* text)
{
    unsigned char* src = (unsigned char*)((Stub*)this)->GetAddress_0xC();
    LocString local = { src[0], *(int*)(src + 4), *(std::wstring*)(src + 8), src[0x24], src[0x25], src[0x26] };
    local.SetText((const wchar_t*)text);
    this->vf54(&local);
}
