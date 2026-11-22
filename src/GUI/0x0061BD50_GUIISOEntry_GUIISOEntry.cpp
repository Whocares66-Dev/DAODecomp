// Candidate for 0x0061BD50 GUIISOEntry::GUIISOEntry.

// This vtable inherits the out-of-line IAttribute implementations of both slots.
#define HasMember(id) HasMember(id); static const int hasMemberPureSpecifier
#define GetMemberId(name) GetMemberId(name); static const int getMemberIdPureSpecifier
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
#include "Messages/MessageObserver.h"

// The standalone headers also declare private views of the observer bases.
namespace StandaloneReceiver {
#include "Messages/MessageReceiver.h"
}
namespace StandaloneObserver {
#include "Messages/Observer.h"
}
#define vector ObservableVector
#define Observer ObservableObserver
#include "Messages/Observable.h"
#undef Observer
#undef vector

template<> __declspec(noinline) std::basic_string<wchar_t>::basic_string();
template<> __declspec(noinline) std::basic_string<wchar_t>::basic_string(const wchar_t*);
template<> __declspec(noinline) std::basic_string<wchar_t>::~basic_string();
struct MemberNameStorage {
    unsigned int words[sizeof(std::wstring) / sizeof(unsigned int)];
};

inline void* operator new(size_t, MemberNameStorage& storage) throw() {
    return storage.words;
}

class MemberName {
    MemberNameStorage storage;
public:
    explicit __forceinline MemberName(const wchar_t* text) { new (storage) std::wstring(text); }
    __forceinline std::wstring& value() { return *reinterpret_cast<std::wstring*>(storage.words); }
    __forceinline ~MemberName() { value().~basic_string(); }
};
namespace ECBase {
class ECString;
template<class K, class V, class P> class ECHashMap;
template<class K> class ECHashParams;
}

namespace SmartData {
class NoMemberLookup;
class NamedMemberLookup;
class InternalStorage;
class ObserverNotification;

template<class T, class L, class S, class N>
class Attribute : public IAttribute, public Messages::Observable {
public:
    Attribute() {}
    virtual void* FindMember(unsigned int token);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void* GetTextInto(void* outText);
    virtual void* GetText(void* out);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void* other);
    virtual void* GetMemberName(unsigned int key);
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned int key);
    virtual void SetFromText(void* text);
    virtual void* CreateMemberIterator();
    virtual void Set(void* value);
    int pad[12]; // Preserve the original attribute extent after adopting Observable.
};

template<>
class Attribute<ECBase::ECString, NoMemberLookup, InternalStorage, ObserverNotification> : public IAttribute, public Messages::Observable {
public:
    Attribute(const std::wstring& value);
    virtual ~Attribute();
    virtual void* FindMember(unsigned int token);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void* GetTextInto(void* outText);
    virtual void* GetText(void* out);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void* other);
    virtual void* GetMemberName(unsigned int key);
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned int key);
    virtual void SetFromText(void* text);
    virtual void* CreateMemberIterator();
    virtual void Set(void* value);
    int pad[7];
};
}

namespace SmartData {
class SmartObject : public Messages::MessageObserver,
                    public Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    SmartObject();
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}

unsigned int __cdecl Crc32Wide(const wchar_t* data, int length);

class GUIISOEntry : public SmartData::SmartObject {
public:
    GUIISOEntry(void* isoCode, void* name);
    virtual ~GUIISOEntry();
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m58;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> m80;
};

// FUNCTION: 0x0061BD50
GUIISOEntry::GUIISOEntry(void* isoCode, void* name)
    : m58(std::wstring()), m80(std::wstring())
{
    SmartData::IAttribute* base = this;
    {
        MemberName tag(L"ISOCode");
        unsigned int h = Crc32Wide(tag.value().c_str(), tag.value().size());
        base->AddMember(h, &m58);
        base->SetMemberName(&tag.value(), h);
    }
    {
        MemberName tag(L"Name");
        unsigned int h = Crc32Wide(tag.value().c_str(), tag.value().size());
        base->AddMember(h, &m80);
        base->SetMemberName(&tag.value(), h);
    }
    m58.Set(isoCode);
    m80.Set(name);
}


