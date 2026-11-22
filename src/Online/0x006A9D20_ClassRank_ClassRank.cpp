#include <string>
namespace std {
template<> basic_string<wchar_t>::basic_string(const wchar_t*);
template<> basic_string<wchar_t>::~basic_string();
}

// The member table inherits the game's concrete implementations of these slots.
#define HasMember(args) HasMember(args); static const int hasMemberPureSpecifier
#define GetMemberId(args) GetMemberId(args); static const int getMemberIdPureSpecifier
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
#include "Messages/MessageObserver.h"

// The standalone headers describe alternate views of the message base classes.
namespace StandaloneMessageHeaders {
#include "Messages/Observer.h"
#include "Messages/MessageReceiver.h"
#include "Messages/IObservable.h"
}

#define Observer ObservableObserver
#define std ObservableContainers
#include "Messages/Observable.h"
#undef std
#undef Observer
inline void* operator new(size_t, void** storage, int) { return storage; }

// Pointer-aligned storage keeps the original stack protection behavior.
namespace {
class MemberName {
public:
    __forceinline MemberName(const wchar_t* text) { new (storage, 0) std::wstring(text); }
    ~MemberName() { value().~basic_string(); }
    std::wstring& value() { return *reinterpret_cast<std::wstring*>(storage); }
private:
    void* storage[sizeof(std::wstring) / sizeof(void*)];
};
}
unsigned int Crc32Wide(void* data, int length);

namespace ECBase {
template<class T> struct ECHashParams;
template<class K, class V, class P> class ECHashMap;
}

namespace SmartData {
struct NoMemberLookup {};
struct NamedMemberLookup {};
struct InternalStorage {};
class ObserverNotification : public Messages::Observable {};

template<class T, class Lookup, class Storage, class Notification>
class Attribute : public IAttribute, public Notification {
public:
    virtual void* FindMember(unsigned int key);
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned int key);
    virtual void* CreateMemberIterator();
    virtual void* GetMemberName(unsigned int key);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void* text);
    virtual void* GetTextInto(void* text);
    virtual void* GetText(void* text);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void* other);
    int unkC[12];
};

template<>
class Attribute<unsigned int, NoMemberLookup, InternalStorage, ObserverNotification>
    : public IAttribute, public ObserverNotification {
public:
    Attribute(const unsigned int& value) throw();
    ~Attribute();
    virtual void* FindMember(unsigned int key);
    virtual int HasMember(unsigned int key);
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned int key);
    virtual unsigned int GetMemberId(void* name);
    virtual void* GetMemberName(unsigned int key);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void* text);
    virtual void* GetTextInto(void* text);
    virtual void* GetText(void* text);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void* other);
    unsigned int value;
};

typedef ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> > MemberMap;
typedef Attribute<MemberMap, NamedMemberLookup, InternalStorage, ObserverNotification> MemberTable;
typedef Attribute<unsigned int, NoMemberLookup, InternalStorage, ObserverNotification> UIntAttribute;

class SmartObject : public Messages::MessageObserver, public MemberTable {
public:
    SmartObject();
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}

class ClassRank : public SmartData::SmartObject {
public:
    ClassRank();
    virtual ~ClassRank();

    SmartData::UIntAttribute classId;
    SmartData::UIntAttribute rank;
};

// FUNCTION: 0x006A9D20
ClassRank::ClassRank() : classId(0u), rank(0u)
{
    {
        MemberName name(L"ClassID");
        void* data = const_cast<wchar_t*>(name.value().c_str());
        unsigned int key = Crc32Wide(data, name.value().size());
        static_cast<SmartData::MemberTable*>(this)->AddMember(key, &classId);
        static_cast<SmartData::MemberTable*>(this)->SetMemberName(&name.value(), key);
    }
    {
        MemberName name(L"Rank");
        void* data = const_cast<wchar_t*>(name.value().c_str());
        unsigned int key = Crc32Wide(data, name.value().size());
        static_cast<SmartData::MemberTable*>(this)->AddMember(key, &rank);
        static_cast<SmartData::MemberTable*>(this)->SetMemberName(&name.value(), key);
    }
}
