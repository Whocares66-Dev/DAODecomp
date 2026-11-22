// Keep incompatible implementation-local views in the verified headers
// distinct from the public types and the standard library.
#define std ObserverContainers
#define Observable ObserverObservableView
#define Observer StandaloneObserverView
#include "Messages/Observer.h"
#undef Observer
#undef Observable
#undef std
#define std ObservableContainers
#define Observer ObservableObserverView
#include "Messages/Observable.h"
#undef Observer
#undef std
#include "Messages/MessageObserver.h"
// The two full observer declarations describe the same base subobject.
typedef char ObserverLayoutCheck[sizeof(Messages::StandaloneObserverView) == sizeof(Messages::Observer) ? 1 : -1];
#include <hash_map>
// The ArmyInfo vtable inherits the out-of-line IAttribute definitions of
// these two slots. Retain their header signatures and slot order, but bind
// the trailing '= 0' to constants: the slots are not pure in this hierarchy.
#define HasMember(args) HasMember(args); static const int HasMemberDefault
#define GetMemberId(args) GetMemberId(args); static const int GetMemberIdDefault
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
#include <string>

// These string operations are out-of-line in the game binary.
namespace std {
template<> basic_string<wchar_t>::basic_string();
template<> basic_string<wchar_t>::basic_string(const wchar_t*);
template<> basic_string<wchar_t>::~basic_string();
}
namespace ECBase {
template<class K, class V, class P> struct ECHashMap { int pad[4]; };
template<class K> struct ECHashParams { };
}
namespace SmartData {
struct NoMemberLookup { };
struct NamedMemberLookup { };
struct InternalStorage { };
struct ObserverNotification { };
template<class A, class B, class C, class D>
class Attribute : public IAttribute, public Messages::Observable {
public:
    int pad;
    Attribute(const A& v) throw();
    virtual ~Attribute() throw();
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
};
typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> SmartAttribute;
class SmartObject : public Messages::MessageObserver, public SmartAttribute {
public:
    SmartObject();
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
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
unsigned int Crc32Wide(const void* data, int length);
// Construction in typed stack storage preserves the original MSVC EH/GS frame.
struct RegistrationName;
__forceinline void* operator new(size_t, RegistrationName* storage) { return storage; }
struct RegistrationName {
    int words[sizeof(std::wstring) / sizeof(int)];
    __forceinline std::wstring& value() { return *reinterpret_cast<std::wstring*>(words); }
    __forceinline RegistrationName(const wchar_t* name) { new (this) std::wstring(name); }
    __forceinline ~RegistrationName() { value().~basic_string(); }
    __forceinline unsigned size() { return value().size(); }
    __forceinline const wchar_t* data() { return value().data(); }
};
// FUNCTION: 0x006FCBD0
ArmyInfo::ArmyInfo(int armyId_, int actionSet_)
    : actionSet(actionSet_), armyId(armyId_), state(actionSet_ = 0), health(actionSet_ = -1), updated(*(bool*)&actionSet_ = false),
      cooldownTime(*(float*)&actionSet_ = 0.0f), cooldownPercent(*(float*)&actionSet_ = 0.0f)
{
    SmartData::IAttribute* reg = this;
    {
        RegistrationName s(L"ArmyId");
        actionSet_ = Crc32Wide(s.data(), s.size());
        reg->AddMember(actionSet_, &armyId);
        reg->SetMemberName(&s, actionSet_);
    }
    {
        RegistrationName s(L"State");
        unsigned int k = Crc32Wide(s.data(), s.size());
        reg->AddMember(k, &state);
        reg->SetMemberName(&s, k);
    }
    {
        RegistrationName s(L"Health");
        unsigned int k = Crc32Wide(s.data(), s.size());
        reg->AddMember(k, &health);
        reg->SetMemberName(&s, k);
    }
    {
        RegistrationName s(L"Updated");
        unsigned int k = Crc32Wide(s.data(), s.size());
        reg->AddMember(k, &updated);
        reg->SetMemberName(&s, k);
    }
    {
        RegistrationName s(L"CooldownTime");
        unsigned int k = Crc32Wide(s.data(), s.size());
        reg->AddMember(k, &cooldownTime);
        reg->SetMemberName(&s, k);
    }
    {
        RegistrationName s(L"CooldownPercent");
        unsigned int k = Crc32Wide(s.data(), s.size());
        reg->AddMember(k, &cooldownPercent);
        reg->SetMemberName(&s, k);
    }
}
