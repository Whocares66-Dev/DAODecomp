#include "Messages/MessageReceiver.h"
#include "Messages/IObservable.h"
namespace Messages {
// The verified Observer.h and MessageObserver.h disagree on their STL declarations.
// Preserve the verified Observer layout while providing the Observable hierarchy.
class Observable : public IObservable {
public:
    virtual ~Observable();
    virtual void AddObserver(void* observer);
    virtual void RemoveObserver(void* observer);
    virtual void NotifyObservers(void* arg);
};
class Observer {
public:
    virtual void OnNotify(void* message) = 0;
    virtual void OnNotifierDestroyed(void* attribute);
    virtual ~Observer();
    int pad[4];
};
class MessageObserver : public MessageReceiver, public Observer {
public:
    virtual void OnNotify(void* message);
    virtual ~MessageObserver();
};
}
namespace std {
class wstring {
public:
    int pad1;
    wchar_t* ptr;
    int pad0[3];
    unsigned int size;
    unsigned int capacity;
    __forceinline void* data2() { if (capacity >= 8) return ptr; return &ptr; }
    wstring();
    wstring(const wchar_t* s);
    ~wstring();
    __forceinline void* data() { void* p = ptr; if (capacity < 8) p = &ptr; return p; }
};
}
namespace ECBase {
template<class K, class V, class P> struct ECHashMap { int pad[4]; };
template<class K> struct ECHashParams { };
}
namespace SmartData {
class IAttribute;
struct NoMemberLookup { };
struct NamedMemberLookup { };
struct InternalStorage { };
struct ObserverNotification { };
// IAttribute.h includes <hash_map>, which conflicts with Observer.h's vector stand-in.
class IAttribute {
public:
    virtual void* FindMember(unsigned int token) = 0;
    virtual ~IAttribute();
    virtual int HasMember(unsigned int id);
    virtual void AddMember(unsigned int key, void* value) = 0;
    virtual void RemoveMember(unsigned int key) = 0;
    virtual unsigned char SetMemberName(void* name, unsigned int key) = 0;
};
template<class A, class B, class C, class D>
class Attribute : public IAttribute, public Messages::Observable {
public:
    int pad[2];
    Attribute(const A& v) throw();
    virtual ~Attribute() throw();
    virtual void* FindMember(unsigned int token);
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned int key);
};
typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> SmartAttribute;
class SmartObject : public Messages::MessageObserver, public SmartAttribute {
public:
    SmartObject();
    virtual int* GetClassInfo();
    virtual void* Clone();
    virtual int RegisterClass();
    virtual ~SmartObject();
};
}
class ArmyInfo : public SmartData::SmartObject {
public:
    int pad0[(0x58 - sizeof(SmartData::SmartObject)) / 4];
    unsigned int actionSet;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> armyId;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> state;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> health;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> updated;
    float cooldownTotal;
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> cooldownTime;
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> cooldownPercent;
    int eventType;
    unsigned int eventSource;
    unsigned int eventTarget;
    std::wstring eventString;
    ArmyInfo(int armyId_, int actionSet_);
    virtual ~ArmyInfo();
};
unsigned int Crc32Wide(void* data, int length);
// FUNCTION: 0x006FCBD0
ArmyInfo::ArmyInfo(int armyId_, int actionSet_)
    : actionSet(actionSet_), armyId(armyId_), state(actionSet_ = 0), health(actionSet_ = -1), updated(*(bool*)&actionSet_ = false),
      cooldownTime(*(float*)&actionSet_ = 0.0f), cooldownPercent(*(float*)&actionSet_ = 0.0f)
{
    SmartData::IAttribute* reg = this;
    {
        std::wstring s(L"ArmyId");
        actionSet_ = Crc32Wide(s.data(), s.size);
        reg->AddMember(actionSet_, &armyId);
        reg->SetMemberName(&s, actionSet_);
    }
    {
        std::wstring s(L"State");
        unsigned int k = Crc32Wide(s.data(), s.size);
        reg->AddMember(k, &state);
        reg->SetMemberName(&s, k);
    }
    {
        std::wstring s(L"Health");
        unsigned int k = Crc32Wide(s.data(), s.size);
        reg->AddMember(k, &health);
        reg->SetMemberName(&s, k);
    }
    {
        std::wstring s(L"Updated");
        unsigned int k = Crc32Wide(s.data(), s.size);
        reg->AddMember(k, &updated);
        reg->SetMemberName(&s, k);
    }
    {
        std::wstring s(L"CooldownTime");
        unsigned int k = Crc32Wide(s.data(), s.size);
        reg->AddMember(k, &cooldownTime);
        reg->SetMemberName(&s, k);
    }
    {
        std::wstring s(L"CooldownPercent");
        unsigned int k = Crc32Wide(s.data2(), s.size);
        reg->AddMember(k, &cooldownPercent);
        reg->SetMemberName(&s, k);
    }
}

