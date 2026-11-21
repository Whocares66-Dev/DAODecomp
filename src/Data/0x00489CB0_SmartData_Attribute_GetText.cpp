#include <sstream>
#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)

namespace std {
template<> basic_string<wchar_t>::basic_string();
}

namespace ECBase {
class ECString : public std::wstring {
public:
    void Assign(const wchar_t* s);
};
}

void __cdecl FormatBoolToWString(const bool& value, ECBase::ECString& out)
{
    std::wstringstream stream;
    stream << static_cast<long>(value);
    out.Assign(stream.str().c_str());
}

namespace SmartData {


template<class T> class NoMemberLookup;
template<class T> class InternalStorage;
class ObserverNotification;

template<class T, template<class> class L, template<class> class S, class N>
class Attribute : public IAttribute {
public:
    __declspec(noinline) T Get() const { return value; }
    virtual ECBase::ECString GetText();

private:
    int unk4, unk8;
    T value;
};
}

// FUNCTION: 0x00489CB0
template<>
ECBase::ECString SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetText()
{
    ECBase::ECString result;
    FormatBoolToWString(Get(), result);
    return result;
}
