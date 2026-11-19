// Candidate for 0x0069D380 CCPlayer::~CCPlayer.

namespace SmartData {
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
// Stand-in for the Observer subobject of MessageObserver (vptr at +8 of CCPlayer).
class MessageObserver {
public:
    virtual void OnNotify(void* message);
    char pad0[0x10];
};
class Observer3 {
public:
    virtual void OnNotify(void* message);
};
class Observer4 {
public:
    virtual void OnNotify(void* message);
    char pad0[0x34];
};
}

class CCParty {
public:
    virtual ~CCParty();
};

namespace SmartData {
template<class T, int A, int B, int C>
class Attribute {
public:
    ~Attribute();
    char pad0[0x10];
};
}

class CCPlayer : public SmartData::SmartObject, public Messages::MessageObserver, public Messages::Observer3, public Messages::Observer4 {
public:
    CCParty* party;
    int controlledId;
    int playerId;
    SmartData::Attribute<float, 1, 2, 3> attrFloat64;
    SmartData::Attribute<bool, 1, 2, 3> attrBool74;
    virtual ~CCPlayer();
};

// FUNCTION: 0x0069D380
CCPlayer::~CCPlayer()
{
    if (party != 0) {
        delete party;
        party = 0;
    }
}
