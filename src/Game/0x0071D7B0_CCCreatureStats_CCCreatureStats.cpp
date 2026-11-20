namespace std {
template<class T> class vector {
public:
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    int pad[4];
};
}

class CooldownManager { public: ~CooldownManager(); };
class CreatureAbilities { public: ~CreatureAbilities(); };
class CreatureProperties { public: ~CreatureProperties(); char pad[0x24]; };
class StringMap { public: ~StringMap(); char pad[0x48]; };

namespace ECBase { template<class T> struct ECHashParams {}; template<class K, class V, class P> class ECHashMap {}; }

namespace SmartData {
struct NoMemberLookup {};
struct InternalStorage {};
struct ObserverNotification {};
struct TlkString { char pad[0x28]; };

template<class T> struct AttrSize { enum { value = 0x10 }; };
template<> struct AttrSize<TlkString> { enum { value = 0x34 }; };

template<class T, class A, class B, class C> class Attribute {
public:
    ~Attribute();
    char pad[AttrSize<T>::value];
};

struct IAttribute {};
struct NamedMemberLookup {};
template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual void FindMember();
};
class ObsStub {
public:
    virtual void Slot0();
};

class SmartObject {
public:
    virtual void GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~SmartObject();
    int pad4;
};
}

namespace Messages {
class MessageObserver {
public:
    virtual void OnNotify(void* message);
    virtual void OnNotifierDestroyed(void* attribute);
    char pad[0x14 - 4];
};
}

class CCCreatureStats : public SmartData::SmartObject, public Messages::MessageObserver, public SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>, public SmartData::ObsStub {
public:
    virtual ~CCCreatureStats();
    char pad0[0x48];
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> classHasMana;
    SmartData::Attribute<SmartData::TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> className;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> race;
    SmartData::Attribute<SmartData::TlkString, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> raceName;
    CooldownManager* cooldowns;
    std::vector<void*> activeModalAbilities;
    StringMap animationTrees;
    std::vector<void*> talents[4];
    CreatureProperties properties;
    CreatureAbilities* creatureAbilities;
};

// FUNCTION: 0x0071D7B0
CCCreatureStats::~CCCreatureStats() {
    if (cooldowns != 0) {
        delete cooldowns;
        cooldowns = 0;
    }
    if (creatureAbilities != 0) {
        delete creatureAbilities;
        creatureAbilities = 0;
    }
}

