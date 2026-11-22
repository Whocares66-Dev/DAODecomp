#include <windows.h>
#undef GetClassInfo
#undef RegisterClass

class Ability;
// Shared MessageObserver header includes the real STL wstring, conflicting
// with the executable's narrow-string constructor stand-in.
namespace Messages { class ClassInfo; }
namespace Messages {
class MessageReceiver {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone() = 0;
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~MessageReceiver();
    int unk4;
};
class Observer {
public:
    virtual void OnNotify(void* message) = 0;
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
    char observed[0x10];
};
class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~MessageObserver();
    virtual void OnNotify(void* message);
};
}


#include "Messages/IObservable.h"

namespace std {
class wstring { public: int pad; union { int buf[4]; wchar_t* ptr; } storage; unsigned int size, capacity; wstring(); wstring(const char*); wstring(const wchar_t*); ~wstring(); };
}
namespace ECBase {
class ECString : public std::wstring { public: ECString(); ECString(const char* s) : std::wstring(s) {} ECString(const wchar_t* s) : std::wstring(s) {} };
template<class K, class V, class P> class ECHashMap;
template<class K> class ECHashParams;
}

namespace SmartData {
struct NoMemberLookup {};
struct PointerMemberLookup {};
struct ObjectIDMemberLookup {};
struct NamedMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};

template<class T> struct AttrSize { enum { value = 0x10 }; };
template<> struct AttrSize<ECBase::ECString> { enum { value = 0x28 }; };

template<class T, class L, class S, class N>
class Attribute {
public:
    __declspec(noinline) Attribute(const T& v) throw() { pad[2] = 0; *(T*)&pad[3] = v; }
    ~Attribute();
    int pad[AttrSize<T>::value/4];
};

template<>
class Attribute<ECBase::ECString, NoMemberLookup, InternalStorage, ObserverNotification> {
public:
    Attribute(const ECBase::ECString&); Attribute(const std::wstring&);
    ~Attribute();
    int pad[10];
};

class SmartObject;
}

namespace SmartData {
class IAttribute {
public:
    virtual void* FindMember(unsigned int) = 0;
    virtual ~IAttribute();
    virtual int HasMember(unsigned int);
    virtual void AddMember(unsigned int, void*) = 0;
    virtual void RemoveMember(unsigned int) = 0;
    virtual unsigned char SetMemberName(void*, unsigned int) = 0;
};
template<>
class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> : public IAttribute {
public:
    virtual void* FindMember(unsigned int);
    virtual ~Attribute();
    virtual void AddMember(unsigned int, void*);
    virtual void RemoveMember(unsigned int);
    virtual unsigned char SetMemberName(void*, unsigned int);
};
}
namespace Messages {
class Observable : public IObservable {
public:
    virtual ~Observable();
    virtual void AddObserver(void*);
    virtual void RemoveObserver(void*);
    virtual void NotifyObservers(void*);
};}
namespace SmartData {
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>, public Messages::Observable {
public:
    SmartObject();
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
    virtual void* GetOwner();
};
}

class AbilityInstance : public SmartData::SmartObject {
public:
    AbilityInstance();
    virtual ~AbilityInstance();
    char pad0[0x58 - sizeof(SmartData::SmartObject)];
    SmartData::Attribute<Ability*, SmartData::PointerMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> abilityTemplate;
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> status;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> isError;
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> error;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> isWarning;
    SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> warning;
    SmartData::Attribute<unsigned int, SmartData::ObjectIDMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> sourceItem;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> sourceItemTag;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> sourceItemName;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> refTemplate;
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> itemIcon;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> pendingActivation;
    void* cooldownEntry;
};


unsigned int Crc32Wide(void*, int);
__forceinline void RegisterAttribute(SmartData::IAttribute* owner, const ECBase::ECString& s, void* attribute)
{
    unsigned int crc = Crc32Wide(s.capacity >= 8 ? (void*)s.storage.ptr : (void*)&s.storage.buf, s.size);
    owner->AddMember(crc, attribute);
    owner->SetMemberName((void*)&s, crc);
}
// FUNCTION: 0x0075A230
AbilityInstance::AbilityInstance() : abilityTemplate((Ability*)0), status(0), isError(0), error((unsigned)-1), isWarning(0), warning((unsigned)-1), sourceItem((unsigned)-1), sourceItemTag(ECBase::ECString("")), sourceItemName(std::wstring()), refTemplate(ECBase::ECString("")), itemIcon(ECBase::ECString("")), pendingActivation(0), cooldownEntry(0)
{
    RegisterAttribute(this, ECBase::ECString(L"AbilityTemplate"), &abilityTemplate);
    RegisterAttribute(this, ECBase::ECString(L"Status"), &status);
    RegisterAttribute(this, ECBase::ECString(L"IsError"), &isError);
    RegisterAttribute(this, ECBase::ECString(L"Error"), &error);
    RegisterAttribute(this, ECBase::ECString(L"IsWarning"), &isWarning);
    RegisterAttribute(this, ECBase::ECString(L"Warning"), &warning);
    RegisterAttribute(this, ECBase::ECString(L"SourceItem"), &sourceItem);
    RegisterAttribute(this, ECBase::ECString(L"SourceItemTag"), &sourceItemTag);
    RegisterAttribute(this, ECBase::ECString(L"SourceItemName"), &sourceItemName);
    RegisterAttribute(this, ECBase::ECString(L"RefTemplate"), &refTemplate);
    RegisterAttribute(this, ECBase::ECString(L"ItemIcon"), &itemIcon);
    RegisterAttribute(this, ECBase::ECString(L"PendingActivation"), &pendingActivation);
}




