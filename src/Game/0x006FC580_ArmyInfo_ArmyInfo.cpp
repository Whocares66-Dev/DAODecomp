// Candidate for 0x006FC580 ArmyInfo::~ArmyInfo.

#include "Messages/MessageObserver.h"
// The standalone receiver header describes a different receiver interface.
// Keep it scoped separately from MessageObserver's receiver declaration.
namespace StandaloneReceiver {
#include "Messages/MessageReceiver.h"
}
#include <string>

template<> std::basic_string<wchar_t>::~basic_string();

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

class AttrSub {
public:
    virtual ~AttrSub();
};

class AttrBase {
public:
    virtual void* FindMember();
};

template<class A, class B, class C, class D>
class Attribute : public AttrBase, public AttrSub {
public:
    virtual void* FindMember();
    int pad[2];
    virtual ~Attribute();
};

typedef Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> SmartAttribute;

class SmartObject : public Messages::MessageObserver, public SmartAttribute {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
};
}

class ArmyInfo : public SmartData::SmartObject {
public:
    int pad0[(0x5c - sizeof(SmartData::SmartObject)) / 4];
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

    virtual ~ArmyInfo();
};

// FUNCTION: 0x006FC580
ArmyInfo::~ArmyInfo()
{
}
