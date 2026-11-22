// Candidate for 0x006ECFE0 ConversationLine::ConversationLine. Check: python tools/daocheck.py <this file>

// The message headers contain overlapping declarations from different reconstructions.
// Keep the complete MessageObserver hierarchy and the complete Observable interface.
#include <string>
// Both defaults are defined in src/Data/IAttribute.cpp and inherited by this table.
// Capture the header's pure specifiers on constants to retain its signatures and slots.
#define HasMember(args) HasMember(args); static const int hasMemberPureSpecifier
#define GetMemberId(args) GetMemberId(args); static const int getMemberIdPureSpecifier
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
#include "Messages/MessageObserver.h"

namespace ReceiverHeader {
#include "Messages/MessageReceiver.h"
}
namespace ObserverHeader {
#include "Messages/Observer.h"
}

#define Observer ObservableObserver
#define std ObservableContainers
#include "Messages/Observable.h"
#undef std
#undef Observer

namespace std {
template<> basic_string<wchar_t>::basic_string(const wchar_t*);
template<> basic_string<wchar_t>::~basic_string();
}

// The original stack frame holds an aligned string without a separate buffer cookie.
struct StringStorage { unsigned int words[sizeof(std::wstring) / sizeof(unsigned int)]; };
inline void* operator new(size_t, StringStorage& storage) throw() { return &storage; }
class LocalName {
    StringStorage storage;
public:
    __forceinline LocalName(const wchar_t* text) { new (storage) std::wstring(text); }
    __forceinline std::wstring& value() { return *reinterpret_cast<std::wstring*>(&storage); }
    __forceinline ~LocalName() { value().~basic_string(); }
};

unsigned int Crc32Wide(const void* data, int length);

namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};
class ObserverNotification : public Messages::Observable { public: virtual ~ObserverNotification(); };

struct NamedMemberLookup {};

}
namespace ECBase {
template<class T> struct ECHashParams {};
template<class K, class V, class P> struct ECHashMap {};
}
namespace SmartData {
template <class T, class A, class B, class C> class Attribute;
template <> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute, public ObserverNotification {
public:
    virtual void* FindMember(unsigned int token);
    virtual ~Attribute();
    virtual void* GetMemberName(unsigned int key);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void* text);
    virtual void* GetTextInto(void* outText);
    virtual void* GetText(void* out);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void* other);
    virtual void* CreateMemberIterator();
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned int key);
};
typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> AttrBaseA;

template <class T, class A, class B, class C>
class Attribute {
public:
    int pad[4];
    Attribute(const T& value) throw();
    ~Attribute();
};

class SmartObject : public Messages::MessageObserver, public AttrBaseA {
public:
    SmartObject();
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void* GetOwner();
    virtual ~SmartObject();
};
}

class ConversationLine : public SmartData::SmartObject {
public:
    char pad0[0x58 - sizeof(SmartData::SmartObject)];
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr58;
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr68;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr78;
    ConversationLine(unsigned int speaker_name_strref, unsigned int line_strref);
    virtual ~ConversationLine();
};

// FUNCTION: 0x006ECFE0

ConversationLine::ConversationLine(unsigned int speaker_name_strref, unsigned int line_strref)
    : attr58(speaker_name_strref), attr68(line_strref), attr78(*(bool*)&speaker_name_strref = false)
{
    {
        LocalName name(L"Speaker");
        const wchar_t* p = name.value().data();
        unsigned int key = Crc32Wide(p, name.value().size());
        SmartData::AttrBaseA* ab = this;
        ab->AddMember(key, &attr58);
        ab->SetMemberName(&name.value(), key);
    }
    {
        LocalName name(L"Line");
        const wchar_t* p = name.value().data();
        unsigned int key = Crc32Wide(p, name.value().size());
        SmartData::AttrBaseA* ab = this;
        ab->AddMember(key, &attr68);
        ab->SetMemberName(&name.value(), key);
    }
    {
        LocalName name(L"Player");
        const wchar_t* p = name.value().data();
        unsigned int key = Crc32Wide(p, name.value().size());
        SmartData::AttrBaseA* ab = this;
        ab->AddMember(key, &attr78);
        ab->SetMemberName(&name.value(), key);
    }
}
