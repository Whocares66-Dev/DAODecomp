#include <sstream>
#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
#include "Messages/IObservable.h"  // verified class header (tools/adopt.py)
namespace std {
template<> basic_string<wchar_t>::basic_string();
}

namespace ECBase {
class ECString : public std::wstring {
public:
    void Assign(const wchar_t*);
};
}

namespace Messages {

class Observable : public IObservable {
    void* observers;
};
}

namespace SmartData {
void ConvertBoolToString(const unsigned char* value, ECBase::ECString* outString)
{
    std::wstringstream stream;
    stream << static_cast<long>(*value);
    outString->Assign(stream.str().c_str());
}



template<class T> class NoMemberLookup {};
template<class T> class InternalStorage {
protected:
    T value;
};
class ObserverNotification : public Messages::Observable {};

template<class T, template<class> class L, template<class> class S, class N>
class Attribute : public IAttribute, public L<T>, public S<T>, public N {
public:
    T Get() const;
    virtual ECBase::ECString GetText() const;
};
}

template<>
unsigned char SmartData::Attribute<unsigned char, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Get() const
{
    return this->value;
}

// FUNCTION: 0x0073B270
template<>
ECBase::ECString SmartData::Attribute<unsigned char, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetText() const
{
    ECBase::ECString text;
    unsigned char value = Get();
    SmartData::ConvertBoolToString(&value, &text);
    return text;
}
