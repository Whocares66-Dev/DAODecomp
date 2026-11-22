#include "SmartData/IAttribute.h"  // verified class header (tools/adopt.py)
// These standalone headers describe alternate versions of the bases also
// declared by MessageObserver.h. Keep their declarations in separate scopes.
namespace MessageReceiverHeader {
#include "Messages/MessageReceiver.h"  // verified class header (tools/adopt.py)
}
namespace ObserverHeader {
#include "Messages/Observer.h"  // verified class header (tools/adopt.py)
}
#include "Messages/MessageObserver.h"  // verified class header (tools/adopt.py)

namespace ECBase { template<class T> class ECHashParams {}; template<class K, class V, class P> class ECHashMap {}; }
namespace SmartData {
 class NamedMemberLookup {}; class InternalStorage {}; class ObserverNotification {};
class AttrA {
public:
    virtual void* FindMember();
    virtual ~AttrA();
};
class AttrB {
public:
    virtual ~AttrB();
};
template<class Map, class Lookup, class Storage, class Notify> class Attribute : public AttrA, public AttrB {
public:
    virtual ~Attribute();
    virtual void* FindMember();
};
class SmartObject : public Messages::MessageObserver, public SmartData::Attribute<ECBase::ECHashMap<unsigned int, SmartData::IAttribute*, ECBase::ECHashParams<unsigned int>>, SmartData::NamedMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual ~SmartObject();
    int pad[4];
};
}

class GameMode : public SmartData::SmartObject {
public:
    virtual bool AcceptData(void* data);
    virtual void Enter();
    int pad1[(0x84 - sizeof(SmartData::SmartObject)) / 4];
};

class GameModeExplore : public GameMode {
public:
    GameModeExplore(const GameModeExplore& other);
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void Enter();
    int pad2[(0x700 - 0x84) / 4];
};

class GameModeCombat : public GameModeExplore {
public:
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
    virtual void Enter();
};

// FUNCTION: 0x0076E8A0
void* GameModeCombat::Clone()
{
    return new GameModeCombat(*this);
}
