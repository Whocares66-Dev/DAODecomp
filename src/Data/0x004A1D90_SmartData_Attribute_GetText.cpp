#include <sstream>

namespace std { template<> basic_string<wchar_t>::basic_string(); }

namespace ECBase {
class ECString : public std::wstring {
public:
    void Assign(const wchar_t* text);
};
}

namespace SmartData {
template<class T> class NoMemberLookup;
template<class T> class InternalStorage;
class ObserverNotification {};
template<class T> void ValueToString(T*, ECBase::ECString*);

template<> void ValueToString<short>(short* value, ECBase::ECString* result)
{
    std::wstringstream stream;
    stream << *value;
    result->Assign(stream.str().c_str());
}

template<class T, template<class> class L, template<class> class S, class N>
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
    virtual ECBase::ECString GetText();
    __declspec(noinline) T Get() const { return value; }
    int unk4, unk8;
    T value;
};
typedef Attribute<short, NoMemberLookup, InternalStorage, ObserverNotification> ShortAttribute;
}
// FUNCTION: 0x004A1D90
template<>
ECBase::ECString SmartData::ShortAttribute::GetText()
{
    ECBase::ECString result;
    short value = Get();
    ValueToString(&value, &result);
    return result;
}
