#include "SmartData/Attribute.h"
#include "SmartData/SmartObject.h"
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)


namespace Messages {
class Observer4 {
public:
    virtual void OnNotify(void* message);
    char pad0[0x34];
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
