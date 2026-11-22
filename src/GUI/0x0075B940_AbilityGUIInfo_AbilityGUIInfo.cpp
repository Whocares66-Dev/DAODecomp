// Candidate for 0x0075B940 AbilityGUIInfo::AbilityGUIInfo. Check: python tools/daocheck.py <this file>

// Delay the wide string specialization until the recovered dependencies are read.
#define wstring NativeWString
// The recovered headers embed distinct versions of their dependencies.
#define Messages ReceiverDeclarations
#include "Messages/MessageReceiver.h"
#undef Messages
#include "Messages/MessageObserver.h"
// These slots have concrete inherited implementations in this build.
#define HasMember(id) HasMember(id); static const int hasMemberPureSpecifier
#define GetMemberId(name) GetMemberId(name); static const int getMemberIdPureSpecifier
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
#define Messages ObserverDeclarations
#define std ObserverContainers
#include "Messages/Observer.h"
#undef std
#undef Messages
#define Observer ObservableObserver
#define std ObservableContainers
#include "Messages/Observable.h"
#undef std
#undef Observer
#include <string>
#undef wstring
namespace std {
template<> class basic_string<wchar_t, char_traits<wchar_t>, allocator<wchar_t> > {
public:
    basic_string(const wchar_t*);
    ~basic_string();
    int allocatorPad;
    wchar_t* ptr;
    int inlinePad[3];
    unsigned length;
    unsigned capacity;
    __forceinline const wchar_t* c_str() const {
        const wchar_t* p;
        if (capacity >= 8) p = ptr;
        else p = (const wchar_t*)&ptr;
        return p;
    }
    __forceinline unsigned size() const { return length; }
};
typedef basic_string<wchar_t, char_traits<wchar_t>, allocator<wchar_t> > wstring;
}

unsigned int Crc32Wide(void* data, int length);

namespace SmartData {
struct NoMemberLookup {};
struct PointerMemberLookup {};
struct NamedMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};

template<class T, class Lookup, class Storage, class Notify>
class Attribute {
public:
    Attribute() {}
    Attribute(const T& init) throw();
    ~Attribute();
    int pad[4];
};
}

namespace ECBase {
template<class K, class V, class P> struct ECHashMap { int pad[4]; };
template<class K> struct ECHashParams {};
}

class AbilityInstance;
class Ability;

namespace SmartData {

template<>
class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute, public Messages::Observable {
public:
    Attribute() {}
    Attribute(int* init);
    virtual void* FindMember(unsigned int token);
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned int key);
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
    ~Attribute();
    int pad[3];
};
}

namespace SmartData {
class SmartObject : public Messages::MessageObserver,
                    public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    SmartObject();
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
    virtual void* GetOwner();
};
}

class AbilityGUIInfo : public SmartData::SmartObject {
public:
    AbilityGUIInfo();
    virtual ~AbilityGUIInfo();
    char pad0[0x58 - sizeof(SmartData::SmartObject)];
    SmartData::Attribute<Ability*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr58;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr68;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr78;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr88;
    SmartData::Attribute<AbilityInstance*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr98;
};

// FUNCTION: 0x0075B940
AbilityGUIInfo::AbilityGUIInfo()
    : attr58((Ability*)0), attr68(0), attr78(0), attr88(0), attr98((AbilityInstance*)0)
{
    SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>* named = this;
    {
        std::wstring name(L"AbilityTemplate");
        const wchar_t* p = name.c_str();
        unsigned int key = Crc32Wide((void*)p, name.size());
        named->AddMember(key, &attr58);
        named->SetMemberName(&name, key);
    }
    {
        std::wstring name(L"Row");
        const wchar_t* p = name.c_str();
        unsigned int key = Crc32Wide((void*)p, name.size());
        named->AddMember(key, &attr68);
        named->SetMemberName(&name, key);
    }
    {
        std::wstring name(L"Column");
        const wchar_t* p = name.c_str();
        unsigned int key = Crc32Wide((void*)p, name.size());
        named->AddMember(key, &attr78);
        named->SetMemberName(&name, key);
    }
    {
        std::wstring name(L"DisplayState");
        const wchar_t* p = name.c_str();
        unsigned int key = Crc32Wide((void*)p, name.size());
        named->AddMember(key, &attr88);
        named->SetMemberName(&name, key);
    }
    {
        std::wstring name(L"AbilityInstance");
        const wchar_t* p = name.c_str();
        unsigned int key = Crc32Wide((void*)p, name.size());
        named->AddMember(key, &attr98);
        named->SetMemberName(&name, key);
    }
}
