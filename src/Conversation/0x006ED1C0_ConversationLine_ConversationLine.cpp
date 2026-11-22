// Candidate for 0x006ED1C0 ConversationLine::ConversationLine.

// This vtable uses the out-of-line IAttribute defaults for these two slots.
// Keep their header signatures and capture each pure specifier in a constant.
#include <hash_map>
#define HasMember(id) HasMember(id); static const int HasMemberPureSpecifier
#define GetMemberId(name) GetMemberId(name); static const int GetMemberIdPureSpecifier
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
#include "Messages/MessageObserver.h"

// The individual headers also describe the supporting classes of each base.
// Scope those overlapping declarations to the header that uses them.
namespace ReceiverDeclarations {
#include "Messages/MessageReceiver.h"
}
namespace ObserverDeclarations {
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
unsigned int Crc32Wide(void* data, int length);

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
    virtual void* CreateMemberIterator();
    virtual void* GetMemberName(unsigned int key);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void* text);
    virtual void* GetTextInto(void* outText);
    virtual void* GetText(void* out);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void* other);
    virtual ~Attribute();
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


typedef SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrU;
typedef SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> AttrB;

__forceinline const bool& MakeTrueRef(unsigned int& v)
{
    *(bool*)&v = true;
    return *(bool*)&v;
}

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
class ConversationLine : public SmartData::SmartObject {
public:
    ConversationLine(unsigned int line_strref);
    char pad0[0x58 - sizeof(SmartData::SmartObject)];
    AttrU attr58;
    AttrU attr68;
    AttrB attr78;
    virtual ~ConversationLine();
};

// FUNCTION: 0x006ED1C0
ConversationLine::ConversationLine(unsigned int line_strref)
    : SmartData::SmartObject(), attr58(0u), attr68(line_strref), attr78(MakeTrueRef(line_strref))
{
    SmartData::AttrBaseA* ab = this;
    {
        MemberName name(L"Speaker");
        void* p = const_cast<wchar_t*>(name.value().data());
        unsigned int key = Crc32Wide(p, name.value().size());
        ab->AddMember(key, &attr58);
        ab->SetMemberName(&name.value(), key);
    }
    {
        MemberName name(L"Line");
        void* p = const_cast<wchar_t*>(name.value().data());
        unsigned int key = Crc32Wide(p, name.value().size());
        ab->AddMember(key, &attr68);
        ab->SetMemberName(&name.value(), key);
    }
    {
        MemberName name(L"Player");
        void* p = const_cast<wchar_t*>(name.value().data());
        unsigned int key = Crc32Wide(p, name.value().size());
        ab->AddMember(key, &attr78);
        ab->SetMemberName(&name.value(), key);
    }
}

