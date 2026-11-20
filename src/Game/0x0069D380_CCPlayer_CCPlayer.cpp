namespace ECBase {
template<class T> class ECHashParams {};
template<class K, class V, class P> class ECHashMap {};
}
namespace SmartData {
class IAttribute;
class NoMemberLookup {};
class NamedMemberLookup {};
class InternalStorage {};
class ObserverNotification {};
template<class T, class A, class B, class C> class Attribute {
public:
    ~Attribute();
    char pad0[0x10];
};
template<> class Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual void FindMember();
};
class SmartObject {
public:
    virtual void* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~SmartObject();
    char pad0[4];
};
}
namespace Messages {
class MessageObserver {
public:
    virtual void OnNotify(void* message);
    char pad0[0x10];
};
class Observer4 {
public:
    virtual void OnNotify(void* message);
    char pad0[0x34];
};
}
class CCParty { public: virtual ~CCParty(); };
class CCPlayer : public SmartData::SmartObject, public Messages::MessageObserver, public SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int> >, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>, public Messages::Observer4 {
public:
    CCParty* party;
    unsigned int controlledId;
    int playerId;
    SmartData::Attribute<float, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attrFloat64;
    SmartData::Attribute<bool, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attrBool74;
    virtual ~CCPlayer();
};
// FUNCTION: 0x0069D380
CCPlayer::~CCPlayer() {
    if (party != 0) {
        delete party;
        party = 0;
    }
}
