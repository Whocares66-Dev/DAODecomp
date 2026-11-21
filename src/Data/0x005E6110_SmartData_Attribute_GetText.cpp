#include <sstream>
namespace std { template<> basic_string<wchar_t>::basic_string(); }

namespace ECBase {
class ECString : public std::wstring { public: void Assign(const wchar_t*); };
}

namespace String {
void FromFloat(const float& value, ECBase::ECString& text)
{
    std::wstringstream stream;
    stream << value;
    text.Assign(stream.str().c_str());
}
}

namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template<class T, class Lookup, class Storage, class Notification>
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
    __declspec(noinline) T Get() const { return storedValue; }
    int unk4, unk8;
    T storedValue;
    virtual ECBase::ECString GetText() const;
};
}

// FUNCTION: 0x005E6110
template<>
ECBase::ECString SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetText() const
{
    ECBase::ECString text;
    const float value = Get();
    String::FromFloat(value, text);
    return text;
}
