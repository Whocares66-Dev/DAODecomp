#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)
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
}
namespace Messages {
class Observer4 {
public:
    virtual void OnNotify(void* message);
    char pad0[0x34];
};
}
namespace SmartData {
class SmartObject : public Messages::MessageObserver, public Attribute<ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> >, NamedMemberLookup, InternalStorage, ObserverNotification>, public Messages::Observer4 {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void RegisterMessageHandlers();
    virtual ~SmartObject();
};
}
class CCParty { public: virtual ~CCParty(); };
class CCPlayer : public SmartData::SmartObject {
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
