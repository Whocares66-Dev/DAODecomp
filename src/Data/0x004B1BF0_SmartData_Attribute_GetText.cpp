#include <sstream>

namespace std {
template<> basic_string<wchar_t>::basic_string();
}

namespace ECBase {
class ECString : public std::wstring {
public:
    ECString* Assign(const wchar_t*);
};
}

class String {
public:
    static void IntToText(const int& value, ECBase::ECString& text);
};

void FormatUIntToWString(const int& value, ECBase::ECString& text)
{
    std::wstringstream stream;
    stream << static_cast<long>(value);
    text.Assign(stream.str().c_str());
}

namespace SmartData {
class NoMemberLookup {};
class InternalStorage {};
class ObserverNotification {};

template<class T, class Lookup, class Storage, class Notification>
class Attribute {
public:
    virtual void* FindMember(unsigned int token);
    virtual ~Attribute();
    virtual int HasMember(unsigned int id);
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned int key);
    virtual unsigned int GetMemberId(void* name);
    virtual void* GetMemberName(unsigned int key);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void* text);
    virtual void* GetTextInto(void* outText);
    virtual ECBase::ECString GetText();
    __declspec(noinline) T Get() const { return value; }
    int unk4, unk8;
    T value;
};
}

// FUNCTION: 0x004B1BF0
template<>
ECBase::ECString SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>::GetText()
{
    ECBase::ECString text;
    FormatUIntToWString(Get(), text);
    return text;
}

