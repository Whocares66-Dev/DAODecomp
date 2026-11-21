#include <sstream>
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

class Convert {
public:
    static void Uint16ToString(unsigned short* value, ECBase::ECString* outString);
};

void Convert::Uint16ToString(unsigned short* value, ECBase::ECString* outString) {
    std::wstringstream ss;
    ss << *value;
    outString->Assign(ss.str().c_str());
}

namespace SmartData {
class IAttribute {
public:
    virtual void FindMember();
    virtual ~IAttribute();
    virtual void vf08();
    virtual void AddMember();
    virtual void RemoveMember();
    virtual void vf14();
    virtual void vf18();
    virtual void GetMemberName();
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(const ECBase::ECString&);
    virtual ECBase::ECString& GetTextInto(ECBase::ECString&);
    virtual ECBase::ECString GetText() const;
};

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
unsigned short SmartData::Attribute<unsigned short, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::Get() const
{
    return this->value;
}

// FUNCTION: 0x006F5C90
template<>
ECBase::ECString SmartData::Attribute<unsigned short, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetText() const
{
    ECBase::ECString text;
    unsigned short value = Get();
    Convert::Uint16ToString(&value, &text);
    return text;
}
