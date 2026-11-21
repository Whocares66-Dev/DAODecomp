namespace std {
class wstring {
public:
    wstring();
    ~wstring();
    int unk0;
    wchar_t buf[8];
    unsigned length;
    unsigned capacity;
};
}
namespace ECBase { class ECString : public std::wstring {}; }
namespace String { void FromFloat(float* value, ECBase::ECString* textOut); }
namespace SmartData {
class NoMemberLookup {};
class CustomStorage { public: virtual float vf00(); };
class ObserverNotification {};
template<class T, class L, class S, class N>
class Attribute {
public:
    char pad0[0xc];
    CustomStorage* storage;
    T Get();
    ECBase::ECString GetText();
};
}
// FUNCTION: 0x0073B370
template<> ECBase::ECString SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::CustomStorage, SmartData::ObserverNotification>::GetText()
{
    ECBase::ECString text;
    float value = Get();
    String::FromFloat(&value, &text);
    return text;
}
